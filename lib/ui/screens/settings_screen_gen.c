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
        lv_obj_t * lv_label_0 = lv_label_create(set_menu);
        lv_label_set_text(lv_label_0, "SETTINGS");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_0, 40);
        lv_obj_add_style(lv_label_0, &set_title, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(set_menu);
        lv_obj_set_width(lv_obj_1, 330);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_1, 8);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_row(lv_obj_1, 10, 0);
        lv_obj_set_style_pad_column(lv_obj_1, 10, 0);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        set_tile_create(lv_obj_1, "WLED", 1);

        set_tile_create(lv_obj_1, "AUTO", 2);

        set_tile_create(lv_obj_1, "LOOKS", 3);

        set_tile_create(lv_obj_1, "SCALES", 4);

        set_tile_create(lv_obj_1, "VESC", 5);

        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_1);
        lv_obj_set_width(lv_button_0, 160);
        lv_obj_set_height(lv_button_0, 96);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_1 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_1, "EXIT");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(lv_label_1, FG_DIMMED, 0);

        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, dashboards, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 250, 0);

        lv_obj_t * lv_label_2 = lv_label_create(set_menu);
        lv_label_set_text(lv_label_2, "< SWIPE TO EXIT");
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_2, -40);
        lv_obj_add_style(lv_label_2, &set_hint, 0);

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

