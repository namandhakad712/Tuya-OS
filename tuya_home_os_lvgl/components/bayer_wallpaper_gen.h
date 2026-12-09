/**
 * @file bayer_wallpaper_gen.h
 */

#ifndef LVGL_PRO_BAYER_WALLPAPER_GEN_H
#define LVGL_PRO_BAYER_WALLPAPER_GEN_H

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
    BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE = 0,
    BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN = 1,
    BAYER_WALLPAPER_PATTERN_TILE_GLOBE = 2,
    BAYER_WALLPAPER_PATTERN_BOTANICAL_STEM = 3,
    BAYER_WALLPAPER_PATTERN_OCHRE_ARCH = 4,
    BAYER_WALLPAPER_PATTERN_MONO_GRID = 5
} bayer_wallpaper_pattern_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * bayer_wallpaper_create(lv_obj_t * parent);
/**
 * Set the `pattern` variant of a bayer_wallpaper.
 * @param obj       pointer to a bayer_wallpaper, or to any widget inside one
 * @param pattern  the option to switch to
 */
void bayer_wallpaper_set_pattern(lv_obj_t * obj, bayer_wallpaper_pattern_t pattern);

/**
 * Get the current `pattern` variant of a bayer_wallpaper.
 * @param obj       pointer to a bayer_wallpaper, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a bayer_wallpaper
 */
bayer_wallpaper_pattern_t bayer_wallpaper_get_pattern(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BAYER_WALLPAPER_GEN_H*/