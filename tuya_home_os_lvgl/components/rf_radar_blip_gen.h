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

typedef enum {
    RF_RADAR_BLIP_RADIO_BLE = 0,
    RF_RADAR_BLIP_RADIO_WIFI = 1
} rf_radar_blip_radio_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * rf_radar_blip_create(lv_obj_t * parent, const char * dev_name, const char * dev_rssi, const char * dev_mac);
/**
 * Set the `radio` variant of a rf_radar_blip.
 * @param obj       pointer to a rf_radar_blip, or to any widget inside one
 * @param radio  the option to switch to
 */
void rf_radar_blip_set_radio(lv_obj_t * obj, rf_radar_blip_radio_t radio);

/**
 * Get the current `radio` variant of a rf_radar_blip.
 * @param obj       pointer to a rf_radar_blip, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a rf_radar_blip
 */
rf_radar_blip_radio_t rf_radar_blip_get_radio(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_RF_RADAR_BLIP_GEN_H*/