/**
 * @file stats_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "stats_gen.h"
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

lv_obj_t * stats_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`stats` is already initialized as a permanent screen. Returning with no change.");
        return stats;
    }

    static lv_style_t lim_bar_main;
    static lv_style_t lim_bar_ind;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&lim_bar_main);
        lv_style_init(&lim_bar_ind);

        lv_style_set_bg_color(&lim_bar_main, BG_CONTENT);
        lv_style_set_bg_opa(&lim_bar_main, 255);
        lv_style_set_radius(&lim_bar_main, 0);
        lv_style_set_border_width(&lim_bar_main, 0);
        lv_style_set_pad_all(&lim_bar_main, 0);
        lv_style_set_bg_color(&lim_bar_ind, FG_DIMMED);
        lv_style_set_bg_opa(&lim_bar_ind, 255);
        lv_style_set_radius(&lim_bar_ind, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = stats;
        lv_obj_set_name_static(lv_obj_0, "stats_#");
        lv_obj_set_style_bg_color(lv_obj_0, BG_MAIN, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, 255, 0);
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 40);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_1, 10, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &bare, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 6);
        lv_obj_set_height(lv_obj_2, 24);
        lv_obj_add_style(lv_obj_2, &accent_bar, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "TECHNICAL");
        lv_obj_add_style(lv_label_0, &txt_label, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "技術詳細");
        lv_obj_add_style(lv_label_1, &txt_jp, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 360);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_3, -28);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_column(lv_obj_3, 6, 0);
        lv_obj_set_style_pad_row(lv_obj_3, 4, 0);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &bare, 0);
        stat_cell_create(lv_obj_3, "SPD KM/H", &speed_kmh, "%.0f");

        stat_cell_create(lv_obj_3, "POWER W", &esc_power_watt, "%d");

        stat_cell_create(lv_obj_3, "DUTY", &esc_duty_percent, "%d%%");

        stat_cell_create(lv_obj_3, "VOLT", &bat_voltage, "%.1f");

        stat_cell_create(lv_obj_3, "BATTERY", &bat_soc_percent, "%d%%");

        stat_cell_create(lv_obj_3, "FAULT", &esc_fault, "%02d");

        stat_cell_create(lv_obj_3, "TRIP KM", &trip_km, "%.1f");

        stat_cell_create(lv_obj_3, "USED WH", &trip_wh, "%.0f");

        stat_cell_create(lv_obj_3, "REGEN WH", &trip_wh_regen, "%.0f");

        stat_cell_create(lv_obj_3, "WH/KM", &trip_wh_km, "%.1f");

        stat_cell_create(lv_obj_3, "MOTOR °C", &temp_motor, "%d");

        stat_cell_create(lv_obj_3, "ESC °C", &temp_fet, "%d");

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_4, 300);
        lv_obj_set_height(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_4, 148);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_4, 8, 0);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_4, &bare, 0);
        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_4);
        lv_obj_set_width(lv_bar_0, lv_pct(100));
        lv_obj_set_height(lv_bar_0, 8);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 100);
        lv_bar_bind_value(lv_bar_0, &temp_motor_percent);
        lv_obj_add_style(lv_bar_0, &lim_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_0, &lim_bar_ind, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_0, &bar_warm, LV_PART_INDICATOR, &temp_motor_state, 1);
        lv_obj_bind_style(lv_bar_0, &bar_hot, LV_PART_INDICATOR, &temp_motor_state, 2);

        lv_obj_t * lv_bar_1 = lv_bar_create(lv_obj_4);
        lv_obj_set_width(lv_bar_1, lv_pct(100));
        lv_obj_set_height(lv_bar_1, 8);
        lv_bar_set_min_value(lv_bar_1, 0);
        lv_bar_set_max_value(lv_bar_1, 100);
        lv_bar_bind_value(lv_bar_1, &temp_fet_percent);
        lv_obj_add_style(lv_bar_1, &lim_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_1, &lim_bar_ind, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_1, &bar_warm, LV_PART_INDICATOR, &temp_fet_state, 1);
        lv_obj_bind_style(lv_bar_1, &bar_hot, LV_PART_INDICATOR, &temp_fet_state, 2);

        lv_obj_t * lv_bar_2 = lv_bar_create(lv_obj_4);
        lv_obj_set_width(lv_bar_2, lv_pct(100));
        lv_obj_set_height(lv_bar_2, 8);
        lv_bar_set_min_value(lv_bar_2, 0);
        lv_bar_set_max_value(lv_bar_2, 100);
        lv_bar_bind_value(lv_bar_2, &esc_duty_percent);
        lv_obj_add_style(lv_bar_2, &lim_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_2, &lim_bar_ind, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_2, &bar_warm, LV_PART_INDICATOR, &esc_duty_state, 1);
        lv_obj_bind_style(lv_bar_2, &bar_hot, LV_PART_INDICATOR, &esc_duty_state, 2);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "MOT · ESC · DUTY");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_2, 184);
        lv_obj_add_style(lv_label_2, &txt_mono_key, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_3, "LINK OK");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_3, 212);
        lv_obj_add_style(lv_label_3, &txt_mono_key, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &link_state, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_4, "WAITING");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_4, 212);
        lv_obj_add_style(lv_label_4, &txt_mono_key, 0);
        lv_obj_add_style(lv_label_4, &txt_warm, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_4, &link_state, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_5, "LINK STALE");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_5, 212);
        lv_obj_add_style(lv_label_5, &txt_mono_key, 0);
        lv_obj_add_style(lv_label_5, &txt_warm, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_5, &link_state, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_6, "LINK LOST");
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_6, 212);
        lv_obj_add_style(lv_label_6, &txt_mono_key, 0);
        lv_obj_add_style(lv_label_6, &txt_hot, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_6, &link_state, LV_OBJ_FLAG_HIDDEN, 3);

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

