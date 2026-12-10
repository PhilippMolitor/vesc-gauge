/**
 * @file stats_session_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "stats_session_gen.h"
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

lv_obj_t * stats_session_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "stats_session_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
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
        lv_label_set_text(lv_label_0, "SESSION");
        lv_obj_add_style(lv_label_0, &txt_label, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "走行");
        lv_obj_add_style(lv_label_1, &txt_jp, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 360);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_3, -10);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_column(lv_obj_3, 6, 0);
        lv_obj_set_style_pad_row(lv_obj_3, 4, 0);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &bare, 0);
        lv_obj_t * stat_cell_0 = stat_cell_create(lv_obj_3, "RIDE TIME", &ses_time, "%s");
        lv_obj_set_width(stat_cell_0, 238);

        stat_cell_create(lv_obj_3, "DIST KM", &trip_km, "%.1f");

        stat_cell_create(lv_obj_3, "AVG KM/H", &ses_avg_kmh, "%.1f");

        stat_cell_create(lv_obj_3, "TOP KM/H", &ses_top_kmh, "%.0f");

        stat_cell_create(lv_obj_3, "PEAK KW", &ses_peak_kw, "%.1f");

        stat_cell_create(lv_obj_3, "REGEN KW", &ses_regen_kw, "%.1f");

        stat_cell_create(lv_obj_3, "USED WH", &trip_wh, "%.0f");

        stat_cell_create(lv_obj_3, "REGEN WH", &trip_wh_regen, "%.0f");

        stat_cell_create(lv_obj_3, "MAX MOT °C", &ses_max_motor, "%d");

        stat_cell_create(lv_obj_3, "MAX ESC °C", &ses_max_fet, "%d");

        stat_cell_create(lv_obj_3, "MIN VOLT", &ses_min_volt, "%.1f");

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "SINCE POWER-ON");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_2, 150);
        lv_obj_add_style(lv_label_2, &txt_mono_key, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

