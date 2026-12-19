#pragma once

// The BMS stats page (docs/ui.md, BMS page): writes its subjects and draws the cell bars. Shared by the firmware
// (ui_bindings.cpp) and the browser simulator (sim/), so both show the same. LVGL and the generated UI only: no
// Arduino or ESP-IDF include. The values come from lib/Dashboard's computeBms. Runs on the LVGL task, or with the
// lock held.

#include <cstring>

#include <bms_view.h>

#include "navigation.h"
#include "ui.h"

// What the cell bars draw. Written by ui_publish_bms, read by the draw callback: both under the LVGL lock.
inline dash::BmsView& ui_bms_shown()
{
  static dash::BmsView view;
  return view;
}

inline lv_obj_t*& ui_bms_bars()
{
  static lv_obj_t* bars = nullptr;
  return bars;
}

// One bar per cell, drawn straight into the layer: up to 50 bars as objects would cost far more than they are worth.
// The widget is a plain object called "cell_bars" in stats_bms.xml; its box is the track area and 4 px for the baseline.
inline void ui_bms_on_draw(lv_event_t* e)
{
  lv_layer_t* layer = lv_event_get_layer(e);
  lv_obj_t* obj = lv_event_get_current_target_obj(e);
  if (!layer || !obj)
    return;
  const dash::BmsView& v = ui_bms_shown();

  lv_area_t box;
  lv_obj_get_coords(obj, &box);
  const int width = lv_area_get_width(&box);
  const int trackH = lv_area_get_height(&box) - 4;
  if (width <= 0 || trackH <= dash::BMS_BAR_MIN_PX)
    return;

  lv_draw_rect_dsc_t dsc;
  lv_draw_rect_dsc_init(&dsc);
  dsc.bg_opa = LV_OPA_COVER;
  dsc.radius = 0;
  dsc.border_width = 0;

  // the baseline under the bars
  dsc.bg_color = lv_color_hex(0x222222);
  lv_area_t line { box.x1, box.y2 - 1, box.x2, box.y2 };
  lv_draw_rect(layer, &dsc, &line);

  if (!v.present || v.cellCount == 0)
    return;

  const float pitch = static_cast<float>(width) / static_cast<float>(v.cellCount);
  int barW = static_cast<int>(pitch * 0.68f);
  if (barW < 4)
    barW = 4;
  const int lo = v.minMv - dash::BMS_BAR_BELOW_MV;
  const int hi = v.maxMv + dash::BMS_BAR_ABOVE_MV;
  const int bottom = box.y1 + trackH - 1;
  for (int i = 0; i < v.cellCount; i++) {
    const int x1 = box.x1 + static_cast<int>(static_cast<float>(i) * pitch + (pitch - static_cast<float>(barW)) / 2.0f);
    const int x2 = x1 + barW - 1;
    // the empty track, then the filled part on top of it
    dsc.bg_color = lv_color_hex(0x161616);
    lv_area_t track { x1, box.y1, x2, bottom };
    lv_draw_rect(layer, &dsc, &track);

    const bool balancing = i < 64 && ((v.balancing >> i) & 1u);
    const bool weak = v.uneven && v.cellMv[i] == v.minMv;
    dsc.bg_color = lv_color_hex(balancing ? 0x19c3d6 : (weak ? 0xd02626 : 0xc9c9c9));
    const int h = dash::bmsBarPx(v.cellMv[i], lo, hi, trackH);
    lv_area_t fill { x1, bottom - h + 1, x2, bottom };
    lv_draw_rect(layer, &dsc, &fill);
  }
}

// The BMS page sits left of live and is hidden while no BMS answers. It shifts the other pages by a page when it comes
// and goes, so the pager is scrolled back to the page the rider was on (ui_stats_page). A rider who is on the BMS page
// when the BMS goes quiet lands on live. Runs again from an async call: the hidden flag is set by another observer of
// bms_present, which may run after this one.
inline void ui_bms_keep_page()
{
  ui_stats_show(lv_subject_get_int(&ui_stats_page));
}

inline void ui_bms_keep_page_async(void*)
{
  ui_bms_keep_page();
}

inline void ui_bms_on_present(lv_observer_t*, lv_subject_t*)
{
  ui_bms_keep_page();
  lv_async_call(ui_bms_keep_page_async, nullptr);
}

// Hooks the cell bars and the page hiding. Call once after ui_init, with the LVGL lock held.
inline void ui_bms_begin()
{
  if (!stats)
    return;
  ui_bms_bars() = lv_obj_find_by_name(stats, "cell_bars");
  if (ui_bms_bars())
    lv_obj_add_event_cb(ui_bms_bars(), ui_bms_on_draw, LV_EVENT_DRAW_MAIN, nullptr);
  lv_subject_add_observer(&bms_present, ui_bms_on_present, nullptr);
}

// Writes every subject whose value differs from old, or all of them when all is true, and redraws the bars when the
// cells changed. Call with the LVGL lock held.
inline void ui_publish_bms(const dash::BmsView& v, const dash::BmsView& old, bool all)
{
#define PUB_S(field, subject) \
  if (all || std::strcmp(v.field, old.field) != 0) \
    lv_subject_copy_string(&subject, v.field);
#define PUB_I(expr, field, subject) \
  if (all || (expr) != (old.field)) \
    lv_subject_set_int(&subject, expr);

  PUB_I(v.present ? 1 : 0, present, bms_present)
  PUB_I(v.minState, minState, bms_min_state)
  PUB_I(v.deltaState, deltaState, bms_delta_state)
  PUB_I(v.balState, balState, bms_bal_state)
  PUB_S(pack, bms_t_pack)
  PUB_S(amps, bms_t_amps)
  PUB_S(soc, bms_t_soc)
  PUB_S(soh, bms_t_soh)
  PUB_S(cellMin, bms_t_min)
  PUB_S(cellMax, bms_t_max)
  PUB_S(delta, bms_t_delta)
  PUB_S(hot, bms_t_hot)
  PUB_S(bal, bms_t_bal)
  PUB_S(cells, bms_t_cells)
  PUB_S(range, bms_t_range)
  PUB_S(temps, bms_t_temps)
  PUB_S(status, bms_t_status)

#undef PUB_S
#undef PUB_I

  if (all || !dash::sameBms(v, old)) {
    ui_bms_shown() = v;
    if (ui_bms_bars())
      lv_obj_invalidate(ui_bms_bars());
  }
}
