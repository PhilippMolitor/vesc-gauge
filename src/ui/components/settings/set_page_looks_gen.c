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
        lv_obj_set_height(lv_obj_1, 76);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_1);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 64);
        lv_obj_set_height(lv_button_0, 60);
        lv_obj_set_align(lv_button_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_button_0, 4);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, "‹");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_0, manrope_r28, 0);

        lv_subject_increment_dsc_t * subject_increment_event_0 = lv_obj_add_subject_increment_event(lv_button_0, &ui_set_look, LV_EVENT_CLICKED, -1);
        lv_obj_set_subject_increment_event_min_value(lv_button_0, subject_increment_event_0, 0);
        lv_obj_set_subject_increment_event_max_value(lv_button_0, subject_increment_event_0, 6);
        lv_obj_set_subject_increment_event_rollover(lv_button_0, subject_increment_event_0, true);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "Idle");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_1, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "Riding");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_2, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "Fast");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_3, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_4, "Regen");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_4, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_4, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_5, "Hot");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_5, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_5, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 4);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_6, "No link");
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_6, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_7, "Fault");
        lv_obj_set_align(lv_label_7, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_7, &set_title, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_7, &ui_set_look, LV_OBJ_FLAG_HIDDEN, 6);

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_1);
        lv_obj_set_flag(lv_button_1, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_1, 64);
        lv_obj_set_height(lv_button_1, 60);
        lv_obj_set_align(lv_button_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_button_1, -4);
        lv_obj_add_style(lv_button_1, &set_btn, 0);
        lv_obj_add_style(lv_button_1, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_8 = lv_label_create(lv_button_1);
        lv_label_set_text(lv_label_8, "›");
        lv_obj_set_align(lv_label_8, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(lv_label_8, manrope_r28, 0);

        lv_subject_increment_dsc_t * subject_increment_event_1 = lv_obj_add_subject_increment_event(lv_button_1, &ui_set_look, LV_EVENT_CLICKED, 1);
        lv_obj_set_subject_increment_event_min_value(lv_button_1, subject_increment_event_1, 0);
        lv_obj_set_subject_increment_event_max_value(lv_button_1, subject_increment_event_1, 6);
        lv_obj_set_subject_increment_event_rollover(lv_button_1, subject_increment_event_1, true);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 1);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_2, &set_rule, 0);

        set_look_create(list, 0, &set_auto_idle_en, &set_auto_idle_preset, &set_auto_idle_bri, 1);

        set_look_create(list, 1, &set_auto_riding_en, &set_auto_riding_preset, &set_auto_riding_bri, 2);

        set_look_create(list, 2, &set_auto_fast_en, &set_auto_fast_preset, &set_auto_fast_bri, 3);

        set_look_create(list, 3, &set_auto_regen_en, &set_auto_regen_preset, &set_auto_regen_bri, 4);

        set_look_create(list, 4, &set_auto_hot_en, &set_auto_hot_preset, &set_auto_hot_bri, 5);

        set_look_create(list, 5, &set_auto_lost_en, &set_auto_lost_preset, &set_auto_lost_bri, 6);

        set_look_create(list, 6, &set_auto_fault_en, &set_auto_fault_preset, &set_auto_fault_bri, 7);

        set_page_head_create(lv_obj_0, "Looks");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

