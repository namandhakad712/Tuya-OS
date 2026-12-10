/**
 * @file calc_key_gen.h
 */

#ifndef LVGL_PRO_CALC_KEY_GEN_H
#define LVGL_PRO_CALC_KEY_GEN_H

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
    CALC_KEY_KIND_NUM = 0,
    CALC_KEY_KIND_OP = 1,
    CALC_KEY_KIND_EQ = 2
} calc_key_kind_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * calc_key_create(lv_obj_t * parent, const char * label);
/**
 * Set the `kind` variant of a calc_key.
 * @param obj       pointer to a calc_key, or to any widget inside one
 * @param kind  the option to switch to
 */
void calc_key_set_kind(lv_obj_t * obj, calc_key_kind_t kind);

/**
 * Get the current `kind` variant of a calc_key.
 * @param obj       pointer to a calc_key, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a calc_key
 */
calc_key_kind_t calc_key_get_kind(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_CALC_KEY_GEN_H*/