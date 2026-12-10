/**
 * @file set_choice_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_choice_gen.h"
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

lv_obj_t * set_choice_create(lv_obj_t * parent, const char * caption, const char * options, lv_subject_t * subject, int32_t choice_width)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_choice_#");
        lv_obj_set_width(lv_obj_0, 340);
        lv_obj_set_height(lv_obj_0, 56);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, caption);
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(lv_label_0, &set_caption, 0);

        lv_obj_t * lv_dropdown_0 = lv_dropdown_create(lv_obj_0);
        lv_obj_set_flag(lv_dropdown_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_dropdown_0, choice_width);
        lv_obj_set_align(lv_dropdown_0, LV_ALIGN_RIGHT_MID);
        lv_dropdown_set_options(lv_dropdown_0, options);
        lv_dropdown_bind_value(lv_dropdown_0, subject);
        lv_obj_add_style(lv_dropdown_0, &set_dropdown, LV_PART_MAIN);
        lv_obj_add_style(lv_dropdown_0, &set_no_symbol, LV_PART_INDICATOR);
        lv_obj_t * lv_dropdown_list_0 = lv_dropdown_get_list(lv_dropdown_0);
        lv_obj_add_style(lv_dropdown_list_0, &set_dropdown, LV_PART_MAIN);
        lv_obj_add_style(lv_dropdown_list_0, &set_dropdown_list, LV_PART_MAIN);
        lv_obj_add_style(lv_dropdown_list_0, &set_btn_pressed, LV_PART_SELECTED | LV_STATE_CHECKED);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 2);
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

