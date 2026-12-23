#pragma once

// Everything the rider can change on the display (docs/settings.md, Model).
// Headless: no Arduino, ESP-IDF or LVGL include.

#include <stddef.h>
#include <stdint.h>

namespace settings {

enum class SpeedUnit : uint8_t {
  MS = 0,
  KMH = 1,
  MPH = 2,
};

// One WLED look per automation state, in automations::State order.
static constexpr size_t AUTO_STATE_COUNT = 7;
static constexpr uint8_t AUTO_PRESET_KEEP = 0; // presets 1 to 16
static constexpr uint8_t AUTO_PRESET_MAX = 16;
static constexpr uint8_t AUTO_BRIGHTNESS_OFF = 0; // levels 1 to 10
static constexpr uint8_t AUTO_BRIGHTNESS_KEEP = 11;

struct AutoState {
  bool enabled = true;
  uint8_t preset = AUTO_PRESET_KEEP;
  uint8_t brightness = AUTO_BRIGHTNESS_KEEP;
};

// VESC motor profiles (docs/settings.md, VESC profiles): fixed slots, each a motor and a braking current share.
static constexpr size_t PROFILE_COUNT = 4;
static constexpr uint8_t PROFILE_NONE = PROFILE_COUNT; // as the default slot: the gauge stored none in the VESC

struct VescProfile {
  uint8_t motor_percent = 100; // share of the VESC's motor current limit
  uint8_t brake_percent = 100; // share of its braking (regen) current limit
};

struct Settings {
  // display
  SpeedUnit speed_unit = SpeedUnit::KMH;
  uint8_t last_page = 0;

  // gauge
  uint16_t speed_scale_kmh = 80;
  uint16_t power_scale_w = 6000;
  uint16_t regen_scale_w = 2000;
  uint8_t motor_warn_c = 80;
  uint8_t motor_max_c = 100;
  uint8_t fet_warn_c = 70;
  uint8_t fet_max_c = 85;

  // vesc
  uint8_t vesc_can_id = 0; // 0: the VESC on UART
  VescProfile vesc_profiles[PROFILE_COUNT] = {
    { 35, 50 }, // eco
    { 60, 75 }, // city
    { 85, 100 }, // sport
    { 100, 100 }, // max
  };
  uint8_t vesc_profile_default = PROFILE_NONE; // the slot last stored as the VESC's default

  // wled
  bool wled_enabled = true;
  uint8_t wled_channel = 0; // 0: scan 1 to 14
  bool auto_enabled = true;
  AutoState auto_states[AUTO_STATE_COUNT] = {
    { true, 1, 3 }, // idle
    { true, 2, 6 }, // riding
    { true, 3, 10 }, // fast
    { true, 4, 8 }, // regen
    { true, 5, 10 }, // hot
    { true, AUTO_PRESET_KEEP, 2 }, // link lost
    { true, 6, 10 }, // fault
  };
  uint8_t auto_fast_kmh = 40;
  uint16_t auto_regen_w = 300;
  uint8_t auto_idle_s = 5;
  bool auto_speed_brightness = false;
};

// Ranges (docs/settings.md, Model).
struct Limits {
  static constexpr uint8_t PAGE_MAX = 15;
  static constexpr uint16_t SPEED_SCALE_MIN = 10, SPEED_SCALE_MAX = 200;
  static constexpr uint16_t POWER_SCALE_MIN = 500, POWER_SCALE_MAX = 30000;
  static constexpr uint16_t REGEN_SCALE_MIN = 100, REGEN_SCALE_MAX = 10000;
  static constexpr uint8_t MOTOR_TEMP_MIN = 40, MOTOR_TEMP_MAX = 150;
  static constexpr uint8_t FET_TEMP_MIN = 40, FET_TEMP_MAX = 110;
  static constexpr uint8_t CAN_ID_MAX = 253;
  static constexpr uint8_t PROFILE_MOTOR_MIN = 10, PROFILE_MOTOR_MAX = 100;
  static constexpr uint8_t PROFILE_BRAKE_MIN = 0, PROFILE_BRAKE_MAX = 100;
  static constexpr uint8_t CHANNEL_MAX = 14;
  static constexpr uint8_t FAST_MIN = 10, FAST_MAX = 150;
  static constexpr uint16_t REGEN_MIN = 50, REGEN_MAX = 5000;
  static constexpr uint8_t IDLE_MIN = 1, IDLE_MAX = 120;
};

// Brings every field into its range. Returns true if anything changed.
bool clamp(Settings& s);

} // namespace settings
