#include "ui_bindings.h"

#include <esp_log.h>

#include "ui.h"

#include "lvgl_lock.h"
#include "utils/wmavg.h"

static const char* LOG_TAG = "ui";

static dash::Scales s_scales {};
static dash::Values s_shown {};
static bool s_published = false;
static uint32_t s_sequence = UINT32_MAX;
static WeightedMovingAverage<1000, 100> s_speed;
static lv_obj_t* s_pager = nullptr;

static void on_pager_scroll_end(lv_event_t* e)
{
  auto* pager = lv_event_get_current_target_obj(e);
  const int pages = static_cast<int>(lv_obj_get_child_count(pager));
  const int page = dash::pageForScroll(lv_obj_get_scroll_x(pager), lv_obj_get_content_width(pager), pages);
  if (lv_subject_get_int(&ui_page) != page)
    lv_subject_set_int(&ui_page, page);
}

void ui_bindings_begin()
{
  lvgl_locked([] {
    if (!dashboards) {
      ESP_LOGE(LOG_TAG, "dashboards screen missing");
      return;
    }
    s_pager = lv_obj_find_by_name(dashboards, "pager");
    if (!s_pager) {
      ESP_LOGE(LOG_TAG, "dashboards pager missing");
      return;
    }
    lv_obj_add_event_cb(s_pager, on_pager_scroll_end, LV_EVENT_SCROLL_END, nullptr);
  });
}

void ui_bindings_set_scales(const dash::Scales& scales)
{
  s_scales = scales;
  s_published = false; // percentages and states depend on the scales: rewrite all
}

void ui_bindings_show_page(int page)
{
  lvgl_locked([page] {
    if (!s_pager)
      return;
    const int pages = static_cast<int>(lv_obj_get_child_count(s_pager));
    if (pages <= 0)
      return;
    const int target = page < 0 ? 0 : (page >= pages ? pages - 1 : page);
    lv_obj_update_layout(dashboards);
    lv_obj_scroll_to_view(lv_obj_get_child(s_pager, target), LV_ANIM_OFF);
    lv_subject_set_int(&ui_page, target);
  });
}

static dash::Input input_from(const vesc::Telemetry& t, float smoothed_kmh)
{
  const auto& d = t.derived();
  dash::Input in;
  in.link = static_cast<dash::Link>(static_cast<int>(t.link()));
  in.speedKmh = smoothed_kmh;
  in.batteryPowerW = d.batteryPowerW;
  in.batteryPercent = d.batteryPercent;
  in.voltage = t.values().voltageIn;
  in.tempMotorC = d.tempMotor;
  in.tempFetC = d.tempFet;
  in.duty = t.values().duty;
  in.fault = static_cast<int>(d.fault);
  in.tripKm = d.tripKm;
  in.tripWh = d.tripWh;
  in.tripWhRegen = d.tripWhRegen;
  return in;
}

void ui_bindings_publish(const vesc::Telemetry& t)
{
  // Smooth speed per VESC reply, not per publish tick, so the filter's time base stays 20 Hz.
  if (t.sequence() != s_sequence) {
    s_sequence = t.sequence();
    s_speed.update(t.derived().speedAbsKmh);
  }

  const dash::Values v = dash::compute(input_from(t, s_speed.filteredValue()), s_scales);
  const dash::Values& old = s_shown;
  const bool all = !s_published;

  lvgl_locked([&] {
#define PUB_F(field, subject) \
  if (all || v.field != old.field) \
    lv_subject_set_float(&subject, v.field);
#define PUB_I(field, subject) \
  if (all || v.field != old.field) \
    lv_subject_set_int(&subject, v.field);

    PUB_F(speedKmh, speed_kmh)
    PUB_F(speedMs, speed_ms)
    PUB_F(speedMph, speed_mph)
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
    PUB_F(batVoltage, bat_voltage)
    PUB_I(socPercent, bat_soc_percent)
    PUB_I(socState, bat_soc_state)
    PUB_F(tripKm, trip_km)
    PUB_F(tripWh, trip_wh)
    PUB_F(tripWhRegen, trip_wh_regen)
    PUB_F(tripWhKm, trip_wh_km)
    PUB_I(link, link_state)
    PUB_I(moving, veh_moving)

#undef PUB_F
#undef PUB_I
  });

  s_shown = v;
  s_published = true;
}
