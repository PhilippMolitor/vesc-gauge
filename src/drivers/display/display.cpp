#include "display.h"

#include <Arduino.h>

#include <esp_heap_caps.h>
#include <esp_log.h>

#include "cst820.h"
#include "st7701.h"

static const char* LOG_TAG = "display";

// One LVGL draw buffer in internal DMA RAM (docs/rendering.md, Buffers). The flush copies it into the
// panel's frame buffer with the CPU and returns only when the copy is done, so a second draw buffer
// would never be drawn into while the first one flushes: it would only cost internal RAM.
#define DRAW_BUF_LINES_MAX (80)
#define DRAW_BUF_LINES_MIN (10)
#define DRAW_BUF_LINE_BYTES (ST7701_WIDTH * (ST7701_LCD_PIXEL_BITS / 8))

static display_stats stats {};

static void display_touchpad_update(lv_indev_t* drv, lv_indev_data_t* data)
{
  cst820_event inputs { 0 };
  cst820_read(&inputs);

  if (inputs.points != 0x00) {
    data->point.x = inputs.x;
    data->point.y = inputs.y;
    data->state = LV_INDEV_STATE_PRESSED;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }

  // Gestures are detected by the input points over time
  // if (inputs.gesture != cst820_gesture::NONE) {}
}

// Internal DMA RAM first, fewer lines if that is short, PSRAM as the last resort: a slow screen
// beats no screen (AGENTS.md, rule 1).
static void* display_alloc_draw_buf(uint32_t* size_bytes)
{
  for (uint32_t lines = DRAW_BUF_LINES_MAX; lines >= DRAW_BUF_LINES_MIN; lines /= 2) {
    const uint32_t size = lines * DRAW_BUF_LINE_BYTES;
    void* buf = heap_caps_aligned_alloc(16, size, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (buf) {
      stats.draw_buf_lines = lines;
      stats.draw_buf_internal = true;
      *size_bytes = size;
      return buf;
    }
  }

  const uint32_t size = DRAW_BUF_LINES_MAX * DRAW_BUF_LINE_BYTES;
  void* buf = heap_caps_aligned_alloc(16, size, MALLOC_CAP_SPIRAM);
  if (buf) {
    ESP_LOGE(LOG_TAG, "no internal RAM for the draw buffer, drawing in PSRAM");
    stats.draw_buf_lines = DRAW_BUF_LINES_MAX;
    stats.draw_buf_internal = false;
    *size_bytes = size;
  }
  return buf;
}

void display_init(void)
{
  st7701_init();
  cst820_init();

  lv_init();
  lv_tick_set_cb(millis); // lvgl tick

  // initialize display/buffer
  static lv_display_t* display = lv_display_create(ST7701_WIDTH, ST7701_HEIGHT);
  lv_display_set_flush_cb(display, display_flush);

  uint32_t draw_buf_size = 0;
  void* draw_buf = display_alloc_draw_buf(&draw_buf_size);
  if (draw_buf) {
    lv_display_set_buffers(display, draw_buf, NULL, draw_buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);
  } else {
    // Without a buffer LVGL draws nothing; the rest of the firmware keeps running.
    ESP_LOGE(LOG_TAG, "no memory for a draw buffer, the screen stays dark");
  }
  lv_display_set_resolution(display, ST7701_WIDTH, ST7701_HEIGHT);
  lv_display_set_physical_resolution(display, ST7701_WIDTH, ST7701_HEIGHT);

  // initialize display driver
  static lv_indev_t* indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, display_touchpad_update);
}

void display_flush(lv_display_t* instance, const lv_area_t* area, uint8_t* px_map)
{
  st7701_draw_rect(area->x1, area->y1, area->x2, area->y2, px_map);
  lv_display_flush_ready(instance);
}

display_stats display_get_stats(void)
{
  return stats;
}
