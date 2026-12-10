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

#define ARC_SIZE (474)
#define ARC_WIDTH (14)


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
        lv_arc_set_bg_start_angle(lv_arc_0, 100);
        lv_arc_set_bg_end_angle(lv_arc_0, 260);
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
        lv_arc_set_bg_start_angle(lv_arc_1, 100);
        lv_arc_set_bg_end_angle(lv_arc_1, 260);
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
        lv_arc_set_bg_start_angle(lv_arc_2, 280);
        lv_arc_set_bg_end_angle(lv_arc_2, 80);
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
        lv_label_set_text(lv_label_0, "PWR");
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_0, 34);
        lv_obj_set_y(lv_label_0, -118);
        lv_obj_set_style_transform_rotation(lv_label_0, -450, 0);
        lv_obj_add_style(lv_label_0, &txt_muted, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "BAT");
        lv_obj_set_align(lv_label_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_1, -34);
        lv_obj_set_y(lv_label_1, -118);
        lv_obj_set_style_transform_rotation(lv_label_1, 450, 0);
        lv_obj_add_style(lv_label_1, &txt_muted, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 62);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_1, 10, 0);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_1, &bare, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 6);
        lv_obj_set_height(lv_obj_2, 44);
        lv_obj_add_style(lv_obj_2, &accent_bar, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_3, 0, 0);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &bare, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_2, "OUTPUT KW");
        lv_obj_add_style(lv_label_2, &txt_label, 0);
        lv_obj_bind_flag_if_eq(lv_label_2, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_3, "REGEN KW");
        lv_obj_set_style_text_color(lv_label_3, REGEN, 0);
        lv_obj_add_style(lv_label_3, &txt_label, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_3);
        lv_label_bind_text(lv_label_4, &esc_power_kw, "%+.1f");
        lv_obj_add_style(lv_label_4, &txt_value, 0);

        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_0);
        lv_obj_set_style_text_font(speed_label_0, crixus_italic_4xl, 0);
        lv_obj_set_align(speed_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_label_0, -6);
        lv_obj_set_style_pad_right(speed_label_0, 20, 0);
        lv_obj_add_style(speed_label_0, &txt_value, 0);
        lv_obj_add_style(speed_label_0, &txt_value, LV_PART_MAIN);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_style_text_font(speed_unit_label_0, crixus_italic_lg, 0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_unit_label_0, 96);
        lv_obj_add_style(speed_unit_label_0, &txt_label, 0);

        lv_obj_t * stat_readout_0 = stat_readout_create(lv_obj_0, "MOTOR", &temp_motor, &temp_motor_state, "%d°");
        lv_obj_set_align(stat_readout_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(stat_readout_0, 92);
        lv_obj_set_y(stat_readout_0, -92);

        lv_obj_t * stat_readout_1 = stat_readout_create(lv_obj_0, "ESC", &temp_fet, &temp_fet_state, "%d°");
        lv_obj_set_align(stat_readout_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_x(stat_readout_1, -92);
        lv_obj_set_y(stat_readout_1, -92);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_5, &bat_voltage, "%.1f V");
        lv_obj_set_align(lv_label_5, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_5, -58);
        lv_obj_add_style(lv_label_5, &txt_label, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, 48);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_obj_4, -110);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_4, &accent_bar, 0);
        lv_obj_bind_flag_if_eq(lv_obj_4, &esc_fault, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_4);
        lv_label_bind_text(lv_label_6, &esc_fault, "FAULT %02d");
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_label_6, &txt_value, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

