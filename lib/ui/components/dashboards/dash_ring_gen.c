/**
 * @file dash_ring_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_ring_gen.h"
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

lv_obj_t * dash_ring_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t ring_hero;
    static lv_style_t ring_txt;
    static lv_style_t ring_val;
    static lv_style_t ring_speed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&ring_hero);
        lv_style_init(&ring_txt);
        lv_style_init(&ring_val);
        lv_style_init(&ring_speed);

        lv_style_set_text_color(&ring_hero, FG_MAIN);
        lv_style_set_text_font(&ring_hero, hero_michroma);
        lv_style_set_text_color(&ring_txt, FG_DIMMED);
        lv_style_set_text_font(&ring_txt, michroma_md);
        lv_style_set_text_color(&ring_val, FG_MAIN);
        lv_style_set_text_font(&ring_val, michroma_lg);
        lv_style_set_arc_color(&ring_speed, BG_ACCENT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_ring_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * lv_arc_0 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_0, 452);
        lv_obj_set_height(lv_arc_0, 452);
        lv_obj_set_align(lv_arc_0, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_0, 135);
        lv_arc_set_bg_end_angle(lv_arc_0, 45);
        lv_arc_set_min_value(lv_arc_0, 0);
        lv_arc_set_max_value(lv_arc_0, 100);
        lv_obj_set_flag(lv_arc_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_0, &speed_percent);
        lv_obj_set_style_arc_width(lv_arc_0, 26, 0);
        lv_obj_set_style_arc_width(lv_arc_0, 26, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_0, &gauge_arc_track, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_0, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &ring_speed, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &gauge_arc_knob, LV_PART_KNOB);

        lv_obj_t * lv_arc_1 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_1, 388);
        lv_obj_set_height(lv_arc_1, 388);
        lv_obj_set_align(lv_arc_1, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_1, 135);
        lv_arc_set_bg_end_angle(lv_arc_1, 45);
        lv_arc_set_min_value(lv_arc_1, 0);
        lv_arc_set_max_value(lv_arc_1, 100);
        lv_obj_set_flag(lv_arc_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_1, &esc_power_percent);
        lv_obj_set_style_arc_width(lv_arc_1, 10, 0);
        lv_obj_set_style_arc_width(lv_arc_1, 10, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_1, &gauge_arc_track, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_1, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &arc_power_low, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &gauge_arc_knob, LV_PART_KNOB);
        lv_obj_bind_style(lv_arc_1, &arc_power_mid, LV_PART_INDICATOR, &esc_power_state, 1);
        lv_obj_bind_style(lv_arc_1, &arc_power_high, LV_PART_INDICATOR, &esc_power_state, 2);

        lv_obj_t * lv_arc_2 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_2, 388);
        lv_obj_set_height(lv_arc_2, 388);
        lv_obj_set_align(lv_arc_2, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_2, 135);
        lv_arc_set_bg_end_angle(lv_arc_2, 45);
        lv_arc_set_mode(lv_arc_2, LV_ARC_MODE_REVERSE);
        lv_arc_set_min_value(lv_arc_2, 0);
        lv_arc_set_max_value(lv_arc_2, 100);
        lv_obj_set_flag(lv_arc_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_2, &esc_regen_percent);
        lv_obj_set_style_arc_width(lv_arc_2, 10, 0);
        lv_obj_set_style_arc_width(lv_arc_2, 10, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_2, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &arc_regen, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &gauge_arc_knob, LV_PART_KNOB);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "SPEED");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_0, -92);
        lv_obj_add_style(lv_label_0, &txt_muted, 0);

        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_0);
        lv_obj_set_align(speed_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_label_0, -12);
        lv_obj_set_width(speed_label_0, 364);
        lv_obj_set_style_text_align(speed_label_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(speed_label_0, &ring_hero, 0);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_unit_label_0, 58);
        lv_obj_add_style(speed_unit_label_0, &ring_txt, 0);
        lv_obj_add_style(speed_unit_label_0, &tc_muted, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_1, &esc_power_kw, "%+.1f KW");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_1, 92);
        lv_obj_set_width(lv_label_1, 220);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_1, &ring_val, 0);
        lv_obj_bind_style(lv_label_1, &txt_hot, 0, &esc_power_state, 2);
        lv_obj_bind_style(lv_label_1, &tc_regen, 0, &esc_power_state, -1);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "MOTOR");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_2, -72);
        lv_obj_set_y(lv_label_2, 132);
        lv_obj_set_width(lv_label_2, 100);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_2, &ring_txt, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_3, &temp_motor, "%d");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_3, -72);
        lv_obj_set_y(lv_label_3, 160);
        lv_obj_set_width(lv_label_3, 100);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_3, &ring_val, 0);
        lv_obj_bind_style(lv_label_3, &txt_warm, 0, &temp_motor_state, 1);
        lv_obj_bind_style(lv_label_3, &txt_hot, 0, &temp_motor_state, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_4, "ESC");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_4, 72);
        lv_obj_set_y(lv_label_4, 132);
        lv_obj_set_width(lv_label_4, 100);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_4, &ring_txt, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_5, &temp_fet, "%d");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_5, 72);
        lv_obj_set_y(lv_label_5, 160);
        lv_obj_set_width(lv_label_5, 100);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_5, &ring_val, 0);
        lv_obj_bind_style(lv_label_5, &txt_warm, 0, &temp_fet_state, 1);
        lv_obj_bind_style(lv_label_5, &txt_hot, 0, &temp_fet_state, 2);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_6, &bat_soc_percent, "%d%%");
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_6, 196);
        lv_obj_set_width(lv_label_6, 110);
        lv_obj_set_style_text_align(lv_label_6, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_6, &ring_val, 0);
        lv_obj_bind_style(lv_label_6, &txt_warm, 0, &bat_soc_state, 1);
        lv_obj_bind_style(lv_label_6, &txt_hot, 0, &bat_soc_state, 0);

        lv_obj_t * thermal_alert_0 = thermal_alert_create(lv_obj_0);
        lv_obj_set_align(thermal_alert_0, LV_ALIGN_CENTER);
        lv_obj_set_y(thermal_alert_0, -92);
        lv_obj_set_width(thermal_alert_0, 284);

        lv_obj_t * fault_banner_0 = fault_banner_create(lv_obj_0);
        lv_obj_set_align(fault_banner_0, LV_ALIGN_CENTER);
        lv_obj_set_y(fault_banner_0, -92);
        lv_obj_set_width(fault_banner_0, 284);
        lv_obj_set_height(fault_banner_0, 50);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

