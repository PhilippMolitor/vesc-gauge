// Browser simulator entry (docs/ui.md, Simulator): runs the generated UI in an SDL canvas and feeds it
// either raw subjects or telemetry inputs through the same dash::compute the firmware uses.

#include <cmath>
#include <cstring>

#include <emscripten.h>

#include "lvgl.h"
#include "ui.h"

#include <dashboard.h>

#include "sim_subjects.h"
#include "ui_bindings/bms_bindings.h"
#include "ui_bindings/navigation.h"
#include "ui_bindings/publish_values.h"

static dash::Input s_in {};
static dash::Scales s_scales {};
static dash::Values s_shown {};
static dash::BmsInput s_bms_in {};
static dash::BmsView s_bms_shown {};
static bool s_bms_published = false;
static dash::Session s_session {};
static bool s_live = true;
static bool s_dirty = true;
static bool s_published = false;

static const sim_subject_t* find_subject(const char* name)
{
  if (!name)
    return nullptr;
  for (int i = 0; i < sim_subject_count; i++)
    if (std::strcmp(sim_subjects[i].name, name) == 0)
      return &sim_subjects[i];
  return nullptr;
}

extern "C" {

// Sets an int or float subject by name. Returns 0 for an unknown name.
EMSCRIPTEN_KEEPALIVE int sim_subject_set(const char* name, double value)
{
  const auto* s = find_subject(name);
  if (!s || !std::isfinite(value))
    return 0;
  if (s->type == SIM_SUBJECT_INT)
    lv_subject_set_int(s->subject, static_cast<int32_t>(std::lround(value)));
  else
    lv_subject_set_float(s->subject, static_cast<float>(value));
  return 1;
}

// Reads an int or float subject by name; NaN for an unknown name.
EMSCRIPTEN_KEEPALIVE double sim_subject_get(const char* name)
{
  const auto* s = find_subject(name);
  if (!s)
    return NAN;
  return s->type == SIM_SUBJECT_INT ? lv_subject_get_int(s->subject) : lv_subject_get_float(s->subject);
}

// Sets one telemetry input of dash::compute. Returns 0 for an unknown field.
EMSCRIPTEN_KEEPALIVE int sim_input_set(const char* field, double value)
{
  if (!field)
    return 0;
  const float v = static_cast<float>(value);
  if (!std::strcmp(field, "link"))
    s_in.link = static_cast<dash::Link>(static_cast<int>(value) < 0 ? 0 : (static_cast<int>(value) > 3 ? 3 : static_cast<int>(value)));
  else if (!std::strcmp(field, "speed_kmh"))
    s_in.speedKmh = v;
  else if (!std::strcmp(field, "power_w"))
    s_in.batteryPowerW = v;
  else if (!std::strcmp(field, "battery_percent"))
    s_in.batteryPercent = v;
  else if (!std::strcmp(field, "voltage"))
    s_in.voltage = v;
  else if (!std::strcmp(field, "temp_motor"))
    s_in.tempMotorC = v;
  else if (!std::strcmp(field, "temp_fet"))
    s_in.tempFetC = v;
  else if (!std::strcmp(field, "duty"))
    s_in.duty = v;
  else if (!std::strcmp(field, "fault"))
    s_in.fault = static_cast<int>(value);
  else if (!std::strcmp(field, "trip_km"))
    s_in.tripKm = v;
  else if (!std::strcmp(field, "trip_wh"))
    s_in.tripWh = v;
  else if (!std::strcmp(field, "trip_wh_regen"))
    s_in.tripWhRegen = v;
  else if (!std::strcmp(field, "motor_a"))
    s_in.motorCurrentA = v;
  else if (!std::strcmp(field, "battery_a"))
    s_in.batteryCurrentA = v;
  else if (!std::strcmp(field, "vesc_uptime_s"))
    s_in.vescUptimeMs = value <= 0 ? 0u : (value >= 4294967.0 ? 0xFFFFFFFFu : static_cast<uint32_t>(value * 1000.0));
  else if (!std::strcmp(field, "vesc_km"))
    s_in.vescKm = v;
  else if (!std::strcmp(field, "vesc_wh"))
    s_in.vescWh = v;
  else if (!std::strcmp(field, "vesc_wh_regen"))
    s_in.vescWhRegen = v;
  else
    return 0;
  s_dirty = true;
  return 1;
}

// Sets one BMS input (the BMS stats page). Returns 0 for an unknown field. Cells, temperatures and the
// status text have their own calls.
EMSCRIPTEN_KEEPALIVE int sim_bms_set(const char* field, double value)
{
  if (!field)
    return 0;
  const float v = static_cast<float>(value);
  if (!std::strcmp(field, "present"))
    s_bms_in.present = value != 0;
  else if (!std::strcmp(field, "pack_v"))
    s_bms_in.packV = v;
  else if (!std::strcmp(field, "current_a"))
    s_bms_in.currentA = v;
  else if (!std::strcmp(field, "has_soc"))
    s_bms_in.hasSoc = value != 0;
  else if (!std::strcmp(field, "soc"))
    s_bms_in.soc = v;
  else if (!std::strcmp(field, "soh"))
    s_bms_in.soh = v;
  else if (!std::strcmp(field, "cell_count"))
    s_bms_in.cellCount = value <= 0 ? 0 : (value >= 255 ? 255 : static_cast<uint8_t>(value));
  else if (!std::strcmp(field, "temp_count"))
    s_bms_in.tempCount = value <= 0 ? 0 : (value >= 255 ? 255 : static_cast<uint8_t>(value));
  else if (!std::strcmp(field, "temp_max_cell"))
    s_bms_in.tempMaxCell = v;
  else if (!std::strcmp(field, "can_id"))
    s_bms_in.canId = value <= 0 ? 0 : (value >= 255 ? 255 : static_cast<uint8_t>(value));
  else if (!std::strcmp(field, "balancing_lo"))
    s_bms_in.balancing = (s_bms_in.balancing & 0xFFFFFFFF00000000ull) | static_cast<uint32_t>(value);
  else if (!std::strcmp(field, "balancing_hi"))
    s_bms_in.balancing = (s_bms_in.balancing & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(value)) << 32);
  else
    return 0;
  return 1;
}

