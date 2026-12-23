#include "profile_bindings.h"

#include <esp_log.h>

#include <Arduino.h>

#include "ui/ui.h"

#include "lvgl_lock.h"
#include "settings_store/store.h"
#include "telemetry/telemetry.h"

namespace {

static const char* LOG_TAG = "profile";

// Values of vesc_prof_set_state and vesc_prof_def_state.
enum State : int {
  IDLE = 0,
  WORKING = 1,
  DONE = 2,
  FAILED = 3,
  NO_LINK = 4,
  MOVING = 5,
  ARMED = 6,
};

constexpr uint32_t FEEDBACK_MS = 2500; // how long a result stays on its button

// Which button the running or last operation belongs to, the slot it was for, and when it ended.
int s_button = 0; // 0 none, 1 set, 2 set as default
int s_slot = 0;
uint32_t s_finished_seen = 0;
uint32_t s_result_ms = 0;
int s_set_state = IDLE;
int s_def_state = IDLE;
int s_active_shown = -2;
bool s_followed_active = false;

vesc::Profile profile_of(int slot)
{
  const auto& p = settings_get().vesc_profiles[slot];
  return vesc::profileFromPercent(p.motor_percent, p.brake_percent);
}

int clamp_slot(int slot)
{
  return slot < 0 ? 0 : (slot >= static_cast<int>(settings::PROFILE_COUNT) ? static_cast<int>(settings::PROFILE_COUNT) - 1 : slot);
}

} // namespace

void profile_bindings_begin()
{
  const int def = settings_get().vesc_profile_default;
  const int slot = def < static_cast<int>(settings::PROFILE_COUNT) ? def : 0;
  lvgl_locked([&] { lv_subject_set_int(&ui_prof_sel, slot); });
}

void profile_bindings_poll()
{
  auto& sw = telemetry_profiles();
  const auto& telemetry = telemetry_get();
  const bool link_ok = telemetry.link() == vesc::Link::OK;

  int cmd = 0, sel = 0, moving = 0;
  lvgl_locked([&] {
    cmd = lv_subject_get_int(&vesc_prof_cmd);
    sel = clamp_slot(lv_subject_get_int(&ui_prof_sel));
    moving = lv_subject_get_int(&veh_moving);
    if (cmd != 0)
      lv_subject_set_int(&vesc_prof_cmd, 0);
  });
  const uint32_t now = millis();

  // A press: refuse it with a reason, or hand the profile of the shown slot to the VESC.
  if (cmd == 1 || cmd == 2) {
    int& state = cmd == 1 ? s_set_state : s_def_state;
    if (!link_ok) {
      state = NO_LINK;
      s_result_ms = now;
    } else if (moving != 0) {
      state = MOVING;
      s_result_ms = now;
    } else if (cmd == 1) {
      if (sw.set(profile_of(sel))) {
        s_button = 1;
        s_slot = sel;
        s_set_state = WORKING;
        s_def_state = IDLE;
        ESP_LOGI(LOG_TAG, "set slot %d until reboot", sel);
      }
    } else {
      switch (sw.store(profile_of(sel))) {
      case vesc::ProfileSwitcher::StoreRequest::ARMED:
        s_def_state = ARMED;
        s_set_state = IDLE;
        break;
      case vesc::ProfileSwitcher::StoreRequest::STARTED:
        s_button = 2;
        s_slot = sel;
        s_def_state = WORKING;
        ESP_LOGI(LOG_TAG, "store slot %d as default", sel);
        break;
      case vesc::ProfileSwitcher::StoreRequest::BUSY:
        break;
      }
    }
  }

  // The apply ended: show how, and remember a stored default.
  if (sw.finished() != s_finished_seen) {
    s_finished_seen = sw.finished();
    const bool ok = sw.outcome() == vesc::ProfileSwitcher::Outcome::DONE;
    int& state = s_button == 2 ? s_def_state : s_set_state;
    state = ok ? DONE : FAILED;
    s_result_ms = now;
    if (ok && s_button == 2)
      lvgl_locked([] { lv_subject_set_int(&set_prof_default, s_slot); }); // settings_bindings_poll stores it
  }
  if (sw.busy()) {
    int& state = s_button == 2 ? s_def_state : s_set_state;
    state = WORKING;
  }

  // Results fade back to the plain label; arming ends with the time or with another profile on screen.
  const bool settled = !sw.busy();
  if (settled && static_cast<uint32_t>(now - s_result_ms) >= FEEDBACK_MS) {
    if (s_set_state >= DONE && s_set_state != ARMED)
      s_set_state = IDLE;
    if (s_def_state >= DONE && s_def_state != ARMED)
      s_def_state = IDLE;
  }
  if (s_def_state == ARMED && !sw.armedFor(profile_of(sel)))
    s_def_state = IDLE;

  // Which slot runs on the VESC: the one whose limits match what it reports now.
  int active = -2;
  if (link_ok && sw.hasLive()) {
    active = -1;
    for (int i = 0; i < static_cast<int>(settings::PROFILE_COUNT); i++) {
      if (sw.liveMatches(profile_of(i))) {
        active = i;
        break;
      }
    }
  }

  lvgl_locked([&] {
    if (lv_subject_get_int(&vesc_prof_set_state) != s_set_state)
      lv_subject_set_int(&vesc_prof_set_state, s_set_state);
    if (lv_subject_get_int(&vesc_prof_def_state) != s_def_state)
      lv_subject_set_int(&vesc_prof_def_state, s_def_state);
    if (active != s_active_shown) {
      s_active_shown = active;
      lv_subject_set_int(&vesc_prof_active, active);
      // the page opens on the profile that runs, once
      if (active >= 0 && !s_followed_active) {
        s_followed_active = true;
        lv_subject_set_int(&ui_prof_sel, active);
      }
    }
  });
}
