/**
 * @file tuya_os_native_ui.h
 * @brief Native LVGL v9 Phone OS Shell + Built-in Apps + On-Demand Cloud Browser Switch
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
    TUYA_OS_APP_TIMER,
    TUYA_OS_APP_CALENDAR,
    TUYA_OS_APP_RF_RADAR,
    TUYA_OS_APP_ORB_AI,
    TUYA_OS_APP_CALC,
    TUYA_OS_APP_NOTES,
    TUYA_OS_APP_PAINT,
    TUYA_OS_APP_NEWS,
    TUYA_OS_APP_SETTINGS,
    TUYA_OS_APP_SETUP,
    TUYA_OS_APP_BROWSER_LAUNCHER,
} tuya_os_app_id_t;

typedef struct {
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
} tuya_os_native_cb_t;

/**
 * @brief Initialize the native LVGL OS root container on parent_screen.
 */
lv_obj_t *tuya_os_native_ui_init(lv_obj_t *parent_screen, const tuya_os_native_cb_t *cb);

/**
 * @brief Show or hide the entire native OS UI (hidden while Cloud Browser streams).
 */
void tuya_os_native_ui_set_visible(bool visible);

/**
 * @brief Switch directly to an app or Home.
 */
void tuya_os_native_ui_open_app(tuya_os_app_id_t app);

/**
 * @brief Update live status bar / setup screen connection labels.
 */
void tuya_os_native_ui_set_status(const char *wifi_ip, const char *bridge_url,
                                  const char *ws_state, const char *ai_state);

/**
 * @brief Update scanned Wi-Fi list for Setup & RF Radar.
 */
void tuya_os_native_ui_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count);

/**
 * @brief Update scanned BLE device list for RF Radar.
 */
void tuya_os_native_ui_set_ble_list(const tuya_os_ble_dev_t *devs, uint32_t count);

/**
 * @brief Pre-fill the bridge WSS URL box in Setup.
 */
void tuya_os_native_ui_set_bridge_input(const char *url);

/**
 * @brief Append an ASR or AI text bubble to Living Orb AI.
 */
void tuya_os_native_ui_on_ai_text(bool is_user, const char *text);

/**
 * @brief Populate News Reader from lightweight JSON array/string payload.
 */
void tuya_os_native_ui_on_news(const char *json_payload);

/**
 * @brief Apply remote dashboard / bridge state sync JSON.
 */
void tuya_os_native_ui_on_sync(const char *json_payload);

/**
 * @brief Display a brief non-blocking toast pill in the status bar / top of screen.
 */
void tuya_os_native_ui_show_toast(const char *msg);

/**
 * @brief Sync physical hardware state into native UI controls (volume/mute/brightness/led).
 */
void tuya_os_native_ui_sync_hw(int volume, bool muted, int brightness, bool led_on);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_NATIVE_UI_H__ */
