/**
 * @file face_thermal_gen.h
 */

#ifndef LVGL_PRO_FACE_THERMAL_GEN_H
#define LVGL_PRO_FACE_THERMAL_GEN_H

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
    FACE_THERMAL_TIMELINE_TIMELINE_PULSE = 0,
    _FACE_THERMAL_TIMELINE_CNT = 1
}face_thermal_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * face_thermal_create(lv_obj_t * parent);

/**
 * Get a timeline of a face_thermal
 * @param obj          pointer to a face_thermal component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * face_thermal_get_timeline(lv_obj_t * obj, face_thermal_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_FACE_THERMAL_GEN_H*/