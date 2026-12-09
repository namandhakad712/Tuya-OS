/**
 * @file ai_orb_stage_gen.h
 */

#ifndef LVGL_PRO_AI_ORB_STAGE_GEN_H
#define LVGL_PRO_AI_ORB_STAGE_GEN_H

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
    AI_ORB_STAGE_TIMELINE_TIMELINE_RABBIT_SPEAK = 0,
    _AI_ORB_STAGE_TIMELINE_CNT = 1
}ai_orb_stage_timeline_t;

typedef enum {
    AI_ORB_STAGE_SKIN_RABBIT = 0,
    AI_ORB_STAGE_SKIN_THERMAL = 1,
    AI_ORB_STAGE_SKIN_GLOBE = 2,
    AI_ORB_STAGE_SKIN_WAVE = 3
} ai_orb_stage_skin_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * ai_orb_stage_create(lv_obj_t * parent);
/**
 * Set the `skin` variant of a ai_orb_stage.
 * @param obj       pointer to a ai_orb_stage, or to any widget inside one
 * @param skin  the option to switch to
 */
void ai_orb_stage_set_skin(lv_obj_t * obj, ai_orb_stage_skin_t skin);

/**
 * Get the current `skin` variant of a ai_orb_stage.
 * @param obj       pointer to a ai_orb_stage, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a ai_orb_stage
 */
ai_orb_stage_skin_t ai_orb_stage_get_skin(lv_obj_t * obj);

/**
 * Get a timeline of a ai_orb_stage
 * @param obj          pointer to a ai_orb_stage component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * ai_orb_stage_get_timeline(lv_obj_t * obj, ai_orb_stage_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_AI_ORB_STAGE_GEN_H*/