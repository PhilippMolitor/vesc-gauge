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

        lv_obj_t * list = lv_obj_create(lv_obj_0);
        lv_obj_set_name(list, "list");
        lv_obj_set_width(list, 480);
        lv_obj_set_height(list, 480);
        lv_obj_set_align(list, LV_ALIGN_CENTER);
        lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(list, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(list, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(list, 4, 0);
        lv_obj_set_style_pad_top(list, 96, 0);
        lv_obj_set_style_pad_bottom(list, 140, 0);
        lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
        lv_obj_add_style(list, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(list);
        lv_label_set_text(lv_label_0, "SETTINGS");
        lv_obj_add_style(lv_label_0, &set_title, 0);

        set_header_create(list, "WLED");

        set_toggle_create(list, "ENABLED", &set_wled_enabled);

        set_choice_create(list, "CHANNEL", "AUTO\n1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n13\n14", &set_wled_channel, 130);

        lv_obj_t * lv_obj_1 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_1, 340);
        lv_obj_set_height(lv_obj_1, 56);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &set_bare, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "GAUGE MAC");
        lv_obj_set_align(lv_label_1, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_1, &set_caption, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_2, &wled_mac, NULL);
        lv_obj_set_align(lv_label_2, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_text_color(lv_label_2, FG_MAIN, 0);
        lv_obj_set_style_text_font(lv_label_2, crixus_italic_md, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 2);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_2, &set_rule, 0);

        set_toggle_create(list, "POWER", &wled_power);

        lv_obj_t * lv_obj_3 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_3, 340);
        lv_obj_set_height(lv_obj_3, 64);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &set_bare, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_3, "BRIGHTNESS");
        lv_obj_set_align(lv_label_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_label_3, 4);
        lv_obj_add_style(lv_label_3, &set_caption, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_3);
        lv_label_bind_text(lv_label_4, &wled_bri, NULL);
        lv_obj_set_align(lv_label_4, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_y(lv_label_4, 0);
        lv_obj_add_style(lv_label_4, &set_value, 0);

        lv_obj_t * lv_slider_0 = lv_slider_create(lv_obj_3);
        lv_obj_set_flag(lv_slider_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_slider_0, 320);
        lv_obj_set_height(lv_slider_0, 10);
        lv_obj_set_align(lv_slider_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_slider_0, -12);
        lv_slider_set_min_value(lv_slider_0, 1);
        lv_slider_set_max_value(lv_slider_0, 10);
        lv_slider_bind_value(lv_slider_0, &wled_bri);
        lv_obj_add_style(lv_slider_0, &set_switch, LV_PART_MAIN);
        lv_obj_add_style(lv_slider_0, &set_switch_on, LV_PART_INDICATOR);
        lv_obj_add_style(lv_slider_0, &set_knob, LV_PART_KNOB);

        set_header_create(list, "AUTOMATIONS");

        set_toggle_create(list, "ENABLED", &set_auto_enabled);

        lv_obj_t * lv_obj_4 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_4, 340);
        lv_obj_set_height(lv_obj_4, 56);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_4, &set_bare, 0);
        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_5, "ACTIVE");
        lv_obj_set_align(lv_label_5, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_5, &set_caption, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_6, "IDLE");
        lv_obj_set_align(lv_label_6, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_6, 8, 0);
        lv_obj_add_style(lv_label_6, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &wled_state, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_7, "RIDING");
        lv_obj_set_align(lv_label_7, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_7, 8, 0);
        lv_obj_add_style(lv_label_7, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_7, &wled_state, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_8, "FAST");
        lv_obj_set_align(lv_label_8, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_8, 8, 0);
        lv_obj_add_style(lv_label_8, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_8, &wled_state, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_9, "REGEN");
        lv_obj_set_align(lv_label_9, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_9, 8, 0);
        lv_obj_add_style(lv_label_9, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_9, &wled_state, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_10, "HOT");
        lv_obj_set_align(lv_label_10, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_10, 8, 0);
        lv_obj_set_style_text_color(lv_label_10, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_10, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_10, &wled_state, LV_OBJ_FLAG_HIDDEN, 4);

        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_11, "NO LINK");
        lv_obj_set_align(lv_label_11, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_11, 8, 0);
        lv_obj_set_style_text_color(lv_label_11, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_11, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_11, &wled_state, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_12, "FAULT");
        lv_obj_set_align(lv_label_12, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_12, 8, 0);
        lv_obj_set_style_text_color(lv_label_12, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_12, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_12, &wled_state, LV_OBJ_FLAG_HIDDEN, 6);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_13, "-");
        lv_obj_set_align(lv_label_13, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_pad_right(lv_label_13, 8, 0);
        lv_obj_add_style(lv_label_13, &set_value, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_13, &wled_state, LV_OBJ_FLAG_HIDDEN, 7);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, 2);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_5, &set_rule, 0);

        set_stepper_create(list, "FAST KM/H", &set_auto_fast_kmh, "%d", 5, -5, 10, 150);

        set_stepper_create(list, "REGEN W", &set_auto_regen_w, "%d", 50, -50, 50, 5000);

        set_stepper_create(list, "IDLE S", &set_auto_idle_s, "%d", 1, -1, 1, 120);

        set_toggle_create(list, "SPEED BRIGHTNESS", &set_auto_speed_bri);

        set_look_create(list, "IDLE", &set_auto_idle_en, &set_auto_idle_preset, &set_auto_idle_bri, 1);

        set_look_create(list, "RIDING", &set_auto_riding_en, &set_auto_riding_preset, &set_auto_riding_bri, 2);

        set_look_create(list, "FAST", &set_auto_fast_en, &set_auto_fast_preset, &set_auto_fast_bri, 3);

        set_look_create(list, "REGEN", &set_auto_regen_en, &set_auto_regen_preset, &set_auto_regen_bri, 4);

        set_look_create(list, "HOT", &set_auto_hot_en, &set_auto_hot_preset, &set_auto_hot_bri, 5);

        set_look_create(list, "NO LINK", &set_auto_lost_en, &set_auto_lost_preset, &set_auto_lost_bri, 6);

        set_look_create(list, "FAULT", &set_auto_fault_en, &set_auto_fault_preset, &set_auto_fault_bri, 7);

        set_header_create(list, "GAUGE SCALES");

        set_choice_create(list, "SPEED UNIT", "M/S\nKM/H\nMPH", &ui_speed_unit, 130);

        set_stepper_create(list, "SPEED MAX", &set_speed_scale, "%d", 10, -10, 10, 200);

        set_stepper_create(list, "POWER W", &set_power_scale, "%d", 500, -500, 500, 30000);

        set_stepper_create(list, "REGEN W", &set_regen_scale, "%d", 100, -100, 100, 10000);

        set_stepper_create(list, "MOTOR WARN", &set_motor_warn, "%d", 5, -5, 40, 150);

        set_stepper_create(list, "MOTOR MAX", &set_motor_max, "%d", 5, -5, 40, 150);

        set_stepper_create(list, "FET WARN", &set_fet_warn, "%d", 5, -5, 40, 110);

        set_stepper_create(list, "FET MAX", &set_fet_max, "%d", 5, -5, 40, 110);

        set_header_create(list, "VESC");

        set_stepper_create(list, "CAN ID", &set_vesc_can_id, "%d", 1, -1, 0, 253);

        lv_obj_t * lv_button_0 = lv_button_create(list);
        lv_obj_set_width(lv_button_0, 200);
        lv_obj_set_height(lv_button_0, 52);
        lv_obj_set_style_margin_top(lv_button_0, 24, 0);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_14 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_14, "BACK");
        lv_obj_set_align(lv_label_14, LV_ALIGN_CENTER);

        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, dashboards, LV_SCREEN_LOAD_ANIM_FADE_IN, 300, 0);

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

