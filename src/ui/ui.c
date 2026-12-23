/**
 * @file ui.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "ui.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void defer_screens_cb(lv_event_t * e);
static void stop_event_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void ui_init(const char * asset_path)
{
    /* ui_init_gen makes the fonts, styles and subjects, then creates and fills the permanent screens. Filling
     * them is the slow part, so it waits for ui_build_next: the generated screens stay empty while the UI
     * target does not match. The target may only change after the fonts, which depend on it too. The first
     * object made is the first permanent screen, and its first event reaches defer_screens_cb. */
    const uint32_t target = ui_get_target();
    lv_display_t * disp = lv_display_get_default();
    if(disp) lv_display_add_event_cb(disp, defer_screens_cb, LV_EVENT_ALL, NULL);

    ui_init_gen(asset_path);

    if(disp) lv_display_remove_event_cb_with_user_data(disp, defer_screens_cb, NULL);
    ui_set_target(target);
}

bool ui_build_next(void)
{
    static uint32_t next = 0;
    static lv_obj_t * (* const create[])(void) = { dashboards_create, settings_screen_create, stats_create };
    const uint32_t count = sizeof(create) / sizeof(create[0]);

    /* The LVGL Pro preview runtime makes no permanent screens */
    if(next >= count || !dashboards) return false;

    /* Every label without a layout keeps one callback in the display's event list, and every change to any
     * object sends LV_EVENT_REFR_REQUEST through that whole list, twice. While a screen is built its labels
     * pile up there and make that millions of steps through PSRAM (docs/pitfalls.md). Nothing needs the event
     * meanwhile, so these two callbacks, ahead of the new labels in the list, end each walk at once.
     * One callback ends the walk for preprocess callbacks, the other the walk for the normal ones. */
    lv_display_t * disp = lv_obj_get_display(dashboards);
    lv_display_add_event_cb(disp, stop_event_cb,
                            (lv_event_code_t)(LV_EVENT_REFR_REQUEST | LV_EVENT_PREPROCESS), NULL);
    lv_display_add_event_cb(disp, stop_event_cb, LV_EVENT_REFR_REQUEST, NULL);

    lv_obj_t * screen = create[next]();
    next++;

    /* The first layout takes the labels' callbacks out of the list again */
    if(screen) lv_obj_update_layout(screen);
    lv_display_remove_event_cb_with_user_data(disp, stop_event_cb, NULL);
    return next < count;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void defer_screens_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_set_target(0);
}

static void stop_event_cb(lv_event_t * e)
{
    lv_event_stop_processing(e);
}
