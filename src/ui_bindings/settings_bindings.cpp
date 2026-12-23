#include "settings_bindings.h"

#include "ui/ui.h"

#include "lvgl_lock.h"
#include "settings_store/store.h"
#include "ui_bindings.h"
#include "wled_esp_now/wled_service.h"

namespace {

using settings::Settings;

// One settings field per subject. get and set convert between the field and the subject's int.
struct Binding {
  lv_subject_t* subject;
  int (*get)(const Settings&);
  void (*set)(Settings&, int);
};

#define BIND(subject, expr, type)                                                     \
  Binding                                                                             \
  {                                                                                   \
    &subject, [](const Settings& s) -> int { return static_cast<int>(s.expr); },      \
        [](Settings& s, int v) { s.expr = static_cast<type>(v); }                     \
  }
#define BIND_BOOL(subject, expr)                                         \
  Binding                                                                \
  {                                                                      \
    &subject, [](const Settings& s) -> int { return s.expr ? 1 : 0; },   \
        [](Settings& s, int v) { s.expr = v != 0; }                      \
  }
#define BIND_STATE(i, subj_en, subj_preset, subj_bri)                                         \
  BIND_BOOL(subj_en, auto_states[i].enabled), BIND(subj_preset, auto_states[i].preset, uint8_t), \
      BIND(subj_bri, auto_states[i].brightness, uint8_t)

// Values outside a field's type range are clamped before the cast; clamp() then applies the real range.
int fit(int v, int lo, int hi)
{
  return v < lo ? lo : (v > hi ? hi : v);
}

const Binding BINDINGS[] = {
  BIND(ui_speed_unit, speed_unit, settings::SpeedUnit),
  BIND(set_speed_scale, speed_scale_kmh, uint16_t),
  BIND(set_power_scale, power_scale_w, uint16_t),
  BIND(set_regen_scale, regen_scale_w, uint16_t),
  BIND(set_motor_warn, motor_warn_c, uint8_t),
  BIND(set_motor_max, motor_max_c, uint8_t),
  BIND(set_fet_warn, fet_warn_c, uint8_t),
  BIND(set_fet_max, fet_max_c, uint8_t),
  BIND(set_vesc_can_id, vesc_can_id, uint8_t),
  BIND(set_prof0_motor, vesc_profiles[0].motor_percent, uint8_t),
  BIND(set_prof0_brake, vesc_profiles[0].brake_percent, uint8_t),
  BIND(set_prof1_motor, vesc_profiles[1].motor_percent, uint8_t),
  BIND(set_prof1_brake, vesc_profiles[1].brake_percent, uint8_t),
  BIND(set_prof2_motor, vesc_profiles[2].motor_percent, uint8_t),
  BIND(set_prof2_brake, vesc_profiles[2].brake_percent, uint8_t),
  BIND(set_prof3_motor, vesc_profiles[3].motor_percent, uint8_t),
  BIND(set_prof3_brake, vesc_profiles[3].brake_percent, uint8_t),
  BIND(set_prof_default, vesc_profile_default, uint8_t),
  BIND_BOOL(set_wled_enabled, wled_enabled),
  BIND(set_wled_channel, wled_channel, uint8_t),
  BIND_BOOL(set_auto_enabled, auto_enabled),
  BIND(set_auto_fast_kmh, auto_fast_kmh, uint8_t),
  BIND(set_auto_regen_w, auto_regen_w, uint16_t),
  BIND(set_auto_idle_s, auto_idle_s, uint8_t),
  BIND_BOOL(set_auto_speed_bri, auto_speed_brightness),
  BIND_STATE(0, set_auto_idle_en, set_auto_idle_preset, set_auto_idle_bri),
  BIND_STATE(1, set_auto_riding_en, set_auto_riding_preset, set_auto_riding_bri),
  BIND_STATE(2, set_auto_fast_en, set_auto_fast_preset, set_auto_fast_bri),
  BIND_STATE(3, set_auto_regen_en, set_auto_regen_preset, set_auto_regen_bri),
  BIND_STATE(4, set_auto_hot_en, set_auto_hot_preset, set_auto_hot_bri),
  BIND_STATE(5, set_auto_lost_en, set_auto_lost_preset, set_auto_lost_bri),
  BIND_STATE(6, set_auto_fault_en, set_auto_fault_preset, set_auto_fault_bri),
};

constexpr size_t BINDING_COUNT = sizeof(BINDINGS) / sizeof(BINDINGS[0]);

// What the subjects held after the firmware last wrote or read them: a difference is a change on the screen.
int s_seen[BINDING_COUNT];
int s_seen_power = 1;
int s_seen_bri = 5;
int s_shown_state = -1;

// Writes settings into the subjects that differ. Lock held.
void write_subjects(const Settings& s)
{
  for (size_t i = 0; i < BINDING_COUNT; i++) {
    const int v = BINDINGS[i].get(s);
    if (lv_subject_get_int(BINDINGS[i].subject) != v)
      lv_subject_set_int(BINDINGS[i].subject, v);
    s_seen[i] = v;
  }
}

} // namespace

void settings_bindings_begin()
{
  char mac[18];
  wled_service_mac_string(mac, sizeof(mac));
  lvgl_locked([&] {
    write_subjects(settings_get());
    lv_subject_copy_string(&wled_mac, mac);
    s_seen_power = lv_subject_get_int(&wled_power);
    s_seen_bri = lv_subject_get_int(&wled_bri);
  });
  ui_bindings_show_page(settings_get().last_page);
}

void settings_bindings_poll()
{
  // read under the lock, act without it: settings listeners take the lock themselves
  bool changed = false;
  int values[BINDING_COUNT];
  int power = 0, bri = 0, test = 0, page = 0;
  lvgl_locked([&] {
    for (size_t i = 0; i < BINDING_COUNT; i++) {
      values[i] = lv_subject_get_int(BINDINGS[i].subject);
      changed |= values[i] != s_seen[i];
    }
    power = lv_subject_get_int(&wled_power);
    bri = lv_subject_get_int(&wled_bri);
    test = lv_subject_get_int(&wled_test);
    page = lv_subject_get_int(&ui_page);
    if (test != 0)
      lv_subject_set_int(&wled_test, 0);
  });

  if (changed) {
    settings_update([&](Settings& s) {
      for (size_t i = 0; i < BINDING_COUNT; i++) {
        if (values[i] != s_seen[i])
          BINDINGS[i].set(s, fit(values[i], 0, 65535));
      }
    });
  }

  // the last dashboard page comes back after a reboot
  if (page != settings_get().last_page)
    settings_update([&](Settings& s) { s.last_page = static_cast<uint8_t>(fit(page, 0, 255)); });

  if (power != s_seen_power) {
    s_seen_power = power;
    wled_service_manual_power(power != 0);
  }
  if (bri != s_seen_bri) {
    s_seen_bri = bri;
    wled_service_manual_brightness(static_cast<uint8_t>(fit(bri, 1, 10)));
  }
  if (test >= 1 && test <= static_cast<int>(automations::STATE_COUNT))
    wled_service_test(static_cast<automations::State>(test - 1));

  const int state = static_cast<int>(wled_service_state());
  lvgl_locked([&] {
    if (changed)
      write_subjects(settings_get()); // shows the clamped values, e.g. a max raised to its warn limit
    if (state != s_shown_state) {
      s_shown_state = state;
      lv_subject_set_int(&wled_state, state);
    }
  });
}