// Sets the voltage of cell i, in V. Returns 0 for an index out of range.
EMSCRIPTEN_KEEPALIVE int sim_bms_cell(int i, double volts)
{
  if (i < 0 || i >= static_cast<int>(dash::BMS_VIEW_MAX_CELLS))
    return 0;
  s_bms_in.cellV[i] = static_cast<float>(volts);
  return 1;
}

// Sets the temperature of sensor i, in °C. Returns 0 for an index out of range.
EMSCRIPTEN_KEEPALIVE int sim_bms_temp(int i, double celsius)
{
  if (i < 0 || i >= static_cast<int>(dash::BMS_VIEW_MAX_TEMPS))
    return 0;
  s_bms_in.temps[i] = static_cast<float>(celsius);
  return 1;
}

// Sets the BMS's status text.
EMSCRIPTEN_KEEPALIVE void sim_bms_status(const char* text)
{
  std::memset(s_bms_in.status, 0, sizeof s_bms_in.status);
  if (text)
    std::strncpy(s_bms_in.status, text, sizeof s_bms_in.status - 1);
}

// Scrolls the stats pager to a page without animation and writes ui_stats_page. 0 for a page that is not there.
EMSCRIPTEN_KEEPALIVE int sim_show_stats_page(int page)
{
  lv_obj_t* pager = stats ? lv_obj_find_by_name(stats, "stats_pager") : nullptr;
  if (!pager || page < 0 || page >= static_cast<int>(lv_obj_get_child_count(pager)))
    return 0;
  lv_obj_update_layout(stats);
  lv_obj_scroll_to_view(lv_obj_get_child(pager, page), LV_ANIM_OFF);
  lv_subject_set_int(&ui_stats_page, page);
  return 1;
}

// Sets one gauge scale or limit. Returns 0 for an unknown field.
EMSCRIPTEN_KEEPALIVE int sim_scale_set(const char* field, double value)
{
  if (!field)
    return 0;
  const float v = static_cast<float>(value);
  if (!std::strcmp(field, "power_w"))
    s_scales.powerW = v;
  else if (!std::strcmp(field, "regen_w"))
    s_scales.regenW = v;
  else if (!std::strcmp(field, "motor_warn"))
    s_scales.motorWarnC = v;
  else if (!std::strcmp(field, "motor_max"))
    s_scales.motorMaxC = v;
  else if (!std::strcmp(field, "fet_warn"))
    s_scales.fetWarnC = v;
  else if (!std::strcmp(field, "fet_max"))
    s_scales.fetMaxC = v;
  else if (!std::strcmp(field, "speed_kmh"))
    s_scales.speedKmh = v;
  else
    return 0;
  s_published = false;
  s_dirty = true;
  return 1;
}

