/**
 * @file pcb_led_node_gen.h
 */

#ifndef LVGL_PRO_PCB_LED_NODE_GEN_H
#define LVGL_PRO_PCB_LED_NODE_GEN_H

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

lv_obj_t * pcb_led_node_create(lv_obj_t * parent, const char * pin_name, lv_color_t led_color, int32_t on);
/**
 * Set the `on` property of a pcb_led_node, and notify everything bound to it.
 * @param obj       pointer to a pcb_led_node, or to any widget inside one
 * @param on  the new value
 */
void pcb_led_node_set_on(lv_obj_t * obj, int32_t on);

/**
 * Get the current `on` property of a pcb_led_node.
 * @param obj       pointer to a pcb_led_node, or to any widget inside one
 * @return          the current value, or 0 if `obj` is not in a pcb_led_node
 */
int32_t pcb_led_node_get_on(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_PCB_LED_NODE_GEN_H*/