/**
 * @file app_squircle_gen.h
 */

#ifndef LVGL_PRO_APP_SQUIRCLE_GEN_H
#define LVGL_PRO_APP_SQUIRCLE_GEN_H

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

lv_obj_t * app_squircle_create(lv_obj_t * parent, const void * icon, const char * label, const char * accent);
/**
 * Set the `accent` property of a app_squircle, and notify everything bound to it.
 * @param obj       pointer to a app_squircle, or to any widget inside one
 * @param accent  the new value. It is copied, so it need not stay alive
 */
void app_squircle_set_accent(lv_obj_t * obj, const char * accent);

/**
 * Get the current `accent` property of a app_squircle.
 * @param obj       pointer to a app_squircle, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a app_squircle
 */
const char * app_squircle_get_accent(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_APP_SQUIRCLE_GEN_H*/