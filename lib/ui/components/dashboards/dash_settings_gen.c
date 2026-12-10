/**
 * @file dash_settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_settings_gen.h"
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

lv_obj_t * dash_settings_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_settings_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 8);
        lv_obj_set_height(lv_obj_1, 56);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_obj_1, -140);
        lv_obj_add_style(lv_obj_1, &accent_bar, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "SETTINGS");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_0, 10);
        lv_obj_set_y(lv_label_0, -6);
        lv_obj_add_style(lv_label_0, &set_title, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "TAP TO OPEN");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_1, 10);
        lv_obj_set_y(lv_label_1, 34);
        lv_obj_add_style(lv_label_1, &txt_muted, 0);
        lv_obj_bind_flag_if_eq(lv_label_1, &veh_moving, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "STOP TO OPEN");
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_2, 10);
        lv_obj_set_y(lv_label_2, 34);
        lv_obj_set_style_text_color(lv_label_2, BG_ACCENT, 0);
        lv_obj_add_style(lv_label_2, &txt_label, 0);
        lv_obj_bind_flag_if_eq(lv_label_2, &veh_moving, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_set_width(lv_button_0, 300);
        lv_obj_set_height(lv_button_0, 160);
        lv_obj_set_align(lv_button_0, LV_ALIGN_CENTER);
        lv_obj_add_style(lv_button_0, &set_bare, 0);
        lv_obj_bind_state_if_eq(lv_button_0, &veh_moving, LV_STATE_DISABLED, 1);
        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, settings_screen, LV_SCREEN_LOAD_ANIM_FADE_IN, 300, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

