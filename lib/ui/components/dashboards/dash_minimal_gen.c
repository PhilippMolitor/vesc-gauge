/**
 * @file dash_minimal_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_minimal_gen.h"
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

lv_obj_t * dash_minimal_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_minimal_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * speed_label_0 = speed_label_create(lv_obj_0);
        lv_obj_set_style_text_font(speed_label_0, crixus_italic_4xl, 0);
        lv_obj_set_align(speed_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_label_0, -10);
        lv_obj_set_style_pad_right(speed_label_0, 20, 0);
        lv_obj_add_style(speed_label_0, &txt_value, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 120);
        lv_obj_set_height(lv_obj_1, 4);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_obj_1, 90);
        lv_obj_add_style(lv_obj_1, &accent_bar, 0);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_style_text_font(speed_unit_label_0, crixus_italic_md, 0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(speed_unit_label_0, 114);
        lv_obj_add_style(speed_unit_label_0, &txt_muted, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

