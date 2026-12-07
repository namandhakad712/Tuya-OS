/**
 * @file tuya_os_display.h
 * @brief LVGL Touch Wi-Fi/Bridge Setup UI + Double-Buffered JPEG Renderer + Touch Relay
 */

#ifndef __TUYA_OS_DISPLAY_H__
#define __TUYA_OS_DISPLAY_H__

#include "tuya_cloud_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TUYA_OS_DISP_WIDTH  320
#define TUYA_OS_DISP_HEIGHT 480

typedef void (*tuya_os_ui_wifi_scan_cb_t)(void);
typedef void (*tuya_os_ui_wifi_conn_cb_t)(const char *ssid, const char *pass);
typedef void (*tuya_os_ui_bridge_set_cb_t)(const char *url);

typedef struct {
    tuya_os_ui_wifi_scan_cb_t  on_wifi_scan;
    tuya_os_ui_wifi_conn_cb_t  on_wifi_connect;
    tuya_os_ui_bridge_set_cb_t on_bridge_set;
} tuya_os_ui_cb_t;

/**
 * @brief Initialize LVGL, native Wi-Fi/Bridge touch UI, and JPEG stream overlay.
 */
OPERATE_RET tuya_os_display_init(const tuya_os_ui_cb_t *cb);

/**
 * @brief Decode a baseline JPEG frame into RGB565 and display it full-screen.
 */
OPERATE_RET tuya_os_display_push_jpeg(const uint8_t *jpeg_data, uint32_t jpeg_len);

/**
 * @brief Show or hide the streamed bridge layer (falls back to native Wi-Fi/Setup UI).
 */
void tuya_os_display_set_stream_active(bool active);

/**
 * @brief Update status labels on the native setup screen.
 */
void tuya_os_display_set_status(const char *wifi_ip, const char *bridge_url,
                                const char *ws_state, const char *ai_state);

/**
 * @brief Populate scanned Wi-Fi SSIDs on the native LVGL setup screen.
 */
void tuya_os_display_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count);

/**
 * @brief Pre-fill the bridge URL textarea on the native setup screen.
 */
void tuya_os_display_set_bridge_input(const char *url);

/**
 * @brief Adjust LCD backlight brightness (0-100).
 */
OPERATE_RET tuya_os_display_set_brightness(uint8_t percent);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_DISPLAY_H__ */
