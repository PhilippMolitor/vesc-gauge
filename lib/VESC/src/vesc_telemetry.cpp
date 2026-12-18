#include "vesc_telemetry.h"

#include <cmath>

#include "vesc_codec.h"

namespace vesc {

const char* linkName(Link link) noexcept
{
  switch (link) {
  case Link::WAITING: return "waiting";
  case Link::OK: return "ok";
  case Link::STALE: return "stale";
  case Link::LOST: return "lost";
  }
  return "unknown";
}

namespace {

  float clampPercent(float pct) noexcept
  {
    return pct < 0.0f ? 0.0f : (pct > 100.0f ? 100.0f : pct);
  }

  uint32_t fnv1a(const uint8_t* data, size_t size) noexcept
  {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < size; i++)
      h = (h ^ data[i]) * 16777619u;
    return h;
  }

}

void applyBattery(Derived& d, const SetupValues& v, const BmsValues* bms) noexcept
{
  if (bms) {
    d.batterySource = BatterySource::BMS;
    d.batteryVoltageV = bms->vTot;
    d.batteryCurrentA = bms->iIn;
    d.batteryPercent = bms->hasSoc() ? clampPercent(bms->soc * 100.0f) : clampPercent(v.batteryLevel * 100.0f);
  } else {
    d.batterySource = BatterySource::VESC;
    d.batteryVoltageV = v.voltageIn;
    d.batteryCurrentA = v.currentIn;
    d.batteryPercent = clampPercent(v.batteryLevel * 100.0f);
  }
  d.batteryPowerW = d.batteryVoltageV * d.batteryCurrentA;
}

Derived derive(const SetupValues& v, const BmsValues* bms) noexcept
{
  Derived d {};
  d.speedMs = v.speed;
  d.speedKmh = v.speed * 3.6f;
  d.speedAbsKmh = std::fabs(d.speedKmh);
  applyBattery(d, v, bms);
  d.tempMotor = v.tempMotor;
  d.tempFet = v.tempFet;
  d.fault = v.fault;
  return d;
}

void Telemetry::begin(Client& client, const TelemetryConfig& config) noexcept
{
  m_client = &client;
  m_config = config;
  m_startMs = client.now();
  m_link = Link::WAITING;
  m_hasValues = false;
  m_hasFirmware = false;
  m_haveBaseline = false;
  m_polledOnce = false;
  m_askedFirmware = false;
  m_hasLimits = false;
  m_askedLimits = false;
  m_limitsRefused = false;
  m_bmsSeen = false;
  m_bmsActive = false;
  m_askedBms = false;
  m_bmsWaitMs = config.bmsProbeMinMs;

  client.listen(Command::GET_VALUES_SETUP_SELECTIVE, [this](const Packet& p) { onSetupValues(p); });
  client.listen(Command::GET_VALUES_SETUP, [this](const Packet& p) { onSetupValues(p); });
  client.listen(Command::FW_VERSION, [this](const Packet& p) { onFirmware(p); });
  // A listener, not a reply handler: it also takes the config the VESC sends unasked after a motor
  // detection, when the gauge was the last to talk to it.
  client.listen(Command::GET_MCCONF, [this](const Packet& p) { onLimits(p); });
  client.listen(Command::BMS_GET_VALUES, [this](const Packet& p) { onBms(p); });
}

bool Telemetry::bmsActive() const noexcept
{
  if (!m_client || !m_bmsSeen)
    return false;
  const uint32_t t = m_client->now();
  return static_cast<uint32_t>(t - m_bmsReplyMs) < m_config.bmsStaleMs
      && static_cast<uint32_t>(t - m_bmsChangeMs) < m_config.bmsFrozenMs;
}

void Telemetry::refreshBattery() noexcept
{
  const bool active = bmsActive();
  if (active != m_bmsActive) {
    m_bmsActive = active;
    m_bmsWaitMs = m_config.bmsProbeMinMs; // look again soon after a loss, and start the back-off over
  }
  applyBattery(m_derived, m_values, active ? &m_bms : nullptr);
}

void Telemetry::onBms(const Packet& packet) noexcept
{
  BmsValues b;
  if (!parseBmsValues(packet, b))
    return;
  const uint32_t t = m_client ? m_client->now() : 0;
  if (!b.present()) {
    // The VESC answers without a BMS too (CAN id 255, zeros). Nothing to keep.
    m_bmsSeen = false;
    refreshBattery();
    return;
  }
  const uint32_t hash = fnv1a(packet.body(), packet.bodySize());
  if (!m_bmsSeen || hash != m_bmsHash)
    m_bmsChangeMs = t;
  m_bmsHash = hash;
  m_bms = b;
  m_bmsSeen = true;
  m_bmsReplyMs = t;
  refreshBattery();
}

void Telemetry::askBms(uint32_t now) noexcept
{
  m_askedBms = true;
  m_lastBmsAskMs = now;
  if (!m_bmsActive) {
    // Looking for a BMS that is not there: back off, a missing BMS is a normal build.
    const uint32_t doubled = m_bmsWaitMs * 2;
    m_bmsWaitMs = doubled > m_config.bmsProbeMaxMs ? m_config.bmsProbeMaxMs : doubled;
  }
  m_client->request(Command::BMS_GET_VALUES, nullptr, 0, nullptr, m_config.requestTimeoutMs);
}

uint32_t Telemetry::ageMs() const noexcept
{
  if (!m_client)
    return 0;
  const uint32_t since = m_hasValues ? m_lastValuesMs : m_startMs;
  return static_cast<uint32_t>(m_client->now() - since);
}

void Telemetry::onSetupValues(const Packet& packet) noexcept
{
  SetupValues v;
  if (!parseSetupValues(packet, v))
    return;

  const uint32_t t = m_client ? m_client->now() : 0;
  m_values = v;
  m_hasValues = true;
  m_lastValuesMs = t;
  m_sequence++;

  const Derived previous = m_derived;
  m_derived = derive(v, bmsActive() ? &m_bms : nullptr);

  // Trip counters: deltas since the first reply. A VESC reboot resets its counters; rebase so the
  // trip keeps what it had instead of going negative.
  if (!m_haveBaseline) {
    m_baseWh = v.wh;
    m_baseWhCharged = v.whCharged;
    m_baseDistance = v.distanceAbs;
    m_haveBaseline = true;
  }
  if (v.wh < m_baseWh)
    m_baseWh = v.wh - previous.tripWh;
  if (v.whCharged < m_baseWhCharged)
    m_baseWhCharged = v.whCharged - previous.tripWhRegen;
  if (v.distanceAbs < m_baseDistance)
    m_baseDistance = v.distanceAbs - previous.tripKm * 1000.0f;
  m_derived.tripWh = v.wh - m_baseWh;
  m_derived.tripWhRegen = v.whCharged - m_baseWhCharged;
  m_derived.tripKm = (v.distanceAbs - m_baseDistance) / 1000.0f;

  updateLink();
}

void Telemetry::onFirmware(const Packet& packet) noexcept
{
  FirmwareInfo fw;
  if (parseFirmwareInfo(packet, fw)) {
    m_firmware = fw;
    m_hasFirmware = true;
  }
}

void Telemetry::updateLink() noexcept
{
  if (!m_hasValues) {
    m_link = Link::WAITING;
    return;
  }
  const uint32_t age = ageMs();
  const Link before = m_link;
  if (age >= m_config.lostMs)
    m_link = Link::LOST;
  else if (age >= m_config.staleMs)
    m_link = Link::STALE;
  else
    m_link = Link::OK;

  // Ask for the firmware and the limits again after a loss: the VESC may have been swapped or reflashed.
  if (m_link == Link::LOST && before != Link::LOST) {
    m_hasFirmware = false;
    m_hasLimits = false;
    m_askedLimits = false;
    m_limitsRefused = false;
    // The VESC may have been swapped: its BMS, if any, is looked for again from the start.
    m_bmsSeen = false;
    m_askedBms = false;
    m_bmsWaitMs = m_config.bmsProbeMinMs;
  }
}

void Telemetry::askLimits(uint32_t now) noexcept
{
  m_askedLimits = true;
  m_lastLimitsAskMs = now;
  m_client->request(Command::GET_MCCONF, nullptr, 0, nullptr, m_config.limitsTimeoutMs);
}

void Telemetry::onLimits(const Packet& packet) noexcept
{
  ThermalLimits limits;
  if (parseThermalLimits(packet, m_hasFirmware ? &m_firmware : nullptr, limits)) {
    m_limits = limits;
    m_hasLimits = true;
    m_limitsReadMs = m_client ? m_client->now() : 0;
  } else if (!m_hasLimits) {
    m_limitsRefused = true; // this firmware's layout cannot be read: stop asking until the next link-up
  }
}

void Telemetry::tick() noexcept
{
  if (!m_client)
    return;
  const uint32_t t = m_client->now();

  if (!m_hasFirmware && !m_client->isPending(Command::FW_VERSION)
      && (!m_askedFirmware || static_cast<uint32_t>(t - m_lastFirmwareAskMs) >= m_config.firmwareRetryMs)) {
    m_askedFirmware = true;
    m_lastFirmwareAskMs = t;
    m_client->request(Command::FW_VERSION, nullptr, m_config.requestTimeoutMs);
  }

  // Skip a turn while the last poll is pending: nothing piles up behind a slow link.
  const bool answering = m_link == Link::OK || m_link == Link::STALE;
  const uint32_t interval = answering ? m_config.pollMs : m_config.absentPollMs;
  if ((!m_polledOnce || static_cast<uint32_t>(t - m_lastPollMs) >= interval)
      && !m_client->isPending(Command::GET_VALUES_SETUP_SELECTIVE)) {
    uint8_t body[4];
    const size_t n = encodeSelectiveMask(m_config.setupMask, body, sizeof(body));
    m_polledOnce = true;
    m_lastPollMs = t;
    m_client->request(Command::GET_VALUES_SETUP_SELECTIVE, body, n, nullptr, m_config.requestTimeoutMs);
  }

  updateLink();
  refreshBattery();

  // BMS values on the same link, only while the VESC answers. While a BMS answers they are read at bmsPollMs;
  // while none does, at a growing interval, so a build without a BMS pays almost nothing.
  if (m_link == Link::OK && !m_client->isPending(Command::BMS_GET_VALUES)) {
    const uint32_t interval = m_bmsActive ? m_config.bmsPollMs : m_bmsWaitMs;
    if (!m_askedBms || static_cast<uint32_t>(t - m_lastBmsAskMs) >= interval)
      askBms(t);
  }

  // Limits on link-up, after the firmware so an unknown config layout can fall back on its version, then
  // every limitsRefreshMs. The last good limits stay in use while a refresh is out.
  if (m_link == Link::OK && m_hasFirmware && !m_limitsRefused && !m_client->isPending(Command::GET_MCCONF)) {
    const bool due = m_hasLimits ? static_cast<uint32_t>(t - m_limitsReadMs) >= m_config.limitsRefreshMs
                                 : (!m_askedLimits || static_cast<uint32_t>(t - m_lastLimitsAskMs) >= m_config.limitsRetryMs);
    const bool retryWait = m_hasLimits && static_cast<uint32_t>(t - m_lastLimitsAskMs) < m_config.limitsRetryMs;
    if (due && !retryWait)
      askLimits(t);
  }
}

}
