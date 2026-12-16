#include "vesc_profile.h"

#include <cmath>

namespace vesc {

namespace {

  float unit(float value) noexcept
  {
    if (!std::isfinite(value))
      return 1.0f;
    return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
  }

  // Largest SET_MCCONF_TEMP body: four flag bytes and ten floats.
  constexpr size_t SET_BODY_MAX = 4 + 10 * 4;

}

Profile profileFromPercent(int motorPercent, int brakePercent) noexcept
{
  const auto share = [](int percent) { return static_cast<float>(percent < 0 ? 0 : (percent > 100 ? 100 : percent)) / 100.0f; };
  return Profile { share(motorPercent), share(brakePercent) };
}

void ProfileSwitcher::begin(Client& client, const ProfileConfig& config) noexcept
{
  m_client = &client;
  m_config = config;
  m_phase = Phase::IDLE;
  m_outcome = Outcome::NONE;
  m_armed = false;
  m_hasLive = false;
  m_polledOnce = false;
  m_lastReadFailed = false;
  m_failedReads = 0;
  m_unsupported = false;
  m_linkWasOk = false;
}

bool ProfileSwitcher::matches(const McconfTemp& limits, const Profile& profile) const noexcept
{
  return std::fabs(limits.currentMaxScale - profile.motorScale) <= m_config.matchTolerance
      && std::fabs(limits.currentMinScale - profile.brakeScale) <= m_config.matchTolerance;
}

bool ProfileSwitcher::liveMatches(const Profile& profile) const noexcept
{
  return m_hasLive && matches(m_live, profile);
}

bool ProfileSwitcher::armedFor(const Profile& profile) const noexcept
{
  return m_armed && profile.motorScale == m_armedProfile.motorScale && profile.brakeScale == m_armedProfile.brakeScale;
}

void ProfileSwitcher::tick(bool linkOk) noexcept
{
  if (!m_client)
    return;

  if (!linkOk) {
    if (m_linkWasOk) {
      // The VESC may be another one, or rebooted, when the link comes back.
      m_hasLive = false;
      m_polledOnce = false;
      m_lastReadFailed = false;
      m_failedReads = 0;
      m_unsupported = false;
      m_armed = false;
    }
    m_linkWasOk = false;
    return;
  }
  m_linkWasOk = true;

  const uint32_t now = m_client->now();
  if (m_armed && static_cast<uint32_t>(now - m_armedMs) > m_config.armMs)
    m_armed = false;

  if (m_phase != Phase::IDLE || m_unsupported)
    return;
  const uint32_t since = static_cast<uint32_t>(now - m_lastReadMs);
  const bool due = !m_polledOnce || (m_lastReadFailed ? since >= m_config.retryMs : since >= m_config.pollMs);
  if (due) {
    m_phase = Phase::POLLING;
    startRead();
  }
}

bool ProfileSwitcher::set(const Profile& profile) noexcept
{
  if (!m_client || busy())
    return false;
  m_target = Profile { unit(profile.motorScale), unit(profile.brakeScale) };
  m_store = false;
  m_outcome = Outcome::NONE;
  m_armed = false;
  // A poll that is already out is taken as this apply's read.
  const bool readOut = m_phase == Phase::POLLING;
  m_phase = Phase::READING;
  if (!readOut)
    startRead();
  return true;
}

ProfileSwitcher::StoreRequest ProfileSwitcher::store(const Profile& profile) noexcept
{
  if (!m_client || busy())
    return StoreRequest::BUSY;
  const Profile clean { unit(profile.motorScale), unit(profile.brakeScale) };
  const uint32_t now = m_client->now();
  const bool inTime = m_armed && static_cast<uint32_t>(now - m_armedMs) <= m_config.armMs;
  if (!(inTime && armedFor(clean))) {
    m_armed = true;
    m_armedProfile = clean;
    m_armedMs = now;
    return StoreRequest::ARMED;
  }
  m_armed = false;
  m_target = clean;
  m_store = true;
  m_outcome = Outcome::NONE;
  const bool readOut = m_phase == Phase::POLLING;
  m_phase = Phase::READING;
  if (!readOut)
    startRead();
  return StoreRequest::STARTED;
}

void ProfileSwitcher::startRead() noexcept
{
  m_lastReadMs = m_client->now();
  m_polledOnce = true;
  m_client->request(
      Command::GET_MCCONF_TEMP, nullptr, 0, [this](Status status, const Packet& reply) { onRead(status, reply); },
      m_config.readTimeoutMs);
}

ProfileSwitcher::Outcome ProfileSwitcher::failure(Status status) noexcept
{
  return status == Status::TIMEOUT ? Outcome::NO_REPLY : Outcome::REFUSED;
}

void ProfileSwitcher::onRead(Status status, const Packet& reply) noexcept
{
  McconfTemp parsed;
  const bool ok = status == Status::OK && parseMcconfTemp(reply, parsed);
  const Outcome why = status != Status::OK ? failure(status) : Outcome::BAD_REPLY;

  switch (m_phase) {
  case Phase::POLLING:
    if (ok) {
      m_live = parsed;
      m_hasLive = true;
      m_liveSequence++;
      m_failedReads = 0;
      m_lastReadFailed = false;
    } else {
      m_lastReadFailed = true;
      // A VESC that never answers does not know the command: stop asking until the link comes back.
      if (!m_hasLive && ++m_failedReads >= 3)
        m_unsupported = true;
    }
    m_phase = Phase::IDLE;
    break;
  case Phase::READING:
    if (!ok) {
      finish(why);
      break;
    }
    m_live = parsed;
    m_hasLive = true;
    m_liveSequence++;
    writeProfile();
    break;
  case Phase::VERIFYING:
    if (!ok) {
      finish(why);
      break;
    }
    m_live = parsed;
    m_hasLive = true;
    m_liveSequence++;
    finish(matches(parsed, m_target) ? Outcome::DONE : Outcome::MISMATCH);
    break;
  case Phase::IDLE:
  case Phase::WRITING:
    break;
  }
}

void ProfileSwitcher::writeProfile() noexcept
{
  McconfTemp next = m_live;
  next.currentMaxScale = m_target.motorScale;
  next.currentMinScale = m_target.brakeScale;

  uint8_t body[SET_BODY_MAX];
  const size_t size = encodeSetMcconfTemp(next, m_store, true, true, body, sizeof(body));
  if (size == 0) {
    finish(Outcome::REFUSED);
    return;
  }
  m_phase = Phase::WRITING;
  m_client->request(
      Command::SET_MCCONF_TEMP, body, size, [this](Status status, const Packet& reply) { onWrite(status, reply); },
      m_config.writeTimeoutMs);
}

void ProfileSwitcher::onWrite(Status status, const Packet&) noexcept
{
  if (m_phase != Phase::WRITING)
    return;
  if (status != Status::OK) {
    finish(failure(status));
    return;
  }
  m_phase = Phase::VERIFYING;
  startRead();
}

void ProfileSwitcher::finish(Outcome outcome) noexcept
{
  m_phase = Phase::IDLE;
  m_outcome = outcome;
  m_lastStore = m_store;
  m_finished++;
}

}
