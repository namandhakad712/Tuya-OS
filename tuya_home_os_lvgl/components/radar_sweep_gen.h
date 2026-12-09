/**
 * @file radar_sweep_gen.h
 */

#ifndef LVGL_PRO_RADAR_SWEEP_GEN_H
#define LVGL_PRO_RADAR_SWEEP_GEN_H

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
    RADAR_SWEEP_TIMELINE_TIMELINE_SWEEP = 0,
    _RADAR_SWEEP_TIMELINE_CNT = 1
}radar_sweep_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * radar_sweep_create(lv_obj_t * parent);

/**
 * Get a timeline of a radar_sweep
 * @param obj          pointer to a radar_sweep component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * radar_sweep_get_timeline(lv_obj_t * obj, radar_sweep_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_RADAR_SWEEP_GEN_H*/