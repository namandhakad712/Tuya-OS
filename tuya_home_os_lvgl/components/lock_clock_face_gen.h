/**
 * @file lock_clock_face_gen.h
 */

#ifndef LVGL_PRO_LOCK_CLOCK_FACE_GEN_H
#define LVGL_PRO_LOCK_CLOCK_FACE_GEN_H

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
    LOCK_CLOCK_FACE_FACE_EDITORIAL = 0,
    LOCK_CLOCK_FACE_FACE_MONO = 1,
    LOCK_CLOCK_FACE_FACE_COMPACT = 2,
    LOCK_CLOCK_FACE_FACE_STACKED = 3,
    LOCK_CLOCK_FACE_FACE_RAIL = 4,
    LOCK_CLOCK_FACE_FACE_MINIMAL = 5,
    LOCK_CLOCK_FACE_FACE_DIAL = 6,
    LOCK_CLOCK_FACE_FACE_BAUHAUS = 7,
    LOCK_CLOCK_FACE_FACE_SOLAR = 8,
    LOCK_CLOCK_FACE_FACE_METAL = 9,
    LOCK_CLOCK_FACE_FACE_MASCOT = 10,
    LOCK_CLOCK_FACE_FACE_FLIP = 11,
    LOCK_CLOCK_FACE_FACE_PULSE = 12,
    LOCK_CLOCK_FACE_FACE_ORRERY = 13
} lock_clock_face_face_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * lock_clock_face_create(lv_obj_t * parent);
/**
 * Set the `face` variant of a lock_clock_face.
 * @param obj       pointer to a lock_clock_face, or to any widget inside one
 * @param face  the option to switch to
 */
void lock_clock_face_set_face(lv_obj_t * obj, lock_clock_face_face_t face);

/**
 * Get the current `face` variant of a lock_clock_face.
 * @param obj       pointer to a lock_clock_face, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a lock_clock_face
 */
lock_clock_face_face_t lock_clock_face_get_face(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LOCK_CLOCK_FACE_GEN_H*/