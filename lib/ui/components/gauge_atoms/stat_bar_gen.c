/**
 * @file stat_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "stat_bar_gen.h"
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

lv_obj_t * stat_bar_create(lv_obj_t * parent, const char * caption, lv_subject_t * value_subject, lv_subject_t * percent_subject, lv_subject_t * state_subject, const char * fmt)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "stat_bar_#");
        lv_obj_set_width(lv_obj_0, 340);
        lv_obj_set_height(lv_obj_0, 66);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, caption);
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_add_style(lv_label_0, &txt_label, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_1, value_subject, fmt);
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_style_pad_right(lv_label_1, 8, 0);
        lv_obj_add_style(lv_label_1, &txt_value, 0);
        lv_obj_bind_style(lv_label_1, &txt_warm, 0, state_subject, 1);
        lv_obj_bind_style(lv_label_1, &txt_hot, 0, state_subject, 2);

        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_0);
        lv_obj_set_width(lv_bar_0, lv_pct(100));
        lv_obj_set_height(lv_bar_0, 14);
        lv_obj_set_align(lv_bar_0, LV_ALIGN_BOTTOM_MID);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 100);
        lv_bar_bind_value(lv_bar_0, percent_subject);
        lv_obj_add_style(lv_bar_0, &gauge_bar_main, LV_PART_MAIN);
        lv_obj_add_style(lv_bar_0, &gauge_bar_indicator, LV_PART_INDICATOR);
        lv_obj_bind_style(lv_bar_0, &bar_warm, LV_PART_INDICATOR, state_subject, 1);
        lv_obj_bind_style(lv_bar_0, &bar_hot, LV_PART_INDICATOR, state_subject, 2);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

