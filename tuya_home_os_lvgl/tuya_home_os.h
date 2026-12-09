/**
 * @file tuya_home_os.h
 */

#ifndef LVGL_PRO_TUYA_HOME_OS_H
#define LVGL_PRO_TUYA_HOME_OS_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      DEFINES
 *********************/

/* Target(s) select at startup: one or more TUYA_HOME_OS_TARGET_* values OR-ed together. */
#ifndef TUYA_HOME_OS_COMPILE_TARGET
#define TUYA_HOME_OS_COMPILE_TARGET TUYA_HOME_OS_TARGET_ALL
#endif

/*********************
 *      INCLUDES
 *********************/

#include "tuya_home_os_gen.h"

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the component library
 */
void tuya_home_os_init(const char * asset_path);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_TUYA_HOME_OS_H*/