/**
 * @file stats_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "stats_gen.h"
#include "../ui.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * stats_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`stats` is already initialized as a permanent screen. Returning with no change.");
        return stats;
    }

    static lv_style_t sdot;
    static lv_style_t sdot_active;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&sdot);
        lv_style_init(&sdot_active);

        lv_style_set_width(&sdot, 10);
        lv_style_set_height(&sdot, 10);
        lv_style_set_bg_color(&sdot, BG_CONTENT);
        lv_style_set_bg_opa(&sdot, 255);
        lv_style_set_border_width(&sdot, 0);
        lv_style_set_radius(&sdot, 0);
        lv_style_set_bg_color(&sdot_active, BG_ACCENT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = stats;
        lv_obj_set_name_static(lv_obj_0, "stats_#");
        lv_obj_set_style_bg_color(lv_obj_0, BG_MAIN, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 255, 0);
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_t * stats_pager = lv_obj_create(lv_obj_0);
        lv_obj_set_name(stats_pager, "stats_pager");
        lv_obj_set_width(stats_pager, 480);
        lv_obj_set_height(stats_pager, 480);
        lv_obj_set_align(stats_pager, LV_ALIGN_CENTER);
        lv_obj_set_flex_flow(stats_pager, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(stats_pager, 0, 0);
        lv_obj_set_scroll_snap_x(stats_pager, LV_SCROLL_SNAP_CENTER);
        lv_obj_set_flag(stats_pager, LV_OBJ_FLAG_SCROLL_ONE, true);
        lv_obj_set_scrollbar_mode(stats_pager, LV_SCROLLBAR_MODE_OFF);
        lv_obj_add_style(stats_pager, &bare, 0);
        stats_live_create(stats_pager);

        stats_session_create(stats_pager);

        stats_bms_create(stats_pager);

        lv_obj_t * stats_dots = lv_obj_create(lv_obj_0);
        lv_obj_set_name(stats_dots, "stats_dots");
        lv_obj_set_width(stats_dots, LV_SIZE_CONTENT);
        lv_obj_set_height(stats_dots, LV_SIZE_CONTENT);
        lv_obj_set_align(stats_dots, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(stats_dots, -22);
        lv_obj_set_flex_flow(stats_dots, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(stats_dots, 8, 0);
        lv_obj_set_style_opa(stats_dots, 0, 0);
        lv_obj_set_flag(stats_dots, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flag(stats_dots, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(stats_dots, &bare, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(stats_dots);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_1, &sdot, 0);
        lv_obj_bind_style(lv_obj_1, &sdot_active, 0, &ui_stats_page, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(stats_dots);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_2, &sdot, 0);
        lv_obj_bind_style(lv_obj_2, &sdot_active, 0, &ui_stats_page, 1);

        lv_obj_t * lv_obj_3 = lv_obj_create(stats_dots);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_3, &sdot, 0);
        lv_obj_bind_style(lv_obj_3, &sdot_active, 0, &ui_stats_page, 2);
        lv_obj_bind_flag_if_eq(lv_obj_3, &bms_present, LV_OBJ_FLAG_HIDDEN, 0);

        the_root = lv_obj_0;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

