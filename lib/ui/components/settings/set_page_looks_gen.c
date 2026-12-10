/**
 * @file set_page_looks_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_page_looks_gen.h"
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

lv_obj_t * set_page_looks_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_page_looks_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_0, &ui_set_page, LV_OBJ_FLAG_HIDDEN, 3);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 320);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 96);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, 4, 0);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 64);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_2, &set_bare, 0);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_2);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 72);
        lv_obj_set_height(lv_button_0, 60);
        lv_obj_set_align(lv_button_0, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, "<");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);

        lv_subject_increment_dsc_t * subject_increment_event_0 = lv_obj_add_subject_increment_event(lv_button_0, &ui_set_look, LV_EVENT_CLICKED, -1);
        lv_obj_set_subject_increment_event_min_value(lv_button_0, subject_increment_event_0, 0);
        lv_obj_set_subject_increment_event_max_value(lv_button_0, subject_increment_event_0, 6);
        lv_obj_set_subject_increment_event_rollover(lv_button_0, subject_increment_event_0, true);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_1, "IDLE");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_1, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_2, "RIDING");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_2, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_3, "FAST");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_3, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_4, "REGEN");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_4, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_4, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_5, "HOT");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_5, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_5, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 4);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_6, "NO LINK");
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_6, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_7, "FAULT");
        lv_obj_set_align(lv_label_7, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_7, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_7, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 6);

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_2);
        lv_obj_set_flag(lv_button_1, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_1, 72);
        lv_obj_set_height(lv_button_1, 60);
        lv_obj_set_align(lv_button_1, LV_ALIGN_RIGHT_MID);
        lv_obj_add_style(lv_button_1, &set_btn, 0);
        lv_obj_add_style(lv_button_1, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_8 = lv_label_create(lv_button_1);
        lv_label_set_text(lv_label_8, ">");
        lv_obj_set_align(lv_label_8, LV_ALIGN_CENTER);

        lv_subject_increment_dsc_t * subject_increment_event_1 = lv_obj_add_subject_increment_event(lv_button_1, &ui_set_look, LV_EVENT_CLICKED, 1);
        lv_obj_set_subject_increment_event_min_value(lv_button_1, subject_increment_event_1, 0);
        lv_obj_set_subject_increment_event_max_value(lv_button_1, subject_increment_event_1, 6);
        lv_obj_set_subject_increment_event_rollover(lv_button_1, subject_increment_event_1, true);

        set_look_create(lv_obj_1, 0, &set_auto_idle_en, &set_auto_idle_preset, &set_auto_idle_bri, 1);

        set_look_create(lv_obj_1, 1, &set_auto_riding_en, &set_auto_riding_preset, &set_auto_riding_bri, 2);

        set_look_create(lv_obj_1, 2, &set_auto_fast_en, &set_auto_fast_preset, &set_auto_fast_bri, 3);

        set_look_create(lv_obj_1, 3, &set_auto_regen_en, &set_auto_regen_preset, &set_auto_regen_bri, 4);

        set_look_create(lv_obj_1, 4, &set_auto_hot_en, &set_auto_hot_preset, &set_auto_hot_bri, 5);

        set_look_create(lv_obj_1, 5, &set_auto_lost_en, &set_auto_lost_preset, &set_auto_lost_bri, 6);

        set_look_create(lv_obj_1, 6, &set_auto_fault_en, &set_auto_fault_preset, &set_auto_fault_bri, 7);

        set_page_head_create(lv_obj_0, "LOOKS");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

