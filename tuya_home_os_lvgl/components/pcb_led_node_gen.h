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

lv_obj_t * pcb_led_node_create(lv_obj_t * parent, const char * pin_name, lv_color_t led_color, lv_subject_t * gpio_subj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_PCB_LED_NODE_GEN_H*/