/**
 * @file tuya_os_native_ui.h
 * @brief Tuya Home OS — Native LVGL v9 UI (Quantized Editorial Hardware design system)
 */

#ifndef __TUYA_OS_NATIVE_UI_H__
#define __TUYA_OS_NATIVE_UI_H__

#include "tuya_cloud_types.h"
#include "tuya_os_ble.h"
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    TUYA_OS_APP_HOME = 0,
    TUYA_OS_APP_LOCK,
    TUYA_OS_APP_TIMER,
    TUYA_OS_APP_CALENDAR,
    TUYA_OS_APP_BROWSER,
    TUYA_OS_APP_RADAR,
    TUYA_OS_APP_PAINT,
    TUYA_OS_APP_SETTINGS,
    TUYA_OS_APP_AI,
    TUYA_OS_APP_CALC,
    TUYA_OS_APP_NOTES,
    TUYA_OS_APP_NEWS,
    TUYA_OS_APP_PCB,
    TUYA_OS_APP_ROOM,
    TUYA_OS_APP_CLIMATE,
    TUYA_OS_APP_ENERGY,
    TUYA_OS_APP_SETUP,
    TUYA_OS_APP_COUNT
} tuya_os_app_id_t;

typedef struct {
    /* Existing bridge/hardware hooks */
    void (*on_wifi_scan)(void);
    void (*on_wifi_connect)(const char *ssid, const char *pass);
    void (*on_bridge_set)(const char *url);
    void (*on_rf_scan)(void);
    void (*on_browser_open)(const char *url);
    void (*on_ai_wake)(void);
    void (*on_ai_stop)(void);
    void (*on_ai_text)(const char *prompt, bool use_cloud_groq);
    void (*on_chime_req)(const char *kind);
    void (*on_news_req)(void);
    void (*on_paint_save)(uint16_t w, uint16_t h, const uint16_t *rgb565);
    void (*on_set_volume)(int volume);
    void (*on_set_mute)(bool muted);
    void (*on_set_brightness)(int brightness);
    void (*on_set_led)(bool on);
    void (*on_setting_sync)(const char *key, const char *val);

    /* Lock screen + PCB hooks */
    void (*on_lock_bg_share)(const uint16_t *rgb565, uint16_t w, uint16_t h);
    void (*on_pcb_pattern)(const char *pattern);
} tuya_os_native_cb_t;

lv_obj_t *tuya_os_native_ui_init(lv_obj_t *parent_screen, const tuya_os_native_cb_t *cb);
void      tuya_os_native_ui_set_visible(bool visible);
void      tuya_os_native_ui_open_app(tuya_os_app_id_t app);
void      tuya_os_native_ui_set_status(const char *wifi_ip, const char *bridge_url,
                                       const char *ws_state, const char *ai_state);
void      tuya_os_native_ui_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count);
void      tuya_os_native_ui_set_ble_list(const tuya_os_ble_dev_t *devs, uint32_t count);
void      tuya_os_native_ui_set_bridge_input(const char *url);
void      tuya_os_native_ui_on_ai_text(bool is_user, const char *text);
void      tuya_os_native_ui_on_news(const char *json_payload);
void      tuya_os_native_ui_on_sync(const char *json_payload);
void      tuya_os_native_ui_show_toast(const char *msg);
void      tuya_os_native_ui_sync_hw(int volume, bool muted, int brightness, bool led_on);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_NATIVE_UI_H__ */
