#ifndef TUYA_HW_BRIDGE_H
#define TUYA_HW_BRIDGE_H

#include "tdl_led_manage.h"
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Wire LVGL Pro subjects to real hardware (LED now, time/news later). */
void tuya_hw_bridge_init(TDL_LED_HANDLE_T led);
void tuya_calc_del(lv_event_t * event);

#ifdef __cplusplus
}
#endif

#endif
