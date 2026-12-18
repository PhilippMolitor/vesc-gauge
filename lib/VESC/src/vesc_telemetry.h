#pragma once

// The vehicle's latest state from the VESC, polled over a Client (docs/vesc.md, Telemetry).
// This is the one interface the UI, automations and later a logger read; none of them talk to the
// VESC themselves. Single-threaded, main loop only. Headless.

#include <cstdint>

#include "vesc_client.h"
#include "vesc_commands.h"

namespace vesc {

enum class Link : uint8_t {
  WAITING = 0, // nothing heard since start
  OK = 1,
  STALE = 2, // no values for staleMs
  LOST = 3, // no values for lostMs
};

const char* linkName(Link link) noexcept;

// Fields telemetry asks GET_VALUES_SETUP_SELECTIVE for.
constexpr uint32_t TELEMETRY_SETUP_MASK = setup_bit::TEMP_FET | setup_bit::TEMP_MOTOR | setup_bit::CURRENT_MOTOR
    | setup_bit::CURRENT_IN | setup_bit::DUTY | setup_bit::ERPM | setup_bit::SPEED | setup_bit::VOLTAGE_IN
    | setup_bit::BATTERY_LEVEL | setup_bit::WH | setup_bit::WH_CHARGED | setup_bit::DISTANCE_ABS | setup_bit::FAULT
    | setup_bit::NUM_VESCS | setup_bit::ODOMETER | setup_bit::UPTIME;

struct TelemetryConfig {
  uint32_t pollMs { 50 }; // 20 Hz
  uint32_t absentPollMs { 500 }; // while no VESC answers (WAITING, LOST): a missing VESC is a normal build
  uint32_t requestTimeoutMs { DEFAULT_TIMEOUT_MS };
  uint32_t firmwareRetryMs { 1000 };
  uint32_t limitsTimeoutMs { 300 }; // GET_MCCONF is about 500 bytes: 45 ms on the wire at 115200 baud
  uint32_t limitsRetryMs { 5000 }; // after a timeout
  uint32_t limitsRefreshMs { 60000 }; // read again while connected: the VESC announces no config change
  uint32_t staleMs { 500 };
  uint32_t lostMs { 2000 };
  uint32_t setupMask { TELEMETRY_SETUP_MASK };
  // VESC BMS data through the same link (docs/vesc.md, BMS). Asked only while the VESC answers.
  uint32_t bmsPollMs { 100 }; // while a BMS answers
  uint32_t bmsProbeMinMs { 1000 }; // between looks while none does; doubles after each empty look
  uint32_t bmsProbeMaxMs { 15000 };
  uint32_t bmsStaleMs { 1000 }; // without a reply the BMS values stop counting
  // The VESC keeps the last BMS values when the BMS goes quiet and says nothing about their age. A pack that
  // reports a byte-identical reply for this long is taken as gone.
  uint32_t bmsFrozenMs { 5000 };
};

enum class BatterySource : uint8_t {
  VESC = 0, // the VESC's own input voltage, current and battery level
  BMS = 1, // a VESC BMS on the VESC's CAN bus
};

// Values the screens and automations use, derived once from the raw reply.
struct Derived {
  float speedMs { 0 }; // m/s, signed: negative when rolling backwards
  float speedKmh { 0 };
  float speedAbsKmh { 0 };
  // Battery figures. From the BMS while one answers (batterySource), else from the VESC.
  BatterySource batterySource { BatterySource::VESC };
  float batteryVoltageV { 0 }; // pack voltage
  float batteryCurrentA { 0 }; // positive while discharging, negative while regenerating
  float batteryPowerW { 0 }; // voltage × battery current; negative while regenerating
  float batteryPercent { 0 }; // 0 to 100
  float tempMotor { 0 };
  float tempFet { 0 };
  FaultCode fault { FaultCode::NONE };
  // Since telemetry started: energy and distance deltas of the VESC's counters.
  float tripWh { 0 };
  float tripWhRegen { 0 };
  float tripKm { 0 };
};

// Fills the battery fields of `d` (docs/vesc.md, BMS): from `bms` when it is not null, else from the VESC's values.
// Pass a BMS only when its values are current. The state of charge falls back to the VESC's battery level when
// the BMS has not reported one.
void applyBattery(Derived& d, const SetupValues& values, const BmsValues* bms) noexcept;

Derived derive(const SetupValues& values, const BmsValues* bms = nullptr) noexcept;

class Telemetry {
  public:
  // The client must outlive the telemetry. Registers listeners on it.
  void begin(Client& client, const TelemetryConfig& config = {}) noexcept;

