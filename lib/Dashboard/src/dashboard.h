#pragma once

// Turns vehicle telemetry into the values the dashboards show (docs/ui.md, Subjects).
// Headless: no LVGL, Arduino or VESC include, so the rules are tested natively. The glue in
// src/ui_bindings/ fills Input from vesc::Telemetry and writes Values to LVGL subjects.

#include <cstdint>

namespace dash {

// Gauge scales and limits, from settings (docs/settings.md, Model). Defaults match the settings defaults.
struct Scales {
  float speedKmh { 80 }; // speed at a full speed ring
  float powerW { 6000 }; // battery power at a full power arc
  float regenW { 2000 }; // battery power at a full regen arc
  float motorWarnC { 80 };
  float motorMaxC { 100 };
  float fetWarnC { 70 };
  float fetMaxC { 85 };
};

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
};

// One field per subject. States: 0 normal (or low), 1 warm (mid), 2 hot (high); power state -1 is regen.
struct Values {
  float speedKmh { 0 };
  float speedMs { 0 };
  float speedMph { 0 };
  int speedPercent { 0 };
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
  int tempMotorState { 0 };
  int tempFetState { 0 };
  float batVoltage { 0 };
  int socPercent { 0 };
  int socState { 0 };
  float tripKm { 0 };
  float tripWh { 0 };
  float tripWhRegen { 0 };
  float tripWhKm { 0 };
  int link { 0 };
  int moving { 0 };
};

// Pure: same input, same output. Non-finite inputs count as 0; every percent is clamped to 0..100.
Values compute(const Input& in, const Scales& scales) noexcept;

// Which pager page an x scroll offset shows, clamped to 0..pageCount-1. pageWidth must be > 0.
int pageForScroll(int32_t scrollX, int32_t pageWidth, int pageCount) noexcept;

}
