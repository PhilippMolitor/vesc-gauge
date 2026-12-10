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
    static lv_style_t ring_speed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&ring_hero);
        lv_style_init(&ring_txt);
        lv_style_init(&ring_speed);

        lv_style_set_text_color(&ring_hero, FG_MAIN);
        lv_style_set_text_font(&ring_hero, michroma_hero);
        lv_style_set_text_color(&ring_txt, FG_DIMMED);
        lv_style_set_text_font(&ring_txt, michroma_md);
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
        lv_obj_set_width(lv_arc_0, 460);
        lv_obj_set_height(lv_arc_0, 460);
        lv_obj_set_align(lv_arc_0, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_0, 135);
        lv_arc_set_bg_end_angle(lv_arc_0, 45);
        lv_arc_set_min_value(lv_arc_0, 0);
        lv_arc_set_max_value(lv_arc_0, 100);
        lv_obj_set_flag(lv_arc_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_0, &speed_percent);
        lv_obj_set_style_arc_width(lv_arc_0, 22, 0);
        lv_obj_set_style_arc_width(lv_arc_0, 22, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_0, &gauge_arc_track, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_0, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &ring_speed, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &gauge_arc_knob, LV_PART_KNOB);

        lv_obj_t * lv_arc_1 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_1, 396);
        lv_obj_set_height(lv_arc_1, 396);
        lv_obj_set_align(lv_arc_1, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_1, 135);
        lv_arc_set_bg_end_angle(lv_arc_1, 45);
        lv_arc_set_min_value(lv_arc_1, 0);
        lv_arc_set_max_value(lv_arc_1, 100);
        lv_obj_set_flag(lv_arc_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_1, &esc_power_percent);
        lv_obj_set_style_arc_width(lv_arc_1, 6, 0);
        lv_obj_set_style_arc_width(lv_arc_1, 6, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_1, &gauge_arc_track, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_1, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &arc_power_low, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &gauge_arc_knob, LV_PART_KNOB);
        lv_obj_bind_style(lv_arc_1, &arc_power_mid, LV_PART_INDICATOR, &esc_power_state, 1);
        lv_obj_bind_style(lv_arc_1, &arc_power_high, LV_PART_INDICATOR, &esc_power_state, 2);

        lv_obj_t * lv_arc_2 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_2, 396);
        lv_obj_set_height(lv_arc_2, 396);
        lv_obj_set_align(lv_arc_2, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_2, 135);
        lv_arc_set_bg_end_angle(lv_arc_2, 45);
        lv_arc_set_mode(lv_arc_2, LV_ARC_MODE_REVERSE);
        lv_arc_set_min_value(lv_arc_2, 0);
        lv_arc_set_max_value(lv_arc_2, 100);
        lv_obj_set_flag(lv_arc_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_2, &esc_regen_percent);
        lv_obj_set_style_arc_width(lv_arc_2, 6, 0);
        lv_obj_set_style_arc_width(lv_arc_2, 6, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_2, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &arc_regen, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &gauge_arc_knob, LV_PART_KNOB);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "速度");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_0, -92);
        lv_obj_add_style(lv_label_0, &txt_jp, 0);

        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_0);
        lv_obj_set_align(speed_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_label_0, -14);
        lv_obj_set_width(speed_label_0, 340);
        lv_obj_set_style_text_align(speed_label_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(speed_label_0, &ring_hero, 0);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_unit_label_0, 52);
        lv_obj_add_style(speed_unit_label_0, &ring_txt, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_1, &esc_power_kw, "%+.1f KW");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_1, 88);
        lv_obj_set_width(lv_label_1, 160);
        lv_obj_set_style_text_align(lv_label_1, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_1, &ring_txt, 0);
        lv_obj_add_style(lv_label_1, &tc_muted, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_2, &bat_soc_percent, "%d%%");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_2, 150);
        lv_obj_set_width(lv_label_2, 100);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_2, &ring_txt, 0);
        lv_obj_add_style(lv_label_2, &tc_main, 0);
        lv_obj_bind_style(lv_label_2, &txt_warm, 0, &bat_soc_state, 1);
        lv_obj_bind_style(lv_label_2, &txt_hot, 0, &bat_soc_state, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_3, &temp_motor, "M %d°");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_3, -96);
        lv_obj_set_y(lv_label_3, 184);
        lv_obj_set_width(lv_label_3, 90);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_3, &ring_txt, 0);
        lv_obj_bind_style(lv_label_3, &txt_warm, 0, &temp_motor_state, 1);
        lv_obj_bind_style(lv_label_3, &txt_hot, 0, &temp_motor_state, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_4, &bat_voltage, "%.1fV");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_4, 184);
        lv_obj_set_width(lv_label_4, 90);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_4, &ring_txt, 0);
        lv_obj_add_style(lv_label_4, &tc_muted, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_5, &temp_fet, "E %d°");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_5, 96);
        lv_obj_set_y(lv_label_5, 184);
        lv_obj_set_width(lv_label_5, 90);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_5, &ring_txt, 0);
        lv_obj_bind_style(lv_label_5, &txt_warm, 0, &temp_fet_state, 1);
        lv_obj_bind_style(lv_label_5, &txt_hot, 0, &temp_fet_state, 2);

        lv_obj_t * fault_banner_0 = fault_banner_create(lv_obj_0);
        lv_obj_set_align(fault_banner_0, LV_ALIGN_CENTER);
        lv_obj_set_y(fault_banner_0, -136);
        lv_obj_set_width(fault_banner_0, 200);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

