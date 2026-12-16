/**
 * @file set_look_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_look_gen.h"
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

lv_obj_t * set_look_create(lv_obj_t * parent, int32_t index, lv_subject_t * enabled, lv_subject_t * preset, lv_subject_t * brightness, int32_t test_value)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "set_look_#");
        lv_obj_set_width(lv_obj_0, 340);
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 0, 0);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &set_bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_0, &ui_set_look, LV_OBJ_FLAG_HIDDEN, index);
        set_toggle_create(lv_obj_0, "Use this look", enabled);

        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 340);
        lv_obj_set_height(lv_button_0, 56);
        lv_obj_set_style_margin_top(lv_button_0, 8, 0);
        lv_obj_set_style_margin_bottom(lv_button_0, 8, 0);
        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, "Send to WLED now");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);

        lv_obj_add_subject_set_int_event(lv_button_0, &wled_test, LV_EVENT_CLICKED, test_value);

        set_pick_create(lv_obj_0, "WLED preset", preset, 0, 16, "Keep", "16");

        set_pick_create(lv_obj_0, "Brightness", brightness, 0, 11, "Off", "Keep");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

