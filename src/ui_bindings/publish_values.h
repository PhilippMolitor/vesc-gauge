#pragma once

// Writes dashboard values to their LVGL subjects (docs/ui.md, Subjects). Shared by the firmware
// (ui_bindings.cpp) and the browser simulator (sim/), so both bind the same way. LVGL and the
// generated UI only: no Arduino or ESP-IDF include. Call with the LVGL lock held.

#include "logic/dashboard/dashboard.h"

#include "ui/ui.h"

// Writes every subject whose value differs from old, or all of them when all is true.
inline void ui_publish_values(const dash::Values& v, const dash::Values& old, bool all)
{
#define PUB_F(field, subject) \
  if (all || v.field != old.field) \
    lv_subject_set_float(&subject, v.field);
#define PUB_I(field, subject) \
  if (all || v.field != old.field) \
    lv_subject_set_int(&subject, v.field);

  PUB_F(speedKmh, speed_kmh)
  PUB_F(speedMs, speed_ms)
  PUB_F(speedMph, speed_mph)
  PUB_I(speedPercent, speed_percent)
  PUB_I(speedWideMs, speed_wide_ms)
  PUB_I(speedWideKmh, speed_wide_kmh)
  PUB_I(speedWideMph, speed_wide_mph)
  PUB_I(powerW, esc_power_watt)
  PUB_F(powerKw, esc_power_kw)
  PUB_I(powerPercent, esc_power_percent)
  PUB_I(regenPercent, esc_regen_percent)
  PUB_I(powerState, esc_power_state)
  PUB_I(dutyPercent, esc_duty_percent)
  PUB_I(dutyState, esc_duty_state)
  PUB_I(fault, esc_fault)
  PUB_I(tempMotor, temp_motor)
  PUB_I(tempFet, temp_fet)
  PUB_I(tempMotorPercent, temp_motor_percent)
  PUB_I(tempFetPercent, temp_fet_percent)
  PUB_I(tempMotorState, temp_motor_state)
  PUB_I(tempFetState, temp_fet_state)
  PUB_I(tempMotorPowerPercent, temp_motor_power_percent)
  PUB_I(tempFetPowerPercent, temp_fet_power_percent)
  PUB_I(thermalState, thermal_state)
  PUB_I(thermalPowerPercent, thermal_power_percent)
  PUB_I(thermalSource, thermal_source)
  PUB_I(tempLimitsVesc, temp_limits_vesc)
  PUB_F(batVoltage, bat_voltage)
  PUB_I(socPercent, bat_soc_percent)
  PUB_I(socState, bat_soc_state)
  PUB_F(tripKm, trip_km)
  PUB_F(tripWh, trip_wh)
  PUB_F(tripWhRegen, trip_wh_regen)
  PUB_F(tripWhKm, trip_wh_km)
  PUB_I(motorA, esc_motor_a)
  PUB_I(batteryA, esc_battery_a)
  PUB_I(link, link_state)
  PUB_I(moving, veh_moving)
  if (all || v.sesTimeS != old.sesTimeS) {
    char buf[16];
    dash::formatDuration(v.sesTimeS, buf, sizeof buf);
    lv_subject_copy_string(&ses_time, buf);
  }
  PUB_F(sesAvgKmh, ses_avg_kmh)
  PUB_F(sesTopKmh, ses_top_kmh)
  PUB_F(sesPeakKw, ses_peak_kw)
  PUB_F(sesRegenKw, ses_regen_kw)
  PUB_I(sesMaxMotor, ses_max_motor)
  PUB_I(sesMaxFet, ses_max_fet)
  PUB_F(sesMinVolt, ses_min_volt)
  if (all || v.vescTimeS != old.vescTimeS) {
    char buf[16];
    dash::formatDuration(v.vescTimeS, buf, sizeof buf);
    lv_subject_copy_string(&vesc_uptime, buf);
  }
  PUB_F(vescKm, vesc_km)
  PUB_F(vescWh, vesc_wh)
  PUB_F(vescWhRegen, vesc_wh_regen)
  PUB_F(vescWhKm, vesc_wh_km)

#undef PUB_F
#undef PUB_I
}
