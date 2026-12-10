/**
 * @file dash_terminal_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_terminal_gen.h"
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

lv_obj_t * dash_terminal_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t term_hero;
    static lv_style_t term_key;
    static lv_style_t term_val;
    static lv_style_t term_unit;
    static lv_style_t term_row;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&term_hero);
        lv_style_init(&term_key);
        lv_style_init(&term_val);
        lv_style_init(&term_unit);
        lv_style_init(&term_row);

        lv_style_set_text_color(&term_hero, FG_MAIN);
        lv_style_set_text_font(&term_hero, hero_mono);
        lv_style_set_text_color(&term_key, FG_MUTED);
        lv_style_set_text_font(&term_key, mono_md);
        lv_style_set_text_color(&term_val, FG_MAIN);
        lv_style_set_text_font(&term_val, mono_xl);
        lv_style_set_text_color(&term_unit, FG_DIMMED);
        lv_style_set_text_font(&term_unit, mono_md);
        lv_style_set_width(&term_row, 316);
        lv_style_set_height(&term_row, 36);
        lv_style_set_bg_opa(&term_row, 0);
        lv_style_set_border_width(&term_row, 0);
        lv_style_set_pad_all(&term_row, 0);
        lv_style_set_radius(&term_row, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_terminal_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 50);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 34);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &accent_bar, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "YAIBA//TELEMETRY");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_0, -22);
        lv_obj_set_y(lv_label_0, 4);
        lv_obj_set_style_text_color(lv_label_0, BG_MAIN, 0);
        lv_obj_add_style(lv_label_0, &term_key, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "計器");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_1, 102);
        lv_obj_set_y(lv_label_1, 4);
        lv_obj_set_style_text_color(lv_label_1, BG_MAIN, 0);
        lv_obj_add_style(lv_label_1, &txt_jp, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 316);
        lv_obj_set_height(lv_obj_2, 120);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_2, -78);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_2, &bare, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_2, "SPD");
        lv_obj_set_align(lv_label_2, LV_ALIGN_LEFT_MID);
        lv_obj_set_y(lv_label_2, -14);
        lv_obj_add_style(lv_label_2, &term_key, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_3, "速度");
        lv_obj_set_align(lv_label_3, LV_ALIGN_LEFT_MID);
        lv_obj_set_y(lv_label_3, 14);
        lv_obj_add_style(lv_label_3, &txt_stamp, 0);

        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_2);
        lv_obj_set_align(speed_label_0, LV_ALIGN_RIGHT_MID);
        lv_obj_set_width(speed_label_0, 250);
        lv_obj_set_style_text_align(speed_label_0, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_add_style(speed_label_0, &term_hero, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_3, 76);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_3, 2, 0);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &bare, 0);
        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_3);
        lv_obj_add_style(lv_obj_4, &term_row, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_4, "PWR");
        lv_obj_set_align(lv_label_4, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_4, &term_key, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_4);
        lv_label_bind_text(lv_label_5, &esc_power_kw, "%+05.1f");
        lv_obj_set_align(lv_label_5, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_5, 50);
        lv_obj_set_width(lv_label_5, 100);
        lv_obj_add_style(lv_label_5, &term_val, 0);
        lv_obj_bind_style(lv_label_5, &txt_hot, 0, &esc_power_state, 2);
        lv_obj_bind_style(lv_label_5, &tc_regen, 0, &esc_power_state, -1);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_6, "KW");
        lv_obj_set_align(lv_label_6, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_6, 152);
        lv_obj_add_style(lv_label_6, &term_unit, 0);

        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_4);
        lv_obj_set_width(lv_bar_0, 120);
        lv_obj_set_height(lv_bar_0, 12);
        lv_obj_set_align(lv_bar_0, LV_ALIGN_RIGHT_MID);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 100);
        lv_bar_bind_value(lv_bar_0, &esc_power_percent);
        lv_obj_add_style(lv_bar_0, &gauge_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_0, &gauge_bar_indicator, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_0, &bar_power_mid, LV_PART_INDICATOR, &esc_power_state, 1);
        lv_obj_bind_style(lv_bar_0, &bar_power_high, LV_PART_INDICATOR, &esc_power_state, 2);
        lv_obj_bind_flag_if_eq(lv_bar_0, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_bar_1 = lv_bar_create(lv_obj_4);
        lv_obj_set_width(lv_bar_1, 120);
        lv_obj_set_height(lv_bar_1, 12);
        lv_obj_set_align(lv_bar_1, LV_ALIGN_RIGHT_MID);
        lv_bar_set_min_value(lv_bar_1, 0);
        lv_bar_set_max_value(lv_bar_1, 100);
        lv_bar_bind_value(lv_bar_1, &esc_regen_percent);
        lv_obj_add_style(lv_bar_1, &gauge_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_1, &gauge_bar_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_bar_1, &bar_regen, LV_PART_INDICATOR);
        lv_obj_bind_flag_if_not_eq(lv_bar_1, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_3);
        lv_obj_add_style(lv_obj_5, &term_row, 0);
        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_7, "MOT");
        lv_obj_set_align(lv_label_7, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_7, &term_key, 0);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_5);
        lv_label_bind_text(lv_label_8, &temp_motor, "%03d°");
        lv_obj_set_align(lv_label_8, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_8, 50);
        lv_obj_set_width(lv_label_8, 84);
        lv_obj_add_style(lv_label_8, &term_val, 0);
        lv_obj_bind_style(lv_label_8, &txt_warm, 0, &temp_motor_state, 1);
        lv_obj_bind_style(lv_label_8, &txt_hot, 0, &temp_motor_state, 2);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_9, "ESC");
        lv_obj_set_align(lv_label_9, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_9, 182);
        lv_obj_add_style(lv_label_9, &term_key, 0);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_5);
        lv_label_bind_text(lv_label_10, &temp_fet, "%03d°");
        lv_obj_set_align(lv_label_10, LV_ALIGN_RIGHT_MID);
        lv_obj_set_width(lv_label_10, 84);
        lv_obj_set_style_text_align(lv_label_10, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_add_style(lv_label_10, &term_val, 0);
        lv_obj_bind_style(lv_label_10, &txt_warm, 0, &temp_fet_state, 1);
        lv_obj_bind_style(lv_label_10, &txt_hot, 0, &temp_fet_state, 2);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_3);
        lv_obj_add_style(lv_obj_6, &term_row, 0);
        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_6);
        lv_label_set_text(lv_label_11, "LIM");
        lv_obj_set_align(lv_label_11, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_11, &term_key, 0);

        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_6);
        lv_label_bind_text(lv_label_12, &thermal_power_percent, "%03d");
        lv_obj_set_align(lv_label_12, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_12, 50);
        lv_obj_set_width(lv_label_12, 56);
        lv_obj_add_style(lv_label_12, &term_val, 0);
        lv_obj_bind_style(lv_label_12, &txt_warm, 0, &thermal_state, 1);
        lv_obj_bind_style(lv_label_12, &txt_hot, 0, &thermal_state, 2);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_6);
        lv_label_set_text(lv_label_13, "%");
        lv_obj_set_align(lv_label_13, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_13, 108);
        lv_obj_add_style(lv_label_13, &term_unit, 0);

        lv_obj_t * lv_bar_2 = lv_bar_create(lv_obj_6);
        lv_obj_set_width(lv_bar_2, 164);
        lv_obj_set_height(lv_bar_2, 12);
        lv_obj_set_align(lv_bar_2, LV_ALIGN_RIGHT_MID);
        lv_bar_set_min_value(lv_bar_2, 0);
        lv_bar_set_max_value(lv_bar_2, 100);
        lv_bar_bind_value(lv_bar_2, &thermal_power_percent);
        lv_obj_add_style(lv_bar_2, &gauge_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_2, &gauge_bar_indicator, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_2, &bar_warm, LV_PART_INDICATOR, &thermal_state, 1);
        lv_obj_bind_style(lv_bar_2, &bar_hot, LV_PART_INDICATOR, &thermal_state, 2);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_3);
        lv_obj_add_style(lv_obj_7, &term_row, 0);
        lv_obj_t * lv_label_14 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_14, "BAT");
        lv_obj_set_align(lv_label_14, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_14, &term_key, 0);

        lv_obj_t * lv_label_15 = lv_label_create(lv_obj_7);
        lv_label_bind_text(lv_label_15, &bat_soc_percent, "%03d");
        lv_obj_set_align(lv_label_15, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_15, 50);
        lv_obj_set_width(lv_label_15, 56);
        lv_obj_add_style(lv_label_15, &term_val, 0);
        lv_obj_bind_style(lv_label_15, &txt_warm, 0, &bat_soc_state, 1);
        lv_obj_bind_style(lv_label_15, &txt_hot, 0, &bat_soc_state, 0);

        lv_obj_t * lv_label_16 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_16, "%");
        lv_obj_set_align(lv_label_16, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_16, 108);
        lv_obj_add_style(lv_label_16, &term_unit, 0);

        lv_obj_t * lv_label_17 = lv_label_create(lv_obj_7);
        lv_label_bind_text(lv_label_17, &bat_voltage, "%04.1fV");
        lv_obj_set_align(lv_label_17, LV_ALIGN_RIGHT_MID);
        lv_obj_set_width(lv_label_17, 100);
        lv_obj_set_style_text_align(lv_label_17, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_add_style(lv_label_17, &term_val, 0);
        lv_obj_add_style(lv_label_17, &tc_muted, 0);

        lv_obj_t * thermal_alert_0 = thermal_alert_create(lv_obj_0);
        lv_obj_set_align(thermal_alert_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(thermal_alert_0, 34);
        lv_obj_set_width(thermal_alert_0, lv_pct(100));

        lv_obj_t * fault_banner_0 = fault_banner_create(lv_obj_0);
        lv_obj_set_align(fault_banner_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(fault_banner_0, 34);
        lv_obj_set_width(fault_banner_0, lv_pct(100));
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

