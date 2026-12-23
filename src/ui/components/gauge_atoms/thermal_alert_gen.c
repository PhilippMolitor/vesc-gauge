/**
 * @file thermal_alert_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "thermal_alert_gen.h"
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

lv_obj_t * thermal_alert_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "thermal_alert_#");
        lv_obj_set_width(lv_obj_0, 296);
        lv_obj_set_height(lv_obj_0, 50);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_CLICKABLE, false);

        lv_obj_add_style(lv_obj_0, &alert_band, 0);
        lv_obj_bind_style(lv_obj_0, &alert_band_cut, 0, &thermal_state, 2);
        lv_obj_bind_flag_if_eq(lv_obj_0, &thermal_state, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, hazard_stripe);
        lv_obj_set_align(lv_image_0, LV_ALIGN_TOP_MID);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 284);
        lv_obj_set_height(lv_obj_1, 40);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_1, &bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "HOT");
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_0, 4);
        lv_obj_set_style_text_font(lv_label_0, chakra_bi_lg, 0);
        lv_obj_bind_flag_if_eq(lv_label_0, &thermal_state, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "CUT");
        lv_obj_set_align(lv_label_1, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_1, 4);
        lv_obj_set_style_text_font(lv_label_1, chakra_bi_lg, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_1, &thermal_state, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "MOTOR");
        lv_obj_set_align(lv_label_2, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_2, 69);
        lv_obj_set_style_text_font(lv_label_2, chakra_bi_lg, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, &thermal_source, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "ESC");
        lv_obj_set_align(lv_label_3, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_3, 69);
        lv_obj_set_style_text_font(lv_label_3, chakra_bi_lg, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_3, &thermal_source, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_4, "PWR");
        lv_obj_set_align(lv_label_4, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_4, -76);
        lv_obj_set_y(lv_label_4, 3);
        lv_obj_set_style_text_font(lv_label_4, chakra_sb_md, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_5, &thermal_power_percent, "%d%%");
        lv_obj_set_align(lv_label_5, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_5, 0);
        lv_obj_set_width(lv_label_5, 74);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_style_text_font(lv_label_5, chakra_bi_lg, 0);
        lv_obj_set_style_pad_right(lv_label_5, 6, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

