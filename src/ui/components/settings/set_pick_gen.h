/**
 * @file set_pick_gen.h
 */

#ifndef LVGL_PRO_SET_PICK_GEN_H
#define LVGL_PRO_SET_PICK_GEN_H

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

lv_obj_t * set_pick_create(lv_obj_t * parent, const char * caption, lv_subject_t * subject, int32_t min_value, int32_t max_value, const char * min_text, const char * max_text);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SET_PICK_GEN_H*/