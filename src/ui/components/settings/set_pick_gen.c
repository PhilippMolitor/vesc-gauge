/**
 * @file set_pick_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_pick_gen.h"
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

lv_obj_t * set_pick_create(lv_obj_t * parent, const char * caption, lv_subject_t * subject, int32_t min_value, int32_t max_value, const char * min_text, const char * max_text)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_pick_#");
        lv_obj_set_width(lv_obj_0, 340);
        lv_obj_set_height(lv_obj_0, 92);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, caption);
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 8);
        lv_obj_set_y(lv_label_0, 8);
        lv_obj_add_style(lv_label_0, &set_caption, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 190);
        lv_obj_set_height(lv_obj_1, 56);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_y(lv_obj_1, -6);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_bind_flag_if_eq(lv_obj_1, subject, LV_OBJ_FLAG_HIDDEN, max_value);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_1, subject, "%d");
        lv_obj_set_width(lv_label_1, 190);
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_1, 8);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_add_style(lv_label_1, &set_value, 0);
        lv_obj_bind_flag_if_eq(lv_label_1, subject, LV_OBJ_FLAG_HIDDEN, min_value);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, min_text);
        lv_obj_set_width(lv_label_2, 190);
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_2, 8);
        lv_obj_set_y(lv_label_2, -6);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_add_style(lv_label_2, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, subject, LV_OBJ_FLAG_HIDDEN, min_value);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_3, max_text);
        lv_obj_set_width(lv_label_3, 190);
        lv_obj_set_align(lv_label_3, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_3, 8);
        lv_obj_set_y(lv_label_3, -6);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_add_style(lv_label_3, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, subject, LV_OBJ_FLAG_HIDDEN, max_value);

        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 64);
        lv_obj_set_height(lv_button_0, 60);
        lv_obj_set_align(lv_button_0, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_button_0, -72);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_4 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_4, "−");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_4, manrope_r28, 0);

        lv_subject_increment_dsc_t * subject_increment_event_0 = lv_obj_add_subject_increment_event(lv_button_0, subject, LV_EVENT_CLICKED, -1);
        lv_obj_set_subject_increment_event_min_value(lv_button_0, subject_increment_event_0, min_value);
        lv_obj_set_subject_increment_event_max_value(lv_button_0, subject_increment_event_0, max_value);
        lv_subject_increment_dsc_t * subject_increment_event_1 = lv_obj_add_subject_increment_event(lv_button_0, subject, LV_EVENT_LONG_PRESSED_REPEAT, -1);
        lv_obj_set_subject_increment_event_min_value(lv_button_0, subject_increment_event_1, min_value);
        lv_obj_set_subject_increment_event_max_value(lv_button_0, subject_increment_event_1, max_value);

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_0);
        lv_obj_set_flag(lv_button_1, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_1, 64);
        lv_obj_set_height(lv_button_1, 60);
        lv_obj_set_align(lv_button_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_button_1, -4);
        lv_obj_add_style(lv_button_1, &set_btn, 0);
        lv_obj_add_style(lv_button_1, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_5 = lv_label_create(lv_button_1);
        lv_label_set_text(lv_label_5, "+");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_5, manrope_r28, 0);

        lv_subject_increment_dsc_t * subject_increment_event_2 = lv_obj_add_subject_increment_event(lv_button_1, subject, LV_EVENT_CLICKED, 1);
        lv_obj_set_subject_increment_event_min_value(lv_button_1, subject_increment_event_2, min_value);
        lv_obj_set_subject_increment_event_max_value(lv_button_1, subject_increment_event_2, max_value);
        lv_subject_increment_dsc_t * subject_increment_event_3 = lv_obj_add_subject_increment_event(lv_button_1, subject, LV_EVENT_LONG_PRESSED_REPEAT, 1);
        lv_obj_set_subject_increment_event_min_value(lv_button_1, subject_increment_event_3, min_value);
        lv_obj_set_subject_increment_event_max_value(lv_button_1, subject_increment_event_3, max_value);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 1);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_2, &set_rule, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

