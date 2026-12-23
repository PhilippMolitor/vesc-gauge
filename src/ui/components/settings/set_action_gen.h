/**
 * @file set_action_gen.h
 */

#ifndef LVGL_PRO_SET_ACTION_GEN_H
#define LVGL_PRO_SET_ACTION_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * set_action_create(lv_obj_t * parent, const char * idle, const char * working, const char * done, const char * armed, lv_subject_t * state, lv_subject_t * command, int32_t command_value);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SET_ACTION_GEN_H*/