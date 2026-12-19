/**
 * @file stats_bms_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "stats_bms_gen.h"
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

lv_obj_t * stats_bms_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "stats_bms_#");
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
        lv_label_set_text(lv_label_0, "BMS");
        lv_obj_add_style(lv_label_0, &txt_label, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 360);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_3, 60);
        lv_obj_set_y(lv_obj_3, 88);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_column(lv_obj_3, 6, 0);
        lv_obj_set_style_pad_row(lv_obj_3, 4, 0);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(lv_obj_3, &bare, 0);
        stat_cell_create(lv_obj_3, "PACK V", &bms_t_pack, "%s");

        stat_cell_create(lv_obj_3, "BATT A", &bms_t_amps, "%s");

        stat_cell_create(lv_obj_3, "SOC %", &bms_t_soc, "%s");

        stat_cell_flag_create(lv_obj_3, "CELL MIN", &bms_t_min, "%s", &bms_min_state);

        stat_cell_create(lv_obj_3, "CELL MAX", &bms_t_max, "%s");

        stat_cell_flag_create(lv_obj_3, "DELTA MV", &bms_t_delta, "%s", &bms_delta_state);

        stat_cell_create(lv_obj_3, "HOT CELL", &bms_t_hot, "%s");

        stat_cell_create(lv_obj_3, "SOH %", &bms_t_soh, "%s");

        stat_cell_flag_create(lv_obj_3, "BAL", &bms_t_bal, "%s", &bms_bal_state);

        lv_obj_t * cell_bars = lv_obj_create(lv_obj_0);
        lv_obj_set_name(cell_bars, "cell_bars");
        lv_obj_set_width(cell_bars, 356);
        lv_obj_set_height(cell_bars, 84);
        lv_obj_set_align(cell_bars, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(cell_bars, 62);
        lv_obj_set_y(cell_bars, 292);
        lv_obj_set_flag(cell_bars, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flag(cell_bars, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_add_style(cell_bars, &bare, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "1");
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_1, 62);
        lv_obj_set_y(lv_label_1, 380);
        lv_obj_add_style(lv_label_1, &txt_mono_sm, 0);
        lv_obj_bind_flag_if_eq(lv_label_1, &bms_present, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_2, &bms_t_cells, "%s");
        lv_obj_set_align(lv_label_2, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(lv_label_2, -62);
        lv_obj_set_y(lv_label_2, 380);
        lv_obj_set_width(lv_label_2, 60);
        lv_obj_set_style_text_align(lv_label_2, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_add_style(lv_label_2, &txt_mono_sm, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_3, &bms_t_range, "%s");
        lv_obj_set_align(lv_label_3, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_3, 380);
        lv_obj_set_width(lv_label_3, 260);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_3, &txt_mono_sm, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_4, &bms_t_temps, "%s");
        lv_obj_set_align(lv_label_4, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_4, 400);
        lv_obj_set_width(lv_label_4, 300);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_4, &txt_mono_dim, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_5, &bms_t_status, "%s");
        lv_obj_set_align(lv_label_5, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_5, 430);
        lv_obj_set_width(lv_label_5, 300);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_5, &txt_mono_sm, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

