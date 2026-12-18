/**
 * @file dash_pocket_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_pocket_gen.h"
#include "../../ui.h"

/*********************
 *      DEFINES
 *********************/

#define ARC_SIZE (452)
#define ARC_WIDTH (26)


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

lv_obj_t * dash_pocket_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t pocket_hero;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&pocket_hero);

        lv_style_set_text_color(&pocket_hero, FG_MAIN);
        lv_style_set_text_font(&pocket_hero, hero_crixus);
        lv_style_set_pad_right(&pocket_hero, 12);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_pocket_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * lv_arc_0 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_0, ARC_SIZE);
        lv_obj_set_height(lv_arc_0, ARC_SIZE);
        lv_obj_set_align(lv_arc_0, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_0, 130);
        lv_arc_set_bg_end_angle(lv_arc_0, 250);
        lv_arc_set_min_value(lv_arc_0, 0);
        lv_arc_set_max_value(lv_arc_0, 100);
        lv_obj_set_flag(lv_arc_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_0, &esc_power_percent);
        lv_obj_set_style_arc_width(lv_arc_0, ARC_WIDTH, 0);
        lv_obj_set_style_arc_width(lv_arc_0, ARC_WIDTH, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_0, &gauge_arc_track, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_0, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &arc_power_low, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_0, &gauge_arc_knob, LV_PART_KNOB);
        lv_obj_bind_style(lv_arc_0, &arc_power_mid, LV_PART_INDICATOR, &esc_power_state, 1);
        lv_obj_bind_style(lv_arc_0, &arc_power_high, LV_PART_INDICATOR, &esc_power_state, 2);

        lv_obj_t * lv_arc_1 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_1, ARC_SIZE);
        lv_obj_set_height(lv_arc_1, ARC_SIZE);
        lv_obj_set_align(lv_arc_1, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_1, 130);
        lv_arc_set_bg_end_angle(lv_arc_1, 250);
        lv_arc_set_mode(lv_arc_1, LV_ARC_MODE_REVERSE);
        lv_arc_set_min_value(lv_arc_1, 0);
        lv_arc_set_max_value(lv_arc_1, 100);
        lv_obj_set_flag(lv_arc_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_1, &esc_regen_percent);
        lv_obj_set_style_arc_width(lv_arc_1, ARC_WIDTH, 0);
        lv_obj_set_style_arc_width(lv_arc_1, ARC_WIDTH, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_1, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &arc_regen, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_1, &gauge_arc_knob, LV_PART_KNOB);

        lv_obj_t * lv_arc_2 = lv_arc_create(lv_obj_0);
        lv_obj_set_width(lv_arc_2, ARC_SIZE);
        lv_obj_set_height(lv_arc_2, ARC_SIZE);
        lv_obj_set_align(lv_arc_2, LV_ALIGN_CENTER);
        lv_arc_set_bg_start_angle(lv_arc_2, 290);
        lv_arc_set_bg_end_angle(lv_arc_2, 50);
        lv_arc_set_mode(lv_arc_2, LV_ARC_MODE_REVERSE);
        lv_arc_set_min_value(lv_arc_2, 0);
        lv_arc_set_max_value(lv_arc_2, 100);
        lv_obj_set_flag(lv_arc_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_arc_bind_value(lv_arc_2, &bat_soc_percent);
        lv_obj_set_style_arc_width(lv_arc_2, ARC_WIDTH, 0);
        lv_obj_set_style_arc_width(lv_arc_2, ARC_WIDTH, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &gauge_arc_main, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_2, &gauge_arc_track, LV_PART_MAIN);
        lv_obj_add_style(lv_arc_2, &gauge_arc_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &arc_power_low, LV_PART_INDICATOR);
        lv_obj_add_style(lv_arc_2, &gauge_arc_knob, LV_PART_KNOB);
        lv_obj_bind_style(lv_arc_2, &arc_power_mid, LV_PART_INDICATOR, &bat_soc_state, 1);
        lv_obj_bind_style(lv_arc_2, &arc_power_high, LV_PART_INDICATOR, &bat_soc_state, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "OUT");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_0, -98);
        lv_obj_set_y(lv_label_0, -150);
        lv_obj_add_style(lv_label_0, &txt_muted, 0);
        lv_obj_bind_flag_if_eq(lv_label_0, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "REGEN");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_1, -98);
        lv_obj_set_y(lv_label_1, -150);
        lv_obj_add_style(lv_label_1, &txt_muted, 0);
        lv_obj_add_style(lv_label_1, &tc_regen, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_2, &esc_power_kw, "%+.1f");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_2, -6);
        lv_obj_set_y(lv_label_2, -150);
        lv_obj_set_width(lv_label_2, 140);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(lv_label_2, crixus_italic_xxl, 0);
        lv_obj_set_style_pad_right(lv_label_2, 8, 0);
        lv_obj_add_style(lv_label_2, &txt_value, 0);
        lv_obj_bind_style(lv_label_2, &tc_regen, 0, &esc_power_state, -1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_3, "KW");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_3, 88);
        lv_obj_set_y(lv_label_3, -144);
        lv_obj_add_style(lv_label_3, &txt_label, 0);

        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_0);
        lv_obj_set_align(speed_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_label_0, -22);
        lv_obj_set_width(speed_label_0, 400);
        lv_obj_set_style_text_align(speed_label_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(speed_label_0, &pocket_hero, 0);

        lv_obj_t * stat_readout_0 = stat_readout_create(lv_obj_0, "MOTOR", &temp_motor, &temp_motor_state, "%d°");
        lv_obj_set_align(stat_readout_0, LV_ALIGN_CENTER);
        lv_obj_set_x(stat_readout_0, -112);
        lv_obj_set_y(stat_readout_0, 92);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_style_text_font(speed_unit_label_0, crixus_italic_md, 0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_unit_label_0, 100);
        lv_obj_add_style(speed_unit_label_0, &txt_muted, 0);

        lv_obj_t * stat_readout_1 = stat_readout_create(lv_obj_0, "ESC", &temp_fet, &temp_fet_state, "%d°");
        lv_obj_set_align(stat_readout_1, LV_ALIGN_CENTER);
        lv_obj_set_x(stat_readout_1, 112);
        lv_obj_set_y(stat_readout_1, 92);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_4, &bat_voltage, "%.1f V");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_4, 156);
        lv_obj_set_width(lv_label_4, 160);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_4, &txt_value, 0);
        lv_obj_add_style(lv_label_4, &tc_muted, 0);

        lv_obj_t * thermal_alert_0 = thermal_alert_create(lv_obj_0);
        lv_obj_set_align(thermal_alert_0, LV_ALIGN_CENTER);
        lv_obj_set_y(thermal_alert_0, 158);
        lv_obj_set_width(thermal_alert_0, 288);

        lv_obj_t * fault_banner_0 = fault_banner_create(lv_obj_0);
        lv_obj_set_align(fault_banner_0, LV_ALIGN_CENTER);
        lv_obj_set_y(fault_banner_0, 158);
        lv_obj_set_width(fault_banner_0, 288);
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

