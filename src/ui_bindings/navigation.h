#pragma once

// Screen navigation (docs/ui.md, Navigation). Left and right swipes page through the gauge designs
// and through the stats pages (the pagers scroll themselves); a swipe up opens the technical stats,
// a swipe down opens settings while the vehicle stands still; on stats, a swipe down goes back. On settings, a swipe
// left leaves and a swipe right goes from a page back to the settings menu. Shared by the firmware (ui_bindings.cpp)
// and the browser simulator (sim/): LVGL and the generated UI only. Runs on the LVGL task.

#include <dashboard.h>

#include "ui.h"

constexpr uint32_t UI_NAV_ANIM_MS = 250;

inline lv_obj_t*& ui_nav_pager()
{
  static lv_obj_t* pager = nullptr;
  return pager;
}

// Writes the page a pager shows to the subject passed as user data (ui_page).
inline void ui_nav_on_pager_scroll_end(lv_event_t* e)
{
  auto* pager = lv_event_get_current_target_obj(e);
  auto* subject = static_cast<lv_subject_t*>(lv_event_get_user_data(e));
  if (!pager || !subject)
    return;
  const int pages = static_cast<int>(lv_obj_get_child_count(pager));
  const int page = dash::pageForScroll(lv_obj_get_scroll_x(pager), lv_obj_get_content_width(pager), pages);
  if (lv_subject_get_int(subject) != page)
    lv_subject_set_int(subject, page);
}

// The stats pager holds BMS, live and session in this order. ui_stats_page is the page id (dash::STATS_*), which stays
// the same when the BMS page comes and goes; the pager position does not.
inline void ui_nav_on_stats_scroll_end(lv_event_t* e)
{
  auto* pager = lv_event_get_current_target_obj(e);
  if (!pager)
    return;
  const int id = dash::statsPageForScroll(lv_obj_get_scroll_x(pager), lv_obj_get_content_width(pager),
      lv_subject_get_int(&bms_present) != 0);
  if (lv_subject_get_int(&ui_stats_page) != id)
    lv_subject_set_int(&ui_stats_page, id);
}

// The pager child of a stats page id. The pages are in the XML order: BMS, live, session.
inline lv_obj_t* ui_stats_child(lv_obj_t* pager, int id)
{
  if (!pager)
    return nullptr;
  const uint32_t child = id == dash::STATS_BMS ? 0u : (id == dash::STATS_SESSION ? 2u : 1u);
  return lv_obj_get_child(pager, static_cast<int32_t>(child));
}

// Scrolls the stats pager to a stats page id without animation and writes ui_stats_page. The BMS page without a BMS
// shows live. Returns false when the page is not there. With the lock held.
inline bool ui_stats_show(int id)
{
  lv_obj_t* pager = stats ? lv_obj_find_by_name(stats, "stats_pager") : nullptr;
  if (!pager || lv_obj_get_child_count(pager) < 3 || id < dash::STATS_LIVE || id > dash::STATS_BMS)
    return false;
  if (id == dash::STATS_BMS && lv_subject_get_int(&bms_present) == 0)
    id = dash::STATS_LIVE;
  lv_obj_update_layout(stats);
  lv_obj_scroll_to_view(ui_stats_child(pager, id), LV_ANIM_OFF);
  if (lv_subject_get_int(&ui_stats_page) != id)
    lv_subject_set_int(&ui_stats_page, id);
  return true;
}

// The page dots show only while a pager is being swiped: they fade in when the scroll starts and out a moment after
// it ends. The dots object is passed as user data.
constexpr uint32_t UI_NAV_DOTS_IN_MS = 120;
constexpr uint32_t UI_NAV_DOTS_OUT_MS = 300;
constexpr uint32_t UI_NAV_DOTS_HOLD_MS = 500;

inline void ui_nav_on_pager_scroll_dots(lv_event_t* e)
{
  auto* dots = static_cast<lv_obj_t*>(lv_event_get_user_data(e));
  if (!dots)
    return;
  if (lv_event_get_code(e) == LV_EVENT_SCROLL_BEGIN) {
    if (lv_obj_get_style_opa(dots, LV_PART_MAIN) < LV_OPA_COVER)
      lv_obj_fade_in(dots, UI_NAV_DOTS_IN_MS, 0);
  } else {
    lv_obj_fade_out(dots, UI_NAV_DOTS_OUT_MS, UI_NAV_DOTS_HOLD_MS);
  }
}

inline void ui_nav_hook_dots(lv_obj_t* pager, lv_obj_t* dots)
{
  if (!pager || !dots)
    return;
  lv_obj_add_event_cb(pager, ui_nav_on_pager_scroll_dots, LV_EVENT_SCROLL_BEGIN, dots);
  lv_obj_add_event_cb(pager, ui_nav_on_pager_scroll_dots, LV_EVENT_SCROLL_END, dots);
}

