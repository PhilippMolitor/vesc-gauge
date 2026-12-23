#include "ui_bindings.h"

#include <cstring>

#include <esp_log.h>

#include "ui/ui.h"

#include "bms_bindings.h"
#include "lvgl_lock.h"
#include "navigation.h"
#include "publish_values.h"
#include "swipe_cache.h"
#include "logic/utils/wmavg.h"

static const char* LOG_TAG = "ui";

static dash::Scales s_scales {};
static dash::Values s_shown {};
static dash::BmsView s_bms_shown {};
static dash::Session s_session {};
static bool s_published = false;
static uint32_t s_sequence = UINT32_MAX;
static WeightedMovingAverage<1000, 100> s_speed;

void ui_bindings_begin()
{
  lvgl_locked([] {
    if (!ui_nav_begin())
      ESP_LOGE(LOG_TAG, "dashboards screen or pager missing");
    ui_bms_begin();
    swipe_cache_attach(ui_nav_pager());
    if (stats)
      swipe_cache_attach(lv_obj_find_by_name(stats, "stats_pager"));
  });
}

void ui_bindings_set_scales(const dash::Scales& scales)
{
  s_scales = scales;
  s_published = false; // percentages and states depend on the scales: rewrite all
}

void ui_bindings_show_page(int page)
{
  lvgl_locked([page] { ui_nav_show_page(page); });
}

static dash::Input input_from(const vesc::Telemetry& t, float smoothed_kmh)
{
  const auto& d = t.derived();
  dash::Input in;
  in.link = static_cast<dash::Link>(static_cast<int>(t.link()));
  in.speedKmh = smoothed_kmh;
  in.batteryPowerW = d.batteryPowerW;
  in.batteryPercent = d.batteryPercent;
  in.voltage = d.batteryVoltageV; // the BMS's when one answers (docs/vesc.md, BMS)
  in.tempMotorC = d.tempMotor;
  in.tempFetC = d.tempFet;
  in.duty = t.values().duty;
  in.fault = static_cast<int>(d.fault);
  in.tripKm = d.tripKm;
  in.tripWh = d.tripWh;
  in.tripWhRegen = d.tripWhRegen;
  in.motorCurrentA = t.values().currentMotor;
  in.batteryCurrentA = d.batteryCurrentA;
  in.vescUptimeMs = t.values().uptimeMs;
  in.vescKm = t.values().distanceAbs / 1000.0f;
  in.vescWh = t.values().wh;
  in.vescWhRegen = t.values().whCharged;
  return in;
}

// The BMS page's input: empty while no BMS answers with fresh values (docs/vesc.md, BMS).
static dash::BmsInput bms_input_from(const vesc::Telemetry& t)
{
  dash::BmsInput in;
  if (!t.bmsActive())
    return in;
  const auto& b = t.bms();
  in.present = true;
  in.packV = b.vTot;
  in.currentA = b.iIn;
  in.hasSoc = b.hasSoc();
  in.soc = b.soc;
  in.soh = b.soh;
  in.cellCount = b.cellCount;
  for (size_t i = 0; i < b.cellCount && i < dash::BMS_VIEW_MAX_CELLS; i++)
    in.cellV[i] = b.cellV[i];
  in.balancing = b.balancing;
  in.tempCount = b.tempCount;
  for (size_t i = 0; i < b.tempCount && i < dash::BMS_VIEW_MAX_TEMPS; i++)
    in.temps[i] = b.temps[i];
  in.tempMaxCell = b.tempMaxCell;
  in.canId = b.canId;
  if (b.hasStatus)
    std::strncpy(in.status, b.status, sizeof(in.status) - 1);
  return in;
}

// The VESC's own ramps replace the settings' fallback once it reported them (docs/vesc.md, Thermal limits).
static dash::Scales effective_scales(const vesc::Telemetry& t)
{
  dash::Scales s = s_scales;
  if (t.hasLimits()) {
    const auto& l = t.limits();
    const auto motor = vesc::driveRamp(l.motorStartC, l.motorEndC, l.accelDecrease);
    const auto fet = vesc::driveRamp(l.fetStartC, l.fetEndC, l.accelDecrease);
    s.motorWarnC = motor.startC;
    s.motorMaxC = motor.endC;
    s.fetWarnC = fet.startC;
    s.fetMaxC = fet.endC;
    s.limitsFromVesc = true;
  }
  return s;
}

void ui_bindings_publish(const vesc::Telemetry& t)
{
  // Smooth speed per VESC reply, not per publish tick, so the filter's time base stays 20 Hz.
  if (t.sequence() != s_sequence) {
    s_sequence = t.sequence();
    s_speed.update(t.derived().speedAbsKmh);
  }

  const dash::Input in = input_from(t, s_speed.filteredValue());
  s_session.update(in, lv_tick_get());
  const dash::Values v = dash::compute(in, effective_scales(t), s_session.stats());
  const dash::Values& old = s_shown;
  const bool all = !s_published;

  const dash::BmsView bms = dash::computeBms(bms_input_from(t));
  const dash::BmsView& bms_old = s_bms_shown;

  lvgl_locked([&] {
    ui_publish_values(v, old, all);
    ui_publish_bms(bms, bms_old, all);
  });

  s_shown = v;
  s_bms_shown = bms;
  s_published = true;
}
