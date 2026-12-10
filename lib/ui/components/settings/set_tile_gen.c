/**
 * @file set_tile_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_tile_gen.h"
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

lv_obj_t * set_tile_create(lv_obj_t * parent, const char * caption, int32_t page)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "set_tile_#");
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 160);
        lv_obj_set_height(lv_button_0, 96);

        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_obj_0 = lv_obj_create(lv_button_0);
        lv_obj_set_width(lv_obj_0, 6);
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_align(lv_obj_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_0, &set_bar, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, caption);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_0, 3);

        lv_obj_add_subject_set_int_event(lv_button_0, &ui_set_page, LV_EVENT_CLICKED, page);

        the_root = lv_button_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

