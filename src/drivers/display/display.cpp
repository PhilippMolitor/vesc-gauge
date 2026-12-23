#include "display.h"

#include <Arduino.h>

#include <esp_heap_caps.h>
#include <esp_log.h>

#include "logic/utils/touch_filter.h"

#include <atomic>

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

// Touch is sampled by its own task, every TOUCH_SAMPLE_PERIOD_MS, and LVGL's read callback only takes the latest result.
// LVGL reads its inputs once per pass of lv_timer_handler, and a frame in a swipe takes 75 to 100 ms to draw
// (docs/rendering.md), so reading in the callback sampled the finger at about 10 Hz during a swipe, and the filter
// below would have lifted the finger up to two frames late. The sampler keeps its pace while LVGL draws.
static constexpr uint32_t TOUCH_SAMPLE_PERIOD_MS = 10;
static constexpr uint32_t TOUCH_TASK_STACK_BYTES = 4096;
static constexpr BaseType_t TOUCH_TASK_CORE = 0; // LVGL is on core 1
static constexpr UBaseType_t TOUCH_TASK_PRIORITY = 4; // below lvgl (5), above the loop task (1)

// pressed in bit 31, x in bits 16 to 24, y in bits 0 to 8: one word, so the LVGL task never sees half of a sample.
static std::atomic<uint32_t> touch_latest { 0 };

static uint32_t touch_pack(const touch::State& s)
{
  return (s.pressed ? 0x80000000u : 0u) | ((uint32_t(s.x) & 0x1FFu) << 16) | (uint32_t(s.y) & 0x1FFu);
}

static void touch_sampler_run(void*)
{
  touch::Filter filter;
  TickType_t wake = xTaskGetTickCount();
  for (;;) {
    cst820_event inputs {};
    touch::Read read = touch::Read::FAILED;
    if (cst820_read(&inputs))
      read = inputs.points != 0x00 ? touch::Read::FINGER : touch::Read::EMPTY;
    touch_latest.store(touch_pack(filter.update(read, inputs.x, inputs.y)), std::memory_order_relaxed);
    vTaskDelayUntil(&wake, pdMS_TO_TICKS(TOUCH_SAMPLE_PERIOD_MS));
  }
}

static void display_touchpad_update(lv_indev_t* drv, lv_indev_data_t* data)
{
  const uint32_t word = touch_latest.load(std::memory_order_relaxed);
  data->point.x = (word >> 16) & 0x1FFu;
  data->point.y = word & 0x1FFu;
  data->state = (word & 0x80000000u) ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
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
  lv_timer_set_period(lv_indev_get_read_timer(indev), TOUCH_SAMPLE_PERIOD_MS);
  if (xTaskCreatePinnedToCore(touch_sampler_run, "touch", TOUCH_TASK_STACK_BYTES, NULL, TOUCH_TASK_PRIORITY, NULL,
          TOUCH_TASK_CORE)
      != pdPASS)
    ESP_LOGE(LOG_TAG, "touch task not started, the screen ignores touch");
  // LVGL measures the gesture speed in pixels per read: its default of 3 is for 33 ms reads, 1 is about the same speed at 10 ms.
  lv_indev_set_gesture_min_velocity(indev, 1);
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
