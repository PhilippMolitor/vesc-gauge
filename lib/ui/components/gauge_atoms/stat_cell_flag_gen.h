/**
 * @file stat_cell_flag_gen.h
 */

#ifndef LVGL_PRO_STAT_CELL_FLAG_GEN_H
#define LVGL_PRO_STAT_CELL_FLAG_GEN_H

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

lv_obj_t * stat_cell_flag_create(lv_obj_t * parent, const char * caption, lv_subject_t * value_subject, const char * fmt, lv_subject_t * flag_subject);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_STAT_CELL_FLAG_GEN_H*/