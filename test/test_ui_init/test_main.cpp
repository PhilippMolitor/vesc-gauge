// The generated UI built on real LVGL without a panel (env:ui-tests).

#include <unity.h>

#include <lvgl.h>

#include "ui/ui.h"

static uint8_t draw_buf[480 * 10 * 2] __attribute__((aligned(16)));
static lv_display_t* display = nullptr;

// Counts the times an event reaches the callbacks in the display's list
static uint32_t refr_requests = 0;

static void count_cb(lv_event_t*)
{
  refr_requests++;
}

static uint32_t tick_ms = 0;

void setUp() { }
void tearDown() { }

// Boot regression: each label waiting for its first layout has a callback in the display's event list, and every
// object change walked all of them. That kept the gauge's screen blank for about 10 s (docs/pitfalls.md).
static void test_building_the_screens_does_not_walk_the_display_events()
{
  lv_display_add_event_cb(display, count_cb, LV_EVENT_REFR_REQUEST, nullptr);
  ui_init(nullptr);
  TEST_ASSERT_LESS_THAN_UINT32(100, refr_requests);
}

static void test_labels_leave_the_display_events_after_init()
{
  // LVGL's own callbacks and count_cb; a waiting label would add one each
  TEST_ASSERT_LESS_OR_EQUAL_UINT32(3, lv_display_get_event_count(display));
}

static void test_display_events_work_again_after_init()
{
  refr_requests = 0;
  lv_obj_mark_layout_as_dirty(dashboards);
  TEST_ASSERT_GREATER_THAN_UINT32(0, refr_requests);
}

static void test_boot_screen_draws_in_the_first_pass()
{
  static uint32_t flushed = 0;
  lv_display_set_flush_cb(display, [](lv_display_t* d, const lv_area_t*, uint8_t*) {
    flushed++;
    lv_display_flush_ready(d);
  });
  lv_screen_load(boot_red_create());
  tick_ms += 50;
  lv_timer_handler();
  TEST_ASSERT_GREATER_THAN_UINT32(0, flushed);
}

int main()
{
  lv_init();
  lv_tick_set_cb([]() -> uint32_t { return tick_ms; });
  display = lv_display_create(480, 480);
  lv_display_set_flush_cb(display, [](lv_display_t* d, const lv_area_t*, uint8_t*) { lv_display_flush_ready(d); });
  lv_display_set_buffers(display, draw_buf, nullptr, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

  UNITY_BEGIN();
  RUN_TEST(test_building_the_screens_does_not_walk_the_display_events);
  RUN_TEST(test_labels_leave_the_display_events_after_init);
  RUN_TEST(test_display_events_work_again_after_init);
  RUN_TEST(test_boot_screen_draws_in_the_first_pass);
  return UNITY_END();
}
