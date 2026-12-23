/**
 * @file dash_hud_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_hud_gen.h"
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

lv_obj_t * dash_hud_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t hud_hero;
    static lv_style_t hud_cap;
    static lv_style_t hud_val;
    static lv_style_t hud_bracket;
    static lv_style_t hud_tick;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&hud_hero);
        lv_style_init(&hud_cap);
        lv_style_init(&hud_val);
        lv_style_init(&hud_bracket);
        lv_style_init(&hud_tick);

        lv_style_set_text_color(&hud_hero, FG_MAIN);
        lv_style_set_text_font(&hud_hero, hero_chakra);
        lv_style_set_pad_right(&hud_hero, 12);
        lv_style_set_text_color(&hud_cap, FG_DIMMED);
        lv_style_set_text_font(&hud_cap, chakra_sb_md);
        lv_style_set_text_color(&hud_val, FG_MAIN);
        lv_style_set_text_font(&hud_val, chakra_bi_xl);
        lv_style_set_pad_right(&hud_val, 6);
        lv_style_set_bg_color(&hud_bracket, BG_ACCENT);
        lv_style_set_bg_opa(&hud_bracket, 255);
        lv_style_set_border_width(&hud_bracket, 0);
        lv_style_set_radius(&hud_bracket, 0);
        lv_style_set_bg_color(&hud_tick, BG_MAIN);
        lv_style_set_bg_opa(&hud_tick, 255);
        lv_style_set_border_width(&hud_tick, 0);
        lv_style_set_radius(&hud_tick, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_hud_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "OUT");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_0, -104);
        lv_obj_set_y(lv_label_0, -152);
        lv_obj_add_style(lv_label_0, &txt_muted, 0);
        lv_obj_bind_flag_if_eq(lv_label_0, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "REGEN");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_1, -104);
        lv_obj_set_y(lv_label_1, -152);
        lv_obj_add_style(lv_label_1, &txt_muted, 0);
        lv_obj_add_style(lv_label_1, &tc_regen, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_2, &esc_power_kw, "%+.1f");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_2, -10);
        lv_obj_set_y(lv_label_2, -152);
        lv_obj_set_width(lv_label_2, 120);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_2, &hud_val, 0);
        lv_obj_bind_style(lv_label_2, &txt_hot, 0, &esc_power_state, 2);
        lv_obj_bind_style(lv_label_2, &tc_regen, 0, &esc_power_state, -1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_3, "KW");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_3, 78);
        lv_obj_set_y(lv_label_3, -146);
        lv_obj_add_style(lv_label_3, &hud_cap, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 70);
        lv_obj_set_height(lv_obj_1, 6);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_1, -153);
        lv_obj_set_y(lv_obj_1, -112);
        lv_obj_add_style(lv_obj_1, &hud_bracket, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 6);
        lv_obj_set_height(lv_obj_2, 40);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_2, -185);
        lv_obj_set_y(lv_obj_2, -95);
        lv_obj_add_style(lv_obj_2, &hud_bracket, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 70);
        lv_obj_set_height(lv_obj_3, 6);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_3, 153);
        lv_obj_set_y(lv_obj_3, 62);
        lv_obj_add_style(lv_obj_3, &hud_bracket, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_4, 6);
        lv_obj_set_height(lv_obj_4, 40);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_4, 185);
        lv_obj_set_y(lv_obj_4, 45);
        lv_obj_add_style(lv_obj_4, &hud_bracket, 0);

        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_0);
        lv_obj_set_align(speed_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_label_0, -26);
        lv_obj_set_width(speed_label_0, 356);
        lv_obj_set_style_text_align(speed_label_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(speed_label_0, &hud_hero, 0);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_CENTER);
        lv_obj_set_x(speed_unit_label_0, -150);
        lv_obj_set_y(speed_unit_label_0, 52);
        lv_obj_add_style(speed_unit_label_0, &hud_cap, 0);
        lv_obj_add_style(speed_unit_label_0, &tc_muted, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_5, 364);
        lv_obj_set_height(lv_obj_5, 26);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_5, 92);
        lv_obj_set_flag(lv_obj_5, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_5, &bare, 0);
        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_5);
        lv_obj_set_width(lv_bar_0, 180);
        lv_obj_set_height(lv_bar_0, 18);
        lv_obj_set_align(lv_bar_0, LV_ALIGN_LEFT_MID);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 100);
        lv_bar_bind_value(lv_bar_0, &esc_regen_percent);
        lv_obj_set_style_base_dir(lv_bar_0, LV_BASE_DIR_RTL, 0);
        lv_obj_add_style(lv_bar_0, &gauge_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_0, &gauge_bar_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_bar_0, &bar_regen, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_1 = lv_bar_create(lv_obj_5);
        lv_obj_set_width(lv_bar_1, 180);
        lv_obj_set_height(lv_bar_1, 18);
        lv_obj_set_align(lv_bar_1, LV_ALIGN_RIGHT_MID);
        lv_bar_set_min_value(lv_bar_1, 0);
        lv_bar_set_max_value(lv_bar_1, 100);
        lv_bar_bind_value(lv_bar_1, &esc_power_percent);
        lv_obj_add_style(lv_bar_1, &gauge_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_1, &gauge_bar_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_bar_1, &bar_ok, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_1, &bar_power_mid, LV_PART_INDICATOR, &esc_power_state, 1);
        lv_obj_bind_style(lv_bar_1, &bar_power_high, LV_PART_INDICATOR, &esc_power_state, 2);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_6, 3);
        lv_obj_set_height(lv_obj_6, 18);
        lv_obj_set_align(lv_obj_6, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_6, -137);
        lv_obj_add_style(lv_obj_6, &hud_tick, 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_7, 3);
        lv_obj_set_height(lv_obj_7, 18);
        lv_obj_set_align(lv_obj_7, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_7, -92);
        lv_obj_add_style(lv_obj_7, &hud_tick, 0);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_8, 3);
        lv_obj_set_height(lv_obj_8, 18);
        lv_obj_set_align(lv_obj_8, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_8, -47);
        lv_obj_add_style(lv_obj_8, &hud_tick, 0);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_9, 3);
        lv_obj_set_height(lv_obj_9, 18);
        lv_obj_set_align(lv_obj_9, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_9, 47);
        lv_obj_add_style(lv_obj_9, &hud_tick, 0);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_10, 3);
        lv_obj_set_height(lv_obj_10, 18);
        lv_obj_set_align(lv_obj_10, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_10, 92);
        lv_obj_add_style(lv_obj_10, &hud_tick, 0);

        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_11, 3);
        lv_obj_set_height(lv_obj_11, 18);
        lv_obj_set_align(lv_obj_11, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_11, 137);
        lv_obj_add_style(lv_obj_11, &hud_tick, 0);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_5);
        lv_obj_set_width(lv_obj_12, 4);
        lv_obj_set_height(lv_obj_12, 26);
        lv_obj_set_align(lv_obj_12, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_obj_12, &rule, 0);
        lv_obj_add_style(lv_obj_12, &bg_white, 0);

        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_13, 300);
        lv_obj_set_height(lv_obj_13, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_13, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_13, 156);
        lv_obj_set_flex_flow(lv_obj_13, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_13, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_flag(lv_obj_13, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_13, &bare, 0);
        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_14, 100);
        lv_obj_set_height(lv_obj_14, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_14, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_text_align(lv_obj_14, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_flag(lv_obj_14, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_14, &bare, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_14);
        lv_label_set_text(lv_label_4, "MOTOR");
        lv_obj_set_width(lv_label_4, lv_pct(100));
        lv_obj_add_style(lv_label_4, &hud_cap, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_14);
        lv_label_bind_text(lv_label_5, &temp_motor, "%d°");
        lv_obj_set_width(lv_label_5, lv_pct(100));
        lv_obj_add_style(lv_label_5, &hud_val, 0);
        lv_obj_bind_style(lv_label_5, &txt_warm, 0, &temp_motor_state, 1);
        lv_obj_bind_style(lv_label_5, &txt_hot, 0, &temp_motor_state, 2);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_15, 100);
        lv_obj_set_height(lv_obj_15, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_15, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_text_align(lv_obj_15, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_flag(lv_obj_15, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_15, &bare, 0);
        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_15);
        lv_label_set_text(lv_label_6, "BAT");
        lv_obj_set_width(lv_label_6, lv_pct(100));
        lv_obj_add_style(lv_label_6, &hud_cap, 0);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_15);
        lv_label_bind_text(lv_label_7, &bat_soc_percent, "%d%%");
        lv_obj_set_width(lv_label_7, lv_pct(100));
        lv_obj_add_style(lv_label_7, &hud_val, 0);
        lv_obj_bind_style(lv_label_7, &txt_warm, 0, &bat_soc_state, 1);
        lv_obj_bind_style(lv_label_7, &txt_hot, 0, &bat_soc_state, 0);

        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_16, 100);
        lv_obj_set_height(lv_obj_16, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_16, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_text_align(lv_obj_16, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_flag(lv_obj_16, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_16, &bare, 0);
        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_16);
        lv_label_set_text(lv_label_8, "ESC");
        lv_obj_set_width(lv_label_8, lv_pct(100));
        lv_obj_add_style(lv_label_8, &hud_cap, 0);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_16);
        lv_label_bind_text(lv_label_9, &temp_fet, "%d°");
        lv_obj_set_width(lv_label_9, lv_pct(100));
        lv_obj_add_style(lv_label_9, &hud_val, 0);
        lv_obj_bind_style(lv_label_9, &txt_warm, 0, &temp_fet_state, 1);
        lv_obj_bind_style(lv_label_9, &txt_hot, 0, &temp_fet_state, 2);

        lv_obj_t * thermal_alert_0 = thermal_alert_create(lv_obj_0);
        lv_obj_set_align(thermal_alert_0, LV_ALIGN_CENTER);
        lv_obj_set_y(thermal_alert_0, -152);
        lv_obj_set_width(thermal_alert_0, 296);

        lv_obj_t * fault_banner_0 = fault_banner_create(lv_obj_0);
        lv_obj_set_align(fault_banner_0, LV_ALIGN_CENTER);
        lv_obj_set_y(fault_banner_0, -152);
        lv_obj_set_width(fault_banner_0, 296);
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

