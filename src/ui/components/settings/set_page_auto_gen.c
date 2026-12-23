/**
 * @file set_page_auto_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_page_auto_gen.h"
#include "../../ui.h"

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

lv_obj_t * set_page_auto_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_page_auto_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_0, &ui_set_page, LV_OBJ_FLAG_HIDDEN, 2);
        lv_obj_t * list = lv_obj_create(lv_obj_0);
        lv_obj_set_name(list, "list");
        lv_obj_set_width(list, 480);
        lv_obj_set_height(list, 328);
        lv_obj_set_align(list, LV_ALIGN_TOP_MID);
        lv_obj_set_y(list, 76);
        lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(list, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(list, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(list, 0, 0);
        lv_obj_set_style_pad_top(list, 2, 0);
        lv_obj_set_style_pad_bottom(list, 28, 0);
        lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
        lv_obj_add_style(list, &set_bare, 0);
        set_toggle_create(list, "Automations", &set_auto_enabled);

        lv_obj_t * lv_obj_1 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_1, 340);
        lv_obj_set_height(lv_obj_1, 76);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "Showing now");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 8);
        lv_obj_set_y(lv_label_0, 8);
        lv_obj_add_style(lv_label_0, &set_caption, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "Idle");
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_1, 8);
        lv_obj_set_y(lv_label_1, -10);
        lv_obj_add_style(lv_label_1, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &wled_state, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "Riding");
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_2, 8);
        lv_obj_set_y(lv_label_2, -10);
        lv_obj_add_style(lv_label_2, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, &wled_state, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "Fast");
        lv_obj_set_align(lv_label_3, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_3, 8);
        lv_obj_set_y(lv_label_3, -10);
        lv_obj_add_style(lv_label_3, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &wled_state, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_4, "Regen");
        lv_obj_set_align(lv_label_4, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_4, 8);
        lv_obj_set_y(lv_label_4, -10);
        lv_obj_add_style(lv_label_4, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_4, &wled_state, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_5, "Hot");
        lv_obj_set_align(lv_label_5, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_5, 8);
        lv_obj_set_y(lv_label_5, -10);
        lv_obj_set_style_text_color(lv_label_5, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_5, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_5, &wled_state, LV_OBJ_FLAG_HIDDEN, 4);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_6, "No link");
        lv_obj_set_align(lv_label_6, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_6, 8);
        lv_obj_set_y(lv_label_6, -10);
        lv_obj_set_style_text_color(lv_label_6, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_6, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &wled_state, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_7, "Fault");
        lv_obj_set_align(lv_label_7, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_7, 8);
        lv_obj_set_y(lv_label_7, -10);
        lv_obj_set_style_text_color(lv_label_7, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_7, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_7, &wled_state, LV_OBJ_FLAG_HIDDEN, 6);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_8, "None");
        lv_obj_set_align(lv_label_8, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_8, 8);
        lv_obj_set_y(lv_label_8, -10);
        lv_obj_add_style(lv_label_8, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_8, &wled_state, LV_OBJ_FLAG_HIDDEN, 7);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 1);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_2, &set_rule, 0);

        set_stepper_create(list, "Fast from (km/h)", &set_auto_fast_kmh, "%d", 5, -5, 10, 150);

        set_stepper_create(list, "Regen from (W)", &set_auto_regen_w, "%d", 50, -50, 50, 5000);

        set_stepper_create(list, "Idle after (s)", &set_auto_idle_s, "%d", 1, -1, 1, 120);

        set_toggle_create(list, "Brightness follows speed", &set_auto_speed_bri);

        set_page_head_create(lv_obj_0, "Automation");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

