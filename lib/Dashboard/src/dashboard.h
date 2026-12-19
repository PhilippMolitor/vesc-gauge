#pragma once

// Turns vehicle telemetry into the values the dashboards show (docs/ui.md, Subjects).
// Headless: no LVGL, Arduino or VESC include, so the rules are tested natively. The glue in
// src/ui_bindings/ fills Input from vesc::Telemetry and writes Values to LVGL subjects.

#include <cstddef>
#include <cstdint>

namespace dash {

// Gauge scales and limits, from settings (docs/settings.md, Model). Defaults match the settings defaults.
struct Scales {
  float speedKmh { 80 }; // speed at a full speed ring
  float powerW { 6000 }; // battery power at a full power arc
  float regenW { 2000 }; // battery power at a full regen arc
  // Temperature ramps: drive power falls linearly from 100 % at warn to 0 % at max. From the VESC's own
  // limits when it reported them (limitsFromVesc), else the settings' fallback values.
  float motorWarnC { 80 };
  float motorMaxC { 100 };
  float fetWarnC { 70 };
  float fetMaxC { 85 };
  bool limitsFromVesc { false };
};

// Thermal state of the motor, the FET, or both (thermal_state subject).
enum class Thermal : int { NORMAL = 0, DERATING = 1, CUT_OFF = 2 };

// Above this the vehicle counts as moving and settings lock.
constexpr float MOVING_KMH = 3.0f;
// Power arc colour bands, percent of the power scale.
constexpr int POWER_MID_PERCENT = 40;
constexpr int POWER_HIGH_PERCENT = 75;
// Duty cycle bands: near 100 % the controller has no headroom left.
constexpr int DUTY_HIGH_PERCENT = 85;
constexpr int DUTY_LIMIT_PERCENT = 95;
// Battery colour bands.
constexpr int SOC_LOW_PERCENT = 20;
constexpr int SOC_MID_PERCENT = 50;
// From this speed (rounded, in the unit shown) a speed has three digits: the Apex design then sets it smaller.
constexpr float SPEED_WIDE = 100.0f;
// Below this distance energy per km is not shown (it would be noise).
constexpr float WH_KM_MIN_KM = 0.1f;

// Same numbering as vesc::Link and the link_state subject.
enum class Link : int { WAITING = 0, OK = 1, STALE = 2, LOST = 3 };

struct Input {
  Link link { Link::WAITING };
  float speedKmh { 0 }; // absolute, already smoothed by the caller
  float batteryPowerW { 0 }; // negative while regenerating
  float batteryPercent { 0 }; // 0 to 100
  float voltage { 0 };
  float tempMotorC { 0 };
  float tempFetC { 0 };
  float duty { 0 }; // -1 to 1
  int fault { 0 };
  float tripKm { 0 };
  float tripWh { 0 };
  float tripWhRegen { 0 };
  float motorCurrentA { 0 }; // signed
  float batteryCurrentA { 0 }; // negative while regenerating
  // The VESC's own counters, since the VESC powered on
  uint32_t vescUptimeMs { 0 };
  float vescKm { 0 };
  float vescWh { 0 };
  float vescWhRegen { 0 };
};

// A longer gap between two session updates (a stalled task) counts as this much, so a stall
// never adds minutes of ride time.
constexpr uint32_t SESSION_MAX_STEP_MS = 1000;
// Below this much ride time the average speed is not shown (it would be noise).
constexpr float SESSION_AVG_MIN_S = 10.0f;
// Voltages at or below this are a missing reading, not sag.
constexpr float SESSION_MIN_VALID_V = 1.0f;

// Peaks and ride time since power-on. Only readings with a healthy link count, so stale or
// missing telemetry never sets a record.
struct SessionStats {
  float movingS { 0 }; // time above MOVING_KMH
  float movingKm { 0 }; // distance covered in that time, from speed
  float topKmh { 0 };
  float peakW { 0 }; // battery power out
  float peakRegenW { 0 }; // regen power, positive
  float maxMotorC { 0 };
  float maxFetC { 0 };
  float minVoltage { 0 }; // 0 until the first valid reading
};

class Session {
  public:
  // Call regularly (the publish rate) with a millisecond clock; wraparound is handled.
  void update(const Input& in, uint32_t nowMs) noexcept;
  const SessionStats& stats() const noexcept { return m_stats; }
  void reset() noexcept;

