/**
 * @file set_stepper_gen.h
 */

#ifndef LVGL_PRO_SET_STEPPER_GEN_H
#define LVGL_PRO_SET_STEPPER_GEN_H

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

lv_obj_t * set_stepper_create(lv_obj_t * parent, const char * caption, lv_subject_t * subject, const char * fmt, int32_t step, int32_t step_down, int32_t min_value, int32_t max_value);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SET_STEPPER_GEN_H*/