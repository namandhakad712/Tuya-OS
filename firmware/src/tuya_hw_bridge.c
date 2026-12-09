#include "tuya_hw_bridge.h"
#include "tuya_home_os.h"
#include "tal_log.h"

static TDL_LED_HANDLE_T sg_led = NULL;

static void __led_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(observer);
    if (sg_led == NULL) {
        return;
    }
    int on = lv_subject_get_int(subject);
    tdl_led_set_status(sg_led, on ? TDL_LED_ON : TDL_LED_OFF);
}

void tuya_hw_bridge_init(TDL_LED_HANDLE_T led)
{
    sg_led = led;

    if (subject_led_on == NULL) {
        PR_ERR("tuya_hw_bridge: subject_led_on missing");
        return;
    }

    lv_subject_add_observer(subject_led_on, __led_observer_cb, NULL);
    __led_observer_cb(NULL, subject_led_on);

    PR_NOTICE("tuya_hw_bridge: LED subject bound");
}