  // Sends requests when due and updates the link state. Call every loop tick after client.poll().
  void tick() noexcept;

  Link link() const noexcept { return m_link; }
  bool hasValues() const noexcept { return m_hasValues; }
  // Last values; all zero until hasValues(). Kept, not cleared, when the link goes stale or lost.
  const SetupValues& values() const noexcept { return m_values; }
  const Derived& derived() const noexcept { return m_derived; }
  bool hasFirmware() const noexcept { return m_hasFirmware; }
  const FirmwareInfo& firmware() const noexcept { return m_firmware; }
  // The VESC's thermal limits from its motor config, read on link-up and every limitsRefreshMs
  // (docs/vesc.md, Thermal limits). False until read, again after a loss, and for firmware whose config
  // layout is unknown.
  bool hasLimits() const noexcept { return m_hasLimits; }
  const ThermalLimits& limits() const noexcept { return m_limits; }
  // True while a VESC BMS answers with fresh values: the battery fields of derived() come from it. False without
  // a BMS, while none answers, and when its values stop changing.
  bool bmsActive() const noexcept;
  // The last BMS reply that showed a BMS; all zero until then. Use only while bmsActive().
  const BmsValues& bms() const noexcept { return m_bms; }
  // Increments on every new values reply: compare to know whether anything changed.
  uint32_t sequence() const noexcept { return m_sequence; }
  // Milliseconds since the last values reply, or since begin() when none came.
  uint32_t ageMs() const noexcept;

  private:
  void onSetupValues(const Packet& packet) noexcept;
  void onFirmware(const Packet& packet) noexcept;
  void askLimits(uint32_t now) noexcept;
  void onLimits(const Packet& packet) noexcept;
  void onBms(const Packet& packet) noexcept;
  void askBms(uint32_t now) noexcept;
  void refreshBattery() noexcept;
  void updateLink() noexcept;

  Client* m_client { nullptr };
  TelemetryConfig m_config {};
  Link m_link { Link::WAITING };
  SetupValues m_values {};
  Derived m_derived {};
  FirmwareInfo m_firmware {};
  bool m_hasValues { false };
  bool m_hasFirmware { false };
  uint32_t m_sequence { 0 };
  uint32_t m_startMs { 0 };
  uint32_t m_lastValuesMs { 0 };
  uint32_t m_lastPollMs { 0 };
  uint32_t m_lastFirmwareAskMs { 0 };
  bool m_polledOnce { false };
  bool m_askedFirmware { false };
  ThermalLimits m_limits {};
  bool m_hasLimits { false };
  bool m_askedLimits { false };
  bool m_limitsRefused { false }; // a reply came that this firmware's layout cannot be read from
  uint32_t m_lastLimitsAskMs { 0 };
  uint32_t m_limitsReadMs { 0 };
  BmsValues m_bms {};
  bool m_bmsSeen { false }; // a reply showed a BMS since the link came up
  bool m_bmsActive { false };
  uint32_t m_bmsReplyMs { 0 };
  uint32_t m_bmsChangeMs { 0 }; // when the reply last differed from the one before
  uint32_t m_bmsHash { 0 };
  uint32_t m_bmsWaitMs { 0 };
  uint32_t m_lastBmsAskMs { 0 };
  bool m_askedBms { false };
  // Trip baselines: the VESC's counters at the first reply.
  bool m_haveBaseline { false };
  float m_baseWh { 0 };
  float m_baseWhCharged { 0 };
  float m_baseDistance { 0 };
};

}
