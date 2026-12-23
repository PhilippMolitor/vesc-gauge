/**
 * @file set_action_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "set_action_gen.h"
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

lv_obj_t * set_action_create(lv_obj_t * parent, const char * idle, const char * working, const char * done, const char * armed, lv_subject_t * state, lv_subject_t * command, int32_t command_value)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "set_action_#");
        lv_obj_set_flag(lv_button_0, LV_OBJ_FLAG_SCROLL_ON_FOCUS, false);
        lv_obj_set_width(lv_button_0, 340);
        lv_obj_set_height(lv_button_0, 56);

        lv_obj_add_style(lv_button_0, &set_btn, 0);
        lv_obj_add_style(lv_button_0, &set_btn_pressed, LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_bind_style(lv_button_0, &set_seg_on, 0, state, 6);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, idle);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_0, state, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_1, working);
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_1, state, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_2 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_2, done);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_2, state, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_3 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_3, "Failed, try again");
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_3, state, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * lv_label_4 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_4, "No VESC link");
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_4, state, LV_OBJ_FLAG_HIDDEN, 4);

        lv_obj_t * lv_label_5 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_5, "Stop the vehicle first");
        lv_obj_set_align(lv_label_5, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_5, state, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_label_6 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_6, armed);
        lv_obj_set_align(lv_label_6, LV_ALIGN_CENTER);
        lv_obj_bind_flag_if_not_eq(lv_label_6, state, LV_OBJ_FLAG_HIDDEN, 6);

        lv_obj_add_subject_set_int_event(lv_button_0, command, LV_EVENT_CLICKED, command_value);

        the_root = lv_button_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

