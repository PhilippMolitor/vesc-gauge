/**
 * @file set_page_vesc_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_page_vesc_gen.h"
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

lv_obj_t * set_page_vesc_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_page_vesc_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_0, &ui_set_page, LV_OBJ_FLAG_HIDDEN, 5);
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
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_bind_flag_if_eq(lv_obj_1, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, -2);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 340);
        lv_obj_set_height(lv_obj_2, 92);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_2, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_0, "Profile");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 8);
        lv_obj_set_y(lv_label_0, 8);
        lv_obj_add_style(lv_label_0, &set_caption, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 328);
        lv_obj_set_height(lv_obj_3, 52);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_obj_3, -8);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_3, 4, 0);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &set_bare, 0);
        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_3);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 79);
        lv_obj_set_height(lv_button_0, 52);
        lv_obj_add_style(lv_button_0, &set_seg, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_0, &set_seg_on, 0, &ui_prof_sel, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_1, "Eco");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_button_0);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, 4);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_4, &set_marker, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_4, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_add_subject_set_int_event(lv_button_0, &ui_prof_sel, LV_EVENT_CLICKED, 0);

        lv_obj_t * lv_button_1 = lv_button_create(lv_obj_3);
        lv_obj_set_flag(lv_button_1, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_1, 79);
        lv_obj_set_height(lv_button_1, 52);
        lv_obj_add_style(lv_button_1, &set_seg, 0);
        lv_obj_add_style(lv_button_1, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_1, &set_seg_on, 0, &ui_prof_sel, 1);
        lv_obj_t * lv_label_2 = lv_label_create(lv_button_1);
        lv_label_set_text(lv_label_2, "City");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_button_1);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, 4);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_flag(lv_obj_5, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_5, &set_marker, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_5, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_add_subject_set_int_event(lv_button_1, &ui_prof_sel, LV_EVENT_CLICKED, 1);

        lv_obj_t * lv_button_2 = lv_button_create(lv_obj_3);
        lv_obj_set_flag(lv_button_2, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_2, 79);
        lv_obj_set_height(lv_button_2, 52);
        lv_obj_add_style(lv_button_2, &set_seg, 0);
        lv_obj_add_style(lv_button_2, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_2, &set_seg_on, 0, &ui_prof_sel, 2);
        lv_obj_t * lv_label_3 = lv_label_create(lv_button_2);
        lv_label_set_text(lv_label_3, "Sport");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_button_2);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, 4);
        lv_obj_set_align(lv_obj_6, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_flag(lv_obj_6, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_6, &set_marker, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_6, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_add_subject_set_int_event(lv_button_2, &ui_prof_sel, LV_EVENT_CLICKED, 2);

        lv_obj_t * lv_button_3 = lv_button_create(lv_obj_3);
        lv_obj_set_flag(lv_button_3, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_3, 79);
        lv_obj_set_height(lv_button_3, 52);
        lv_obj_add_style(lv_button_3, &set_seg, 0);
        lv_obj_add_style(lv_button_3, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_3, &set_seg_on, 0, &ui_prof_sel, 3);
        lv_obj_t * lv_label_4 = lv_label_create(lv_button_3);
        lv_label_set_text(lv_label_4, "Max");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_button_3);
        lv_obj_set_width(lv_obj_7, lv_pct(100));
        lv_obj_set_height(lv_obj_7, 4);
        lv_obj_set_align(lv_obj_7, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_flag(lv_obj_7, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_7, &set_marker, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_7, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_add_subject_set_int_event(lv_button_3, &ui_prof_sel, LV_EVENT_CLICKED, 3);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_8, lv_pct(100));
        lv_obj_set_height(lv_obj_8, 1);
        lv_obj_set_align(lv_obj_8, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_8, &set_rule, 0);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_9, 340);
        lv_obj_set_height(lv_obj_9, 44);
        lv_obj_set_flag(lv_obj_9, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_9, &set_bare, 0);
        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_5, "Running on the VESC");
        lv_obj_set_align(lv_label_5, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_5, 8);
        lv_obj_add_style(lv_label_5, &set_caption, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_6, "Custom");
        lv_obj_set_align(lv_label_6, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_6, -8);
        lv_obj_add_style(lv_label_6, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_7, "Eco");
        lv_obj_set_align(lv_label_7, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_7, -8);
        lv_obj_add_style(lv_label_7, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_7, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_8, "City");
        lv_obj_set_align(lv_label_8, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_8, -8);
        lv_obj_add_style(lv_label_8, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_8, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_9, "Sport");
        lv_obj_set_align(lv_label_9, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_9, -8);
        lv_obj_add_style(lv_label_9, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_9, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_10, "Max");
        lv_obj_set_align(lv_label_10, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_10, -8);
        lv_obj_add_style(lv_label_10, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_10, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_10, 340);
        lv_obj_set_height(lv_obj_10, 44);
        lv_obj_set_flag(lv_obj_10, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_10, &set_bare, 0);
        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_11, "Stored default");
        lv_obj_set_align(lv_label_11, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_11, 8);
        lv_obj_add_style(lv_label_11, &set_caption, 0);

        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_12, "Eco");
        lv_obj_set_align(lv_label_12, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_12, -8);
        lv_obj_add_style(lv_label_12, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_12, &set_prof_default, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_13, "City");
        lv_obj_set_align(lv_label_13, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_13, -8);
        lv_obj_add_style(lv_label_13, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_13, &set_prof_default, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_14 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_14, "Sport");
        lv_obj_set_align(lv_label_14, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_14, -8);
        lv_obj_add_style(lv_label_14, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_14, &set_prof_default, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_15 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_15, "Max");
        lv_obj_set_align(lv_label_15, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_15, -8);
        lv_obj_add_style(lv_label_15, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_15, &set_prof_default, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_label_16 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_16, "None");
        lv_obj_set_align(lv_label_16, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_16, -8);
        lv_obj_add_style(lv_label_16, &set_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_16, &set_prof_default, LV_OBJ_FLAG_HIDDEN, 4);

        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_11, 340);
        lv_obj_set_height(lv_obj_11, 8);
        lv_obj_set_flag(lv_obj_11, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_11, &set_bare, 0);

        set_action_create(lv_obj_1, "Set until reboot", "Sending…", "Applied", "Tap again", &vesc_prof_set_state, &vesc_prof_cmd, 1);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_12, 340);
        lv_obj_set_height(lv_obj_12, 8);
        lv_obj_set_flag(lv_obj_12, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_12, &set_bare, 0);

        set_action_create(lv_obj_1, "Set as default", "Storing…", "Stored", "Tap again to store", &vesc_prof_def_state, &vesc_prof_cmd, 2);

        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_13, 340);
        lv_obj_set_height(lv_obj_13, 12);
        lv_obj_set_flag(lv_obj_13, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_13, &set_bare, 0);

        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_14, 340);
        lv_obj_set_height(lv_obj_14, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_14, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flag(lv_obj_14, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_14, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_14, &ui_prof_sel, LV_OBJ_FLAG_HIDDEN, 0);
        set_stepper_create(lv_obj_14, "Eco: motor current (%)", &set_prof0_motor, "%d", 5, -5, 10, 100);

        set_stepper_create(lv_obj_14, "Eco: braking current (%)", &set_prof0_brake, "%d", 5, -5, 0, 100);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_15, 340);
        lv_obj_set_height(lv_obj_15, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_15, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flag(lv_obj_15, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_15, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_15, &ui_prof_sel, LV_OBJ_FLAG_HIDDEN, 1);
        set_stepper_create(lv_obj_15, "City: motor current (%)", &set_prof1_motor, "%d", 5, -5, 10, 100);

        set_stepper_create(lv_obj_15, "City: braking current (%)", &set_prof1_brake, "%d", 5, -5, 0, 100);

        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_16, 340);
        lv_obj_set_height(lv_obj_16, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_16, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flag(lv_obj_16, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_16, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_16, &ui_prof_sel, LV_OBJ_FLAG_HIDDEN, 2);
        set_stepper_create(lv_obj_16, "Sport: motor current (%)", &set_prof2_motor, "%d", 5, -5, 10, 100);

        set_stepper_create(lv_obj_16, "Sport: braking current (%)", &set_prof2_brake, "%d", 5, -5, 0, 100);

        lv_obj_t * lv_obj_17 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_17, 340);
        lv_obj_set_height(lv_obj_17, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_17, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flag(lv_obj_17, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_17, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_17, &ui_prof_sel, LV_OBJ_FLAG_HIDDEN, 3);
        set_stepper_create(lv_obj_17, "Max: motor current (%)", &set_prof3_motor, "%d", 5, -5, 10, 100);

        set_stepper_create(lv_obj_17, "Max: braking current (%)", &set_prof3_brake, "%d", 5, -5, 0, 100);

        lv_obj_t * lv_obj_18 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_18, 340);
        lv_obj_set_height(lv_obj_18, 44);
        lv_obj_set_flag(lv_obj_18, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_18, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_18, &vesc_prof_active, LV_OBJ_FLAG_HIDDEN, -2);
        lv_obj_t * lv_label_17 = lv_label_create(lv_obj_18);
        lv_label_set_text(lv_label_17, "No profiles read from the VESC");
        lv_obj_set_align(lv_label_17, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_17, 8);
        lv_obj_add_style(lv_label_17, &set_caption, 0);

        set_stepper_create(list, "CAN id to read (0 = UART)", &set_vesc_can_id, "%d", 1, -1, 0, 253);

        set_page_head_create(lv_obj_0, "VESC");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

