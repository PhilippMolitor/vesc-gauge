#pragma once

#include <lvgl.h>

struct display_stats {
  uint32_t draw_buf_lines; // 0 when no draw buffer could be allocated
  bool draw_buf_internal; // false when the draw buffer fell back to PSRAM
};

void display_init(void);
void display_flush(lv_display_t* disp, const lv_area_t* area, uint8_t* px_map);
display_stats display_get_stats(void);
