/**
 * @file set_info_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_info_gen.h"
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

lv_obj_t * set_info_create(lv_obj_t * parent, const char * caption, lv_subject_t * subject)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_info_#");
        lv_obj_set_width(lv_obj_0, 340);
        lv_obj_set_height(lv_obj_0, 76);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, caption);
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_0, 8);
        lv_obj_set_y(lv_label_0, 8);
        lv_obj_add_style(lv_label_0, &set_caption, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_1, subject, NULL);
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_1, 8);
        lv_obj_set_y(lv_label_1, -10);
        lv_obj_add_style(lv_label_1, &set_label, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 1);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_BOTTOM_MID);
        lv_obj_add_style(lv_obj_1, &set_rule, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

