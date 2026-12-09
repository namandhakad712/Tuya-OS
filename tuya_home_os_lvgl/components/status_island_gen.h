/**
 * @file status_island_gen.h
 */

#ifndef LVGL_PRO_STATUS_ISLAND_GEN_H
#define LVGL_PRO_STATUS_ISLAND_GEN_H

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
    STATUS_ISLAND_TIMELINE_TIMELINE_ISLAND_POP = 0,
    _STATUS_ISLAND_TIMELINE_CNT = 1
}status_island_timeline_t;

typedef enum {
    STATUS_ISLAND_TONE_IDLE = 0,
    STATUS_ISLAND_TONE_FOCUS = 1,
    STATUS_ISLAND_TONE_VOICE = 2,
    STATUS_ISLAND_TONE_ALERT = 3
} status_island_tone_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * status_island_create(lv_obj_t * parent, const char * pill_text);
/**
 * Set the `tone` variant of a status_island.
 * @param obj       pointer to a status_island, or to any widget inside one
 * @param tone  the option to switch to
 */
void status_island_set_tone(lv_obj_t * obj, status_island_tone_t tone);

/**
 * Get the current `tone` variant of a status_island.
 * @param obj       pointer to a status_island, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a status_island
 */
status_island_tone_t status_island_get_tone(lv_obj_t * obj);

/**
 * Set the `pill_text` property of a status_island, and notify everything bound to it.
 * @param obj       pointer to a status_island, or to any widget inside one
 * @param pill_text  the new value. It is copied, so it need not stay alive
 */
void status_island_set_pill_text(lv_obj_t * obj, const char * pill_text);

/**
 * Get the current `pill_text` property of a status_island.
 * @param obj       pointer to a status_island, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a status_island
 */
const char * status_island_get_pill_text(lv_obj_t * obj);

/**
 * Get a timeline of a status_island
 * @param obj          pointer to a status_island component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * status_island_get_timeline(lv_obj_t * obj, status_island_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_STATUS_ISLAND_GEN_H*/