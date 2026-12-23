/**
 * @file dashboards_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dashboards_gen.h"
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

lv_obj_t * dashboards_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`dashboards` is already initialized as a permanent screen. Returning with no change.");
        return dashboards;
    }

    static lv_style_t dot;
    static lv_style_t dot_active;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&dot);
        lv_style_init(&dot_active);

        lv_style_set_width(&dot, 10);
        lv_style_set_height(&dot, 10);
        lv_style_set_bg_color(&dot, BG_CONTENT);
        lv_style_set_bg_opa(&dot, 255);
        lv_style_set_border_width(&dot, 0);
        lv_style_set_radius(&dot, 0);
        lv_style_set_bg_color(&dot_active, BG_ACCENT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = dashboards;
        lv_obj_set_name_static(lv_obj_0, "dashboards_#");
        lv_obj_set_style_bg_color(lv_obj_0, BG_MAIN, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 255, 0);
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_t * pager = lv_obj_create(lv_obj_0);
        lv_obj_set_name(pager, "pager");
        lv_obj_set_width(pager, 480);
        lv_obj_set_height(pager, 480);
        lv_obj_set_align(pager, LV_ALIGN_CENTER);
        lv_obj_set_flex_flow(pager, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(pager, 0, 0);
        lv_obj_set_scroll_snap_x(pager, LV_SCROLL_SNAP_CENTER);
        lv_obj_set_flag(pager, LV_OBJ_FLAG_SCROLL_ONE, true);
        lv_obj_set_scrollbar_mode(pager, LV_SCROLLBAR_MODE_OFF);
        lv_obj_add_style(pager, &bare, 0);
        dash_pocket_create(pager);

        dash_hud_create(pager);

        dash_ring_create(pager);

        dash_terminal_create(pager);

        dash_apex_create(pager);

        lv_obj_t * no_link = lv_obj_create(lv_obj_0);
        lv_obj_set_name(no_link, "no_link");
        lv_obj_set_width(no_link, 480);
        lv_obj_set_height(no_link, 52);
        lv_obj_set_align(no_link, LV_ALIGN_TOP_MID);
        lv_obj_set_flag(no_link, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flag(no_link, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(no_link, &bare, 0);
        lv_obj_bind_flag_if_eq(no_link, &link_state, LV_OBJ_FLAG_HIDDEN, 1);
        lv_obj_t * lv_obj_1 = lv_obj_create(no_link);
        lv_obj_set_width(lv_obj_1, 480);
        lv_obj_set_height(lv_obj_1, 480);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_style_radius(lv_obj_1, 240, 0);
        lv_obj_add_style(lv_obj_1, &accent_bar, 0);

        lv_obj_t * lv_label_0 = lv_label_create(no_link);
        lv_label_set_text(lv_label_0, "NO LINK");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_0, 2);
        lv_obj_add_style(lv_label_0, &txt_value, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 480);
        lv_obj_set_height(lv_obj_2, 480);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_CENTER);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_2, &alert_ring, 0);
        lv_obj_bind_style(lv_obj_2, &alert_ring_cut, 0, &thermal_state, 2);
        lv_obj_bind_flag_if_eq(lv_obj_2, &thermal_state, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * page_dots = lv_obj_create(lv_obj_0);
        lv_obj_set_name(page_dots, "page_dots");
        lv_obj_set_width(page_dots, LV_SIZE_CONTENT);
        lv_obj_set_height(page_dots, LV_SIZE_CONTENT);
        lv_obj_set_align(page_dots, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(page_dots, -22);
        lv_obj_set_flex_flow(page_dots, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(page_dots, 8, 0);
        lv_obj_set_style_opa(page_dots, 0, 0);
        lv_obj_set_flag(page_dots, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flag(page_dots, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(page_dots, &bare, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(page_dots);
        lv_obj_add_style(lv_obj_3, &dot, 0);
        lv_obj_bind_style(lv_obj_3, &dot_active, 0, &ui_page, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(page_dots);
        lv_obj_add_style(lv_obj_4, &dot, 0);
        lv_obj_bind_style(lv_obj_4, &dot_active, 0, &ui_page, 1);

        lv_obj_t * lv_obj_5 = lv_obj_create(page_dots);
        lv_obj_add_style(lv_obj_5, &dot, 0);
        lv_obj_bind_style(lv_obj_5, &dot_active, 0, &ui_page, 2);

        lv_obj_t * lv_obj_6 = lv_obj_create(page_dots);
        lv_obj_add_style(lv_obj_6, &dot, 0);
        lv_obj_bind_style(lv_obj_6, &dot_active, 0, &ui_page, 3);

        lv_obj_t * lv_obj_7 = lv_obj_create(page_dots);
        lv_obj_add_style(lv_obj_7, &dot, 0);
        lv_obj_bind_style(lv_obj_7, &dot_active, 0, &ui_page, 4);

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

