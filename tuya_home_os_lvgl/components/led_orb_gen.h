/**
 * @file led_orb_gen.h
 */

#ifndef LVGL_PRO_LED_ORB_GEN_H
#define LVGL_PRO_LED_ORB_GEN_H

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
    LED_ORB_TIMELINE_TIMELINE_BLINK = 0,
    LED_ORB_TIMELINE_TIMELINE_SOOTHE = 1,
    LED_ORB_TIMELINE_TIMELINE_CHASE = 2,
    _LED_ORB_TIMELINE_CNT = 3
}led_orb_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * led_orb_create(lv_obj_t * parent, int32_t on, lv_color_t color, const char * pulse);
/**
 * Set the `on` property of a led_orb, and notify everything bound to it.
 * @param obj       pointer to a led_orb, or to any widget inside one
 * @param on  the new value
 */
void led_orb_set_on(lv_obj_t * obj, int32_t on);

/**
 * Get the current `on` property of a led_orb.
 * @param obj       pointer to a led_orb, or to any widget inside one
 * @return          the current value, or 0 if `obj` is not in a led_orb
 */
int32_t led_orb_get_on(lv_obj_t * obj);

/**
 * Get a timeline of a led_orb
 * @param obj          pointer to a led_orb component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * led_orb_get_timeline(lv_obj_t * obj, led_orb_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LED_ORB_GEN_H*/