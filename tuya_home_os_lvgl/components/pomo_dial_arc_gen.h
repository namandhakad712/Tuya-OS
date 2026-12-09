/**
 * @file pomo_dial_arc_gen.h
 */

#ifndef LVGL_PRO_POMO_DIAL_ARC_GEN_H
#define LVGL_PRO_POMO_DIAL_ARC_GEN_H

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

lv_obj_t * pomo_dial_arc_create(lv_obj_t * parent, const char * caption, const char * unit_suffix, lv_subject_t * value_subj, int32_t min_val, int32_t max_val);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_POMO_DIAL_ARC_GEN_H*/