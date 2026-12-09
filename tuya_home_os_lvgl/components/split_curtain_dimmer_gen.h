/**
 * @file split_curtain_dimmer_gen.h
 */

#ifndef LVGL_PRO_SPLIT_CURTAIN_DIMMER_GEN_H
#define LVGL_PRO_SPLIT_CURTAIN_DIMMER_GEN_H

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
    SPLIT_CURTAIN_DIMMER_KELVIN_CANDLE = 0,
    SPLIT_CURTAIN_DIMMER_KELVIN_WARM = 1,
    SPLIT_CURTAIN_DIMMER_KELVIN_DAY = 2,
    SPLIT_CURTAIN_DIMMER_KELVIN_CRISP = 3
} split_curtain_dimmer_kelvin_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * split_curtain_dimmer_create(lv_obj_t * parent, lv_subject_t * level);
/**
 * Set the `kelvin` variant of a split_curtain_dimmer.
 * @param obj       pointer to a split_curtain_dimmer, or to any widget inside one
 * @param kelvin  the option to switch to
 */
void split_curtain_dimmer_set_kelvin(lv_obj_t * obj, split_curtain_dimmer_kelvin_t kelvin);

/**
 * Get the current `kelvin` variant of a split_curtain_dimmer.
 * @param obj       pointer to a split_curtain_dimmer, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a split_curtain_dimmer
 */
split_curtain_dimmer_kelvin_t split_curtain_dimmer_get_kelvin(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPLIT_CURTAIN_DIMMER_GEN_H*/