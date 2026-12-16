#include "settings_model.h"

namespace settings {

template <typename T>
static void clamp_field(T& value, T min, T max, bool& changed)
{
  if (value < min) {
    value = min;
    changed = true;
  } else if (value > max) {
    value = max;
    changed = true;
  }
}

bool clamp(Settings& s)
{
  bool changed = false;

  if (static_cast<uint8_t>(s.speed_unit) > static_cast<uint8_t>(SpeedUnit::MPH)) {
    s.speed_unit = SpeedUnit::KMH;
    changed = true;
  }
  clamp_field<uint8_t>(s.last_page, 0, Limits::PAGE_MAX, changed);

  clamp_field<uint16_t>(s.speed_scale_kmh, Limits::SPEED_SCALE_MIN, Limits::SPEED_SCALE_MAX, changed);
  clamp_field<uint16_t>(s.power_scale_w, Limits::POWER_SCALE_MIN, Limits::POWER_SCALE_MAX, changed);
  clamp_field<uint16_t>(s.regen_scale_w, Limits::REGEN_SCALE_MIN, Limits::REGEN_SCALE_MAX, changed);
  clamp_field<uint8_t>(s.motor_warn_c, Limits::MOTOR_TEMP_MIN, Limits::MOTOR_TEMP_MAX, changed);
  clamp_field<uint8_t>(s.motor_max_c, s.motor_warn_c, Limits::MOTOR_TEMP_MAX, changed);
  clamp_field<uint8_t>(s.fet_warn_c, Limits::FET_TEMP_MIN, Limits::FET_TEMP_MAX, changed);
  clamp_field<uint8_t>(s.fet_max_c, s.fet_warn_c, Limits::FET_TEMP_MAX, changed);

  clamp_field<uint8_t>(s.vesc_can_id, 0, Limits::CAN_ID_MAX, changed);
  for (auto& p : s.vesc_profiles) {
    clamp_field<uint8_t>(p.motor_percent, Limits::PROFILE_MOTOR_MIN, Limits::PROFILE_MOTOR_MAX, changed);
    clamp_field<uint8_t>(p.brake_percent, Limits::PROFILE_BRAKE_MIN, Limits::PROFILE_BRAKE_MAX, changed);
  }
  clamp_field<uint8_t>(s.vesc_profile_default, 0, PROFILE_NONE, changed);

  clamp_field<uint8_t>(s.wled_channel, 0, Limits::CHANNEL_MAX, changed);
  for (auto& a : s.auto_states) {
    clamp_field<uint8_t>(a.preset, AUTO_PRESET_KEEP, AUTO_PRESET_MAX, changed);
    clamp_field<uint8_t>(a.brightness, AUTO_BRIGHTNESS_OFF, AUTO_BRIGHTNESS_KEEP, changed);
  }
  clamp_field<uint8_t>(s.auto_fast_kmh, Limits::FAST_MIN, Limits::FAST_MAX, changed);
  clamp_field<uint16_t>(s.auto_regen_w, Limits::REGEN_MIN, Limits::REGEN_MAX, changed);
  clamp_field<uint8_t>(s.auto_idle_s, Limits::IDLE_MIN, Limits::IDLE_MAX, changed);

  return changed;
}

} // namespace settings
