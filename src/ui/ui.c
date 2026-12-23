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
    /* Every label without a layout keeps one callback in the display's event list, and every change to any
     * object sends LV_EVENT_REFR_REQUEST through that whole list, twice. Building all screens in one go made
     * that 7 million steps through PSRAM while the screen is still blank (docs/pitfalls.md). Nothing needs the
     * event while the screens are built, so these two callbacks, first in the list, end each walk at once.
     * One callback ends the walk for preprocess callbacks, the other the walk for the normal ones. */
    lv_display_t * disp = lv_display_get_default();
    if(disp) {
        lv_display_add_event_cb(disp, stop_event_cb,
                                (lv_event_code_t)(LV_EVENT_REFR_REQUEST | LV_EVENT_PREPROCESS), NULL);
        lv_display_add_event_cb(disp, stop_event_cb, LV_EVENT_REFR_REQUEST, NULL);
    }

    ui_init_gen(asset_path);

    if(disp) {
        /* The first layout empties the list again: it takes the callbacks of all screens' labels out.
         * The LVGL Pro preview runtime calls this without creating the permanent screens. */
        if(dashboards) lv_obj_update_layout(dashboards);
        lv_display_remove_event_cb_with_user_data(disp, stop_event_cb, NULL);
    }
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void stop_event_cb(lv_event_t * e)
{
    lv_event_stop_processing(e);
}
