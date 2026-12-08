/**
 * @file tuya_os_display.h
 * @brief LVGL Touch Wi-Fi/Bridge Setup UI + Double-Buffered JPEG Renderer + Touch Relay
 */

#ifndef __TUYA_OS_DISPLAY_H__
#define __TUYA_OS_DISPLAY_H__

#include "tuya_cloud_types.h"
#include "tuya_os_native_ui.h"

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
    tuya_os_native_cb_t        native;
} tuya_os_ui_cb_t;

/**
 * @brief Initialize LVGL, native Wi-Fi/Bridge touch UI, and JPEG stream overlay.
 */
OPERATE_RET tuya_os_display_init(const tuya_os_ui_cb_t *cb);

/**
 * @brief Decode a binary display frame (0x01 JPEG, 0x02 Dirty JPEG, 0x04 RLE RGB565).
 */
OPERATE_RET tuya_os_display_push_frame(const uint8_t *frame_data, uint32_t frame_len);

/**
 * @brief Decode a baseline JPEG frame into RGB565 and display it full-screen.
 */
OPERATE_RET tuya_os_display_push_jpeg(const uint8_t *jpeg_data, uint32_t jpeg_len);

/**
 * @brief Show or hide the streamed bridge layer (falls back to native Wi-Fi/Setup UI).
 */
void tuya_os_display_set_stream_active(bool active);

/**
 * @brief Toggle between Native LVGL OS (false) and Altare Cloud Browser stream (true).
 */
void tuya_os_display_set_browser_mode(bool active);
void tuya_os_display_open_app(tuya_os_app_id_t app);

/**
 * @brief Return true when Altare Cloud Browser mode is active on the LCD.
 */
bool tuya_os_display_is_browser_mode(void);

void tuya_os_display_set_ble_list(const tuya_os_ble_dev_t *devs, uint32_t count);
void tuya_os_display_on_ai_text(bool is_user, const char *text);
void tuya_os_display_on_news(const char *json_payload);
void tuya_os_display_on_sync(const char *json_payload);
void tuya_os_display_sync_hw(int volume, bool muted, int brightness, bool led_on);
void tuya_os_display_toast(const char *msg);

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

typedef struct {
    uint16_t rx_fps;
    uint16_t dec_fps;
    uint32_t drop_frames;
    uint16_t last_dec_ms;
    uint32_t last_frame_bytes;
    bool     hw_dec;
} tuya_os_disp_stats_t;

/**
 * @brief Read current streaming & hardware decode performance telemetry.
 */
void tuya_os_display_get_stats(tuya_os_disp_stats_t *out);

/**
 * @brief Take a full-screen RGB565 snapshot of the active LVGL screen into PSRAM.
 *        The caller owns *out_buf and must free it with tal_psram_free().
 */
OPERATE_RET tuya_os_display_capture_rgb565(uint16_t **out_buf, uint16_t *out_w, uint16_t *out_h);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_DISPLAY_H__ */
