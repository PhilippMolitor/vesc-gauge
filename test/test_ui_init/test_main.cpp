// The generated UI built on real LVGL without a panel (env:ui-tests).

#include <unity.h>

#include <lvgl.h>

#include "logic/utils/boot_windows.h"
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
static void test_init_leaves_the_screens_for_later()
{
  ui_init(nullptr);
  TEST_ASSERT_NOT_NULL(dashboards);
  TEST_ASSERT_NOT_NULL(settings_screen);
  TEST_ASSERT_NOT_NULL(stats);
  TEST_ASSERT_EQUAL_UINT32(0, lv_obj_get_child_count(dashboards));
  TEST_ASSERT_EQUAL_UINT32(0, lv_obj_get_child_count(settings_screen));
  TEST_ASSERT_EQUAL_UINT32(0, lv_obj_get_child_count(stats));
  // the fonts and images the boot screen needs are there, and later screens can still be built
  TEST_ASSERT_NOT_NULL(crixus_italic_lg);
  TEST_ASSERT_TRUE(crixus_italic_lg != LV_FONT_DEFAULT);
  TEST_ASSERT_NOT_NULL(yaiba_logo_black);
  TEST_ASSERT_EQUAL_UINT32(UI_COMPILE_TARGET, ui_get_target());
}

static uint32_t flushed = 0;
static uint32_t boot_loaded_ms = 0;

static void test_boot_screen_draws_before_the_screens_are_built()
{
  boot_loaded_ms = tick_ms;
  lv_screen_load(boot_red_create());
  tick_ms += 50;
  lv_timer_handler();
  TEST_ASSERT_GREATER_THAN_UINT32(0, flushed);
  TEST_ASSERT_EQUAL_UINT32(0, lv_obj_get_child_count(dashboards));
}

static void test_building_the_screens_does_not_walk_the_display_events()
{
  lv_display_add_event_cb(display, count_cb, LV_EVENT_REFR_REQUEST, nullptr);
  TEST_ASSERT_TRUE(ui_build_next());
  TEST_ASSERT_GREATER_THAN_UINT32(0, lv_obj_get_child_count(dashboards));
  TEST_ASSERT_TRUE(ui_build_next());
  TEST_ASSERT_GREATER_THAN_UINT32(0, lv_obj_get_child_count(settings_screen));
  TEST_ASSERT_FALSE(ui_build_next());
  TEST_ASSERT_GREATER_THAN_UINT32(0, lv_obj_get_child_count(stats));
  TEST_ASSERT_FALSE(ui_build_next());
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

// Plays the boot screen to its end. boot_windows.h names the times at which it stands still: the logo and the bar
// may not change there, or work done in them would show as a hitch.
static void test_boot_screen_stands_still_in_the_work_windows()
{
  lv_obj_t* boot = lv_screen_active();
  lv_obj_t* bar = lv_obj_find_by_name(boot, "logo_bg");
  lv_obj_t* logo = lv_obj_find_by_name(boot, "logo");
  lv_obj_t* label = lv_obj_find_by_name(boot, "boot_label");
  const auto look = [&] {
    return lv_obj_get_style_bg_opa(bar, LV_PART_MAIN) + 1000 * lv_obj_get_style_image_opa(logo, LV_PART_MAIN)
        + 1000000 * lv_obj_get_style_translate_x(logo, LV_PART_MAIN) + 7 * lv_obj_get_style_opa(label, LV_PART_MAIN);
  };
  uint32_t moved_in_window = 0;
  uint32_t moved_outside = 0;
  int32_t before = look();
  // one frame of slack at each edge; from the fade-out on, the screens are long built
  for (uint32_t t = tick_ms - boot_loaded_ms; t < 6900; t += 10) {
    tick_ms += 10;
    lv_timer_handler();
    const int32_t now = look();
    if (now != before) {
      if (boot::mayWork(t) && boot::mayWork(t >= 60 ? t - 60 : 0))
        moved_in_window++;
      else
        moved_outside++;
    }
    before = now;
  }
  TEST_ASSERT_EQUAL_UINT32(0, moved_in_window);
  TEST_ASSERT_GREATER_THAN_UINT32(10, moved_outside);
}

static void test_boot_screen_ends_on_the_filled_dashboards()
{
  for (int i = 0; i < 12000 / 50; i++) {
    tick_ms += 50;
    lv_timer_handler();
  }
  TEST_ASSERT_EQUAL_PTR(dashboards, lv_screen_active());
}

int main()
{
  lv_init();
  lv_tick_set_cb([]() -> uint32_t { return tick_ms; });
  display = lv_display_create(480, 480);
  lv_display_set_flush_cb(display, [](lv_display_t* d, const lv_area_t*, uint8_t*) {
    flushed++;
    lv_display_flush_ready(d);
  });
  lv_display_set_buffers(display, draw_buf, nullptr, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

  UNITY_BEGIN();
  RUN_TEST(test_init_leaves_the_screens_for_later);
  RUN_TEST(test_boot_screen_draws_before_the_screens_are_built);
  RUN_TEST(test_building_the_screens_does_not_walk_the_display_events);
  RUN_TEST(test_labels_leave_the_display_events_after_init);
  RUN_TEST(test_display_events_work_again_after_init);
  RUN_TEST(test_boot_screen_stands_still_in_the_work_windows);
  RUN_TEST(test_boot_screen_ends_on_the_filled_dashboards);
  return UNITY_END();
}