inline void ui_nav_on_gesture(lv_event_t* e)
{
  lv_indev_t* indev = lv_indev_active();
  if (!indev)
    return;
  const lv_dir_t dir = lv_indev_get_gesture_dir(indev);
  lv_obj_t* screen = lv_event_get_current_target_obj(e);

  // A swipe is never also a tap: without this, lifting the finger clicks whatever the swipe started on,
  // which on settings flips a toggle or opens a tile while the screen slides away.
  lv_indev_wait_release(indev);

  // A screen that is sliding out still gets gestures; one more swipe then would chain a second load
  // onto the running animation. Ignore gestures until the last load has finished.
  static uint32_t last_load = 0;
  static bool loaded_once = false;
  if (loaded_once && lv_tick_elaps(last_load) < UI_NAV_ANIM_MS + 50)
    return;

  lv_obj_t* target = nullptr;
  lv_screen_load_anim_t anim = LV_SCREEN_LOAD_ANIM_NONE;
  if (screen == dashboards) {
    if (dir == LV_DIR_TOP && stats) {
      target = stats;
      anim = LV_SCREEN_LOAD_ANIM_MOVE_TOP;
    } else if (dir == LV_DIR_BOTTOM && settings_screen && lv_subject_get_int(&veh_moving) == 0) {
      target = settings_screen;
      anim = LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM;
    }
  } else if (screen == stats && dir == LV_DIR_BOTTOM) {
    target = dashboards;
    anim = LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM;
  } else if (screen == settings_screen) {
    if (dir == LV_DIR_LEFT) {
      target = dashboards;
      anim = LV_SCREEN_LOAD_ANIM_MOVE_LEFT;
    } else if (dir == LV_DIR_RIGHT && lv_subject_get_int(&ui_set_page) != 0) {
      lv_subject_set_int(&ui_set_page, 0);
    }
  }
  if (!target)
    return;
  last_load = lv_tick_get();
  loaded_once = true;
  lv_screen_load_anim(target, anim, UI_NAV_ANIM_MS, 0, false);
}

// Settings always open on the menu: back to it once the screen has slid out, not while it still shows.
inline void ui_nav_on_settings_unloaded(lv_event_t*)
{
  if (lv_subject_get_int(&ui_set_page) != 0)
    lv_subject_set_int(&ui_set_page, 0);
}

// A settings page opens at its top. Each page's scrolling list is named "list".
inline void ui_nav_on_settings_page(lv_observer_t*, lv_subject_t*)
{
  if (!settings_screen)
    return;
  const uint32_t n = lv_obj_get_child_count(settings_screen);
  for (uint32_t i = 0; i < n; i++) {
    if (lv_obj_t* list = lv_obj_find_by_name(lv_obj_get_child(settings_screen, i), "list"))
      lv_obj_scroll_to_y(list, 0, LV_ANIM_OFF);
  }
}

// Hooks page tracking and the swipe gestures. Call once after ui_init, with the LVGL lock held.
// Returns false when the dashboards screen or its pager is missing.
inline bool ui_nav_begin()
{
  if (!dashboards)
    return false;
  ui_nav_pager() = lv_obj_find_by_name(dashboards, "pager");
  if (!ui_nav_pager())
    return false;
  lv_obj_add_event_cb(ui_nav_pager(), ui_nav_on_pager_scroll_end, LV_EVENT_SCROLL_END, &ui_page);
  ui_nav_hook_dots(ui_nav_pager(), lv_obj_find_by_name(dashboards, "page_dots"));
  lv_obj_add_event_cb(dashboards, ui_nav_on_gesture, LV_EVENT_GESTURE, nullptr);
  if (stats) {
    lv_obj_add_event_cb(stats, ui_nav_on_gesture, LV_EVENT_GESTURE, nullptr);
    if (lv_obj_t* stats_pager = lv_obj_find_by_name(stats, "stats_pager")) {
      lv_obj_add_event_cb(stats_pager, ui_nav_on_stats_scroll_end, LV_EVENT_SCROLL_END, nullptr);
      ui_nav_hook_dots(stats_pager, lv_obj_find_by_name(stats, "stats_dots"));
    }
  }
  if (settings_screen) {
    lv_obj_add_event_cb(settings_screen, ui_nav_on_gesture, LV_EVENT_GESTURE, nullptr);
    lv_obj_add_event_cb(settings_screen, ui_nav_on_settings_unloaded, LV_EVENT_SCREEN_UNLOADED, nullptr);
    lv_subject_add_observer(&ui_set_page, ui_nav_on_settings_page, nullptr);
    // The XML cannot set a scroll direction. A list that may scroll sideways takes a sideways drag for an
    // elastic scroll, even with nothing to scroll to, and the swipe never becomes a gesture.
    const uint32_t n = lv_obj_get_child_count(settings_screen);
    for (uint32_t i = 0; i < n; i++) {
      if (lv_obj_t* list = lv_obj_find_by_name(lv_obj_get_child(settings_screen, i), "list"))
        lv_obj_set_scroll_dir(list, LV_DIR_VER);
    }
  }
  return true;
}

// Scrolls the pager to a page without animation and writes ui_page. Clamped. With the lock held.
inline void ui_nav_show_page(int page)
{
  lv_obj_t* pager = ui_nav_pager();
  if (!pager)
    return;
  const int pages = static_cast<int>(lv_obj_get_child_count(pager));
  if (pages <= 0)
    return;
  const int target = page < 0 ? 0 : (page >= pages ? pages - 1 : page);
  lv_obj_update_layout(dashboards);
  lv_obj_scroll_to_view(lv_obj_get_child(pager, target), LV_ANIM_OFF);
  lv_subject_set_int(&ui_page, target);
}
