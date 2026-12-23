#pragma once

// Settings to automations::Config. Headless.

#include "logic/automations/automations.h"
#include "settings_model.h"

namespace settings {

static_assert(AUTO_STATE_COUNT == automations::STATE_COUNT, "one look per automation state");
static_assert(AUTO_BRIGHTNESS_KEEP == automations::BRIGHTNESS_KEEP, "same brightness coding");
static_assert(AUTO_PRESET_KEEP == automations::PRESET_KEEP, "same preset coding");

inline automations::Config automation_config(const Settings& s)
{
  automations::Config c;
  c.enabled = s.wled_enabled && s.auto_enabled;
  for (size_t i = 0; i < AUTO_STATE_COUNT; i++) {
    c.states[i].enabled = s.auto_states[i].enabled;
    c.states[i].look.preset = s.auto_states[i].preset;
    c.states[i].look.brightness = s.auto_states[i].brightness;
  }
  c.fast_kmh = s.auto_fast_kmh;
  c.regen_w = s.auto_regen_w;
  c.idle_delay_ms = static_cast<uint32_t>(s.auto_idle_s) * 1000u;
  c.speed_brightness = s.auto_speed_brightness;
  c.motor_warn_c = s.motor_warn_c;
  c.fet_warn_c = s.fet_warn_c;
  return c;
}

} // namespace settings
