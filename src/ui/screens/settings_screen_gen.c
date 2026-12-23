/**
 * @file settings_screen_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_screen_gen.h"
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

lv_obj_t * settings_screen_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`settings_screen` is already initialized as a permanent screen. Returning with no change.");
        return settings_screen;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = settings_screen;
        lv_obj_set_name_static(lv_obj_0, "settings_screen_#");
        lv_obj_set_style_bg_color(lv_obj_0, BG_MAIN, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 255, 0);
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_t * set_menu = lv_obj_create(lv_obj_0);
        lv_obj_set_name(set_menu, "set_menu");
        lv_obj_set_width(set_menu, 480);
        lv_obj_set_height(set_menu, 480);
        lv_obj_set_flag(set_menu, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(set_menu, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(set_menu, &ui_set_page, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(set_menu);
        lv_obj_set_width(lv_obj_1, 480);
        lv_obj_set_height(lv_obj_1, 384);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, 0, 0);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 480);
        lv_obj_set_height(lv_obj_2, 64);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_2, &set_bare, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 270);
        lv_obj_set_height(lv_obj_3, 64);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &set_bare, 0);
        set_menu_row_create(lv_obj_3, "VESC", 5, 270);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_0, "Custom");
        lv_obj_set_align(lv_label_0, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_0, -22);
        lv_obj_set_flag(lv_label_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_0, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_0, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_1, "Eco");
        lv_obj_set_align(lv_label_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_1, -22);
        lv_obj_set_flag(lv_label_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_1, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_2, "City");
        lv_obj_set_align(lv_label_2, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_2, -22);
        lv_obj_set_flag(lv_label_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_2, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_3, "Sport");
        lv_obj_set_align(lv_label_3, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_3, -22);
        lv_obj_set_flag(lv_label_3, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_3, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_4, "Max");
        lv_obj_set_align(lv_label_4, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_4, -22);
        lv_obj_set_flag(lv_label_4, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_4, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_4, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_4, 480);
        lv_obj_set_height(lv_obj_4, 64);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_4, &set_bare, 0);
        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_5, 390);
        lv_obj_set_height(lv_obj_5, 64);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_CENTER);
        lv_obj_set_flag(lv_obj_5, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_5, &set_bare, 0);
        set_menu_row_create(lv_obj_5, "Gauge", 4, 390);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_5, "m/s");
        lv_obj_set_align(lv_label_5, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_5, -22);
        lv_obj_set_flag(lv_label_5, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_5, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_5, &ui_speed_unit, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_6, "km/h");
        lv_obj_set_align(lv_label_6, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_6, -22);
        lv_obj_set_flag(lv_label_6, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_6, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &ui_speed_unit, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_7, "mph");
        lv_obj_set_align(lv_label_7, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_7, -22);
        lv_obj_set_flag(lv_label_7, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_7, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_7, &ui_speed_unit, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_6, 480);
        lv_obj_set_height(lv_obj_6, 64);
        lv_obj_set_flag(lv_obj_6, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_6, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_6, &set_bare, 0);
        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_6);
        lv_obj_set_width(lv_obj_7, 440);
        lv_obj_set_height(lv_obj_7, 64);
        lv_obj_set_align(lv_obj_7, LV_ALIGN_CENTER);
        lv_obj_set_flag(lv_obj_7, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_7, &set_bare, 0);
        set_menu_row_create(lv_obj_7, "WLED", 1, 440);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_8, "Off");
        lv_obj_set_align(lv_label_8, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_8, -22);
        lv_obj_set_flag(lv_label_8, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_8, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_8, &set_wled_enabled, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_9, "On");
        lv_obj_set_align(lv_label_9, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_9, -22);
        lv_obj_set_flag(lv_label_9, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_9, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_9, &set_wled_enabled, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_8, 480);
        lv_obj_set_height(lv_obj_8, 64);
        lv_obj_set_flag(lv_obj_8, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_8, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_8, &set_bare, 0);
        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_8);
        lv_obj_set_width(lv_obj_9, 440);
        lv_obj_set_height(lv_obj_9, 64);
        lv_obj_set_align(lv_obj_9, LV_ALIGN_CENTER);
        lv_obj_set_flag(lv_obj_9, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_9, &set_bare, 0);
        set_menu_row_create(lv_obj_9, "Automation", 2, 440);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_10, "Off");
        lv_obj_set_align(lv_label_10, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_10, -22);
        lv_obj_set_flag(lv_label_10, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_10, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_10, &set_auto_enabled, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_11, "On");
        lv_obj_set_align(lv_label_11, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_11, -22);
        lv_obj_set_flag(lv_label_11, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_label_11, &set_status, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_11, &set_auto_enabled, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_10, 480);
        lv_obj_set_height(lv_obj_10, 64);
        lv_obj_set_flag(lv_obj_10, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_10, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_10, &set_bare, 0);
        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_10);
        lv_obj_set_width(lv_obj_11, 390);
        lv_obj_set_height(lv_obj_11, 64);
        lv_obj_set_align(lv_obj_11, LV_ALIGN_CENTER);
        lv_obj_set_flag(lv_obj_11, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_11, &set_bare, 0);
        set_menu_row_create(lv_obj_11, "Looks", 3, 390);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_12, 480);
        lv_obj_set_height(lv_obj_12, 64);
        lv_obj_set_flag(lv_obj_12, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_12, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_12, &set_bare, 0);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_12);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 270);
        lv_obj_set_height(lv_button_0, 64);
        lv_obj_set_align(lv_button_0, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_button_0, &set_bare, 0);
        lv_obj_add_style(lv_button_0, &set_row_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_12 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_12, "Done");
        lv_obj_set_align(lv_label_12, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_12, &set_status, 0);

        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, dashboards, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 250, 0);

        set_page_wled_create(lv_obj_0);

        set_page_auto_create(lv_obj_0);

        set_page_looks_create(lv_obj_0);

        set_page_scales_create(lv_obj_0);

        set_page_vesc_create(lv_obj_0);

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