// 1: inputs drive the subjects through dash::compute (default). 0: subjects are set directly.
EMSCRIPTEN_KEEPALIVE void sim_inputs_live(int on)
{
  s_live = on != 0;
  s_published = false;
  s_dirty = true;
}

// Loads "dashboards", "settings_screen", "boot_red" or "boot". Returns 0 for an unknown name.
EMSCRIPTEN_KEEPALIVE int sim_load_screen(const char* name)
{
  if (!name)
    return 0;
  if (!std::strcmp(name, "dashboards"))
    lv_screen_load(dashboards);
  else if (!std::strcmp(name, "settings_screen"))
    lv_screen_load(settings_screen);
  else if (!std::strcmp(name, "boot_red"))
    lv_screen_load(boot_red_create());
  else if (!std::strcmp(name, "boot"))
    lv_screen_load(boot_create());
  else if (!std::strcmp(name, "stats"))
    lv_screen_load(stats);
  else if (!std::strcmp(name, "settings"))
    lv_screen_load(settings_screen);
  else
    return 0;
  return 1;
}

// Scrolls the pager to a page without animation, as ui_bindings_show_page does on the device.
EMSCRIPTEN_KEEPALIVE int sim_show_page(int page)
{
  if (!ui_nav_pager() || page < 0 || page >= static_cast<int>(lv_obj_get_child_count(ui_nav_pager())))
    return 0;
  ui_nav_show_page(page);
  return 1;
}

// The screen shown: 0 dashboards, 1 stats, 2 settings, 3 any other.
EMSCRIPTEN_KEEPALIVE int sim_screen()
{
  lv_obj_t* s = lv_screen_active();
  return s == dashboards ? 0 : (s == stats ? 1 : (s == settings_screen ? 2 : 3));
}

// Pointer state as LVGL sees it: 0 x, 1 y, 2 pressed, 3 pager scroll x. For checking input in tests.
EMSCRIPTEN_KEEPALIVE int sim_pointer(int which)
{
  lv_indev_t* indev = lv_indev_get_next(nullptr);
  lv_point_t p { 0, 0 };
  if (indev)
    lv_indev_get_point(indev, &p);
  switch (which) {
  case 0:
    return p.x;
  case 1:
    return p.y;
  case 2:
    return indev && lv_indev_get_state(indev) == LV_INDEV_STATE_PRESSED ? 1 : 0;
  case 3:
    return ui_nav_pager() ? lv_obj_get_scroll_x(ui_nav_pager()) : 0;
  default:
    return 0;
  }
}

}

static void frame()
{
  // The session runs on every frame, as the firmware's runs on every publish tick.
  if (s_live) {
    s_session.update(s_in, lv_tick_get());
    const dash::Values v = dash::compute(s_in, s_scales, s_session.stats());
    ui_publish_values(v, s_shown, !s_published);
    s_shown = v;
    s_published = true;
    s_dirty = false;
  }
  // The BMS page: from the inputs, through the same computeBms the firmware uses.
  const dash::BmsView bms = dash::computeBms(s_bms_in);
  ui_publish_bms(bms, s_bms_shown, !s_bms_published);
  s_bms_shown = bms;
  s_bms_published = true;
  lv_timer_handler();
}

int main()
{
  lv_init();
  lv_sdl_window_create(480, 480);
  lv_sdl_mouse_create();
  ui_init(nullptr);

  ui_nav_begin();
  ui_bms_begin();

  // A rider on the move with a healthy link, so the first frame shows a populated dashboard.
  s_in.link = dash::Link::OK;
  s_in.speedKmh = 48;
  s_in.batteryPowerW = 2100;
  s_in.batteryPercent = 72;
  s_in.voltage = 71.4f;
  s_in.tempMotorC = 58;
  s_in.tempFetC = 41;
  s_in.duty = 0.38f;
  s_in.tripKm = 12.4f;
  s_in.tripWh = 318;
  s_in.tripWhRegen = 41;

  lv_screen_load(dashboards);
  EM_ASM({ if (Module.onSimReady) Module.onSimReady(); });
  emscripten_set_main_loop(frame, 0, 1);
  return 0;
}