  private:
  SessionStats m_stats {};
  uint32_t m_lastMs { 0 };
  bool m_started { false };
};

// Writes seconds as H:MM:SS, capped at 99:59:59, negative as 0. Always terminates when size > 0.
// Returns the length written.
size_t formatDuration(int seconds, char* out, size_t size) noexcept;

// One field per subject. States: 0 normal (or low), 1 mid, 2 high; power state -1 is regen; temperature
// states are Thermal values.
struct Values {
  float speedKmh { 0 };
  float speedMs { 0 };
  float speedMph { 0 };
  int speedPercent { 0 };
  int speedWideMs { 0 }; // 1 from 100, per unit: the speed has three digits
  int speedWideKmh { 0 };
  int speedWideMph { 0 };
  int powerW { 0 };
  float powerKw { 0 };
  int powerPercent { 0 };
  int regenPercent { 0 };
  int powerState { 0 };
  int dutyPercent { 0 };
  int dutyState { 0 };
  int fault { 0 };
  int tempMotor { 0 };
  int tempFet { 0 };
  int tempMotorPercent { 0 };
  int tempFetPercent { 0 };
  int tempMotorState { 0 }; // Thermal: 0 normal, 1 derating, 2 cut off
  int tempFetState { 0 };
  int tempMotorPowerPercent { 100 }; // drive power the motor temperature still allows
  int tempFetPowerPercent { 100 };
  int thermalState { 0 }; // the worse of motor and FET
  int thermalPowerPercent { 100 }; // the lower of motor and FET
  int thermalSource { 0 }; // what limits power: 0 nothing, 1 motor, 2 FET
  int tempLimitsVesc { 0 }; // 1 when the ramps are the VESC's own
  float batVoltage { 0 };
  int socPercent { 0 };
  int socState { 0 };
  float tripKm { 0 };
  float tripWh { 0 };
  float tripWhRegen { 0 };
  float tripWhKm { 0 };
  int motorA { 0 };
  int batteryA { 0 };
  int link { 0 };
  int moving { 0 };
  // Session (since power-on)
  int sesTimeS { 0 };
  float sesAvgKmh { 0 };
  float sesTopKmh { 0 };
  float sesPeakKw { 0 };
  float sesRegenKw { 0 };
  int sesMaxMotor { 0 };
  int sesMaxFet { 0 };
  float sesMinVolt { 0 };
  // Since the VESC powered on
  int vescTimeS { 0 };
  float vescKm { 0 };
  float vescWh { 0 };
  float vescWhRegen { 0 };
  float vescWhKm { 0 };
};

// Pure: same input, same output. Non-finite inputs count as 0; every percent is clamped to 0..100.
Values compute(const Input& in, const Scales& scales, const SessionStats& session = {}) noexcept;

// Which pager page an x scroll offset shows, clamped to 0..pageCount-1. pageWidth must be > 0.
int pageForScroll(int32_t scrollX, int32_t pageWidth, int pageCount) noexcept;

// Stats page ids, as written to ui_stats_page. They do not change when the BMS page comes and goes.
constexpr int STATS_LIVE = 0;
constexpr int STATS_SESSION = 1;
constexpr int STATS_BMS = 2;

// The stats pager shows BMS, live, session from the left; the BMS page is only there while a BMS answers.
// Which stats page id an x scroll offset shows.
int statsPageForScroll(int32_t scrollX, int32_t pageWidth, bool bmsPresent) noexcept;

// The position in the pager (counting only the pages that are there) of a stats page id. The BMS page, when no BMS
// answers, falls back to live. Unknown ids show live.
int statsPosition(int pageId, bool bmsPresent) noexcept;

}
