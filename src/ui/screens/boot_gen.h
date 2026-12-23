/**
 * @file boot_gen.h
 */

#ifndef LVGL_PRO_BOOT_GEN_H
#define LVGL_PRO_BOOT_GEN_H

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

typedef enum {
    BOOT_TIMELINE_BOOT_ANIM = 0,
    _BOOT_TIMELINE_CNT = 1
}boot_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/



lv_obj_t * boot_create(void);

/**
 * Get a timeline of a boot
 * @param obj          pointer to a boot component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * boot_get_timeline(lv_obj_t * obj, boot_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BOOT_GEN_H*/