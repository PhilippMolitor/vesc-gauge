/**
 * @file set_look_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_look_gen.h"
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

lv_obj_t * set_look_create(lv_obj_t * parent, int32_t index, lv_subject_t * enabled, lv_subject_t * preset, lv_subject_t * brightness, int32_t test_value)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_look_#");
        lv_obj_set_width(lv_obj_0, 320);
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 0, 0);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_0, &ui_set_look, LV_OBJ_FLAG_HIDDEN, index);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 64);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_add_style(lv_obj_1, &set_row_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_1);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 104);
        lv_obj_set_height(lv_button_0, 48);
        lv_obj_set_align(lv_button_0, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, "TEST");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_0, crixus_italic_md, 0);

        lv_obj_add_subject_set_int_event(lv_button_0, &wled_test, LV_EVENT_CLICKED, test_value);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "ON");
        lv_obj_set_align(lv_label_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_1, -96);
        lv_obj_add_style(lv_label_1, &set_caption, 0);

        lv_obj_t * lv_switch_0 = lv_switch_create(lv_obj_1);
        lv_obj_set_flag(lv_switch_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_width(lv_switch_0, 76);
        lv_obj_set_height(lv_switch_0, 40);
        lv_obj_set_align(lv_switch_0, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_switch_0, -8);
        lv_obj_bind_checked(lv_switch_0, enabled);
        lv_obj_add_style(lv_switch_0, &set_switch, LV_PART_MAIN);
        lv_obj_add_style(lv_switch_0, &set_switch, LV_PART_INDICATOR);
        lv_obj_add_style(lv_switch_0, &set_switch_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &set_knob, LV_PART_KNOB);

        lv_obj_add_subject_toggle_event(lv_obj_1, enabled, LV_EVENT_CLICKED);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 2);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_2, &set_rule, 0);

        set_pick_create(lv_obj_0, "WLED PRESET", preset, 0, 16, "KEEP", "16");

        set_pick_create(lv_obj_0, "BRIGHTNESS", brightness, 0, 11, "OFF", "KEEP");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

