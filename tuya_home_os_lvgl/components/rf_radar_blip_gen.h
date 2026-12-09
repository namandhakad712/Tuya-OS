/**
 * @file rf_radar_blip_gen.h
 */

#ifndef LVGL_PRO_RF_RADAR_BLIP_GEN_H
#define LVGL_PRO_RF_RADAR_BLIP_GEN_H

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

lv_obj_t * rf_radar_blip_create(lv_obj_t * parent, const char * dev_name, const char * dev_rssi, const char * dev_mac);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_RF_RADAR_BLIP_GEN_H*/