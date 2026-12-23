/**
 * @file set_page_scales_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_page_scales_gen.h"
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

lv_obj_t * set_page_scales_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_page_scales_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_0, &ui_set_page, LV_OBJ_FLAG_HIDDEN, 4);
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
        lv_obj_t * lv_obj_1 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_1, 340);
        lv_obj_set_height(lv_obj_1, 96);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "Speed unit");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 8);
        lv_obj_set_y(lv_label_0, 8);
        lv_obj_add_style(lv_label_0, &set_caption, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 324);
        lv_obj_set_height(lv_obj_2, 52);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_obj_2, -8);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 6, 0);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_2, &set_bare, 0);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_2);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 104);
        lv_obj_set_height(lv_button_0, 52);
        lv_obj_add_style(lv_button_0, &set_seg, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_0, &set_seg_on, 0, &ui_speed_unit, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_1, "m/s");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);

        lv_obj_add_subject_set_int_event(lv_button_0, &ui_speed_unit, LV_EVENT_CLICKED, 0);

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_2);
        lv_obj_set_flag(lv_button_1, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_1, 104);
        lv_obj_set_height(lv_button_1, 52);
        lv_obj_add_style(lv_button_1, &set_seg, 0);
        lv_obj_add_style(lv_button_1, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_1, &set_seg_on, 0, &ui_speed_unit, 1);
        lv_obj_t * lv_label_2 = lv_label_create(lv_button_1);
        lv_label_set_text(lv_label_2, "km/h");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);

        lv_obj_add_subject_set_int_event(lv_button_1, &ui_speed_unit, LV_EVENT_CLICKED, 1);

        lv_obj_t * lv_button_2 = lv_button_create(lv_obj_2);
        lv_obj_set_flag(lv_button_2, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_2, 104);
        lv_obj_set_height(lv_button_2, 52);
        lv_obj_add_style(lv_button_2, &set_seg, 0);
        lv_obj_add_style(lv_button_2, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_2, &set_seg_on, 0, &ui_speed_unit, 2);
        lv_obj_t * lv_label_3 = lv_label_create(lv_button_2);
        lv_label_set_text(lv_label_3, "mph");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);

        lv_obj_add_subject_set_int_event(lv_button_2, &ui_speed_unit, LV_EVENT_CLICKED, 2);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, 1);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_3, &set_rule, 0);

        set_stepper_create(list, "Speed scale (km/h)", &set_speed_scale, "%d", 10, -10, 10, 200);

        set_stepper_create(list, "Power scale (W)", &set_power_scale, "%d", 500, -500, 500, 30000);

        set_stepper_create(list, "Regen scale (W)", &set_regen_scale, "%d", 100, -100, 100, 10000);

        lv_obj_t * lv_obj_4 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_4, 340);
        lv_obj_set_height(lv_obj_4, 76);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_4, &set_bare, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_4, "Temperature limits");
        lv_obj_set_align(lv_label_4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_4, 8);
        lv_obj_set_y(lv_label_4, 8);
        lv_obj_add_style(lv_label_4, &set_label, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_5, "From the VESC, these are not used");
        lv_obj_set_align(lv_label_5, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_5, 8);
        lv_obj_set_y(lv_label_5, -10);
        lv_obj_add_style(lv_label_5, &set_hint, 0);
        lv_obj_bind_flag_if_eq(lv_label_5, &temp_limits_vesc, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_6, "VESC limits unknown, these apply");
        lv_obj_set_align(lv_label_6, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_6, 8);
        lv_obj_set_y(lv_label_6, -10);
        lv_obj_set_style_text_color(lv_label_6, WARN, 0);
        lv_obj_add_style(lv_label_6, &set_hint, 0);
        lv_obj_bind_flag_if_eq(lv_label_6, &temp_limits_vesc, LV_OBJ_FLAG_HIDDEN, 1);

        set_stepper_create(list, "Motor warm (°C)", &set_motor_warn, "%d", 5, -5, 40, 150);

        set_stepper_create(list, "Motor hot (°C)", &set_motor_max, "%d", 5, -5, 40, 150);

        set_stepper_create(list, "Controller warm (°C)", &set_fet_warn, "%d", 5, -5, 40, 110);

        set_stepper_create(list, "Controller hot (°C)", &set_fet_max, "%d", 5, -5, 40, 110);

        set_page_head_create(lv_obj_0, "Gauge");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

