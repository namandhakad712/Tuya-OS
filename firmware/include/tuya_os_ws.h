/**
 * @file tuya_os_ws.h
 * @brief WebSocket client (ws:// and wss:// with DNS) for Tuya OS Bridge
 */

#ifndef __TUYA_OS_WS_H__
#define __TUYA_OS_WS_H__

#include "tuya_cloud_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TUYA_OS_DEFAULT_BRIDGE_HOST
#define TUYA_OS_DEFAULT_BRIDGE_HOST "wrestling-frequently-describing-curtis.trycloudflare.com"
#endif

#ifndef TUYA_OS_DEFAULT_BRIDGE_PORT
#define TUYA_OS_DEFAULT_BRIDGE_PORT 443
#endif

#ifndef TUYA_OS_DEFAULT_BRIDGE_PATH
#define TUYA_OS_DEFAULT_BRIDGE_PATH "/ws"
#endif

#ifndef TUYA_OS_DEFAULT_BRIDGE_TLS
#define TUYA_OS_DEFAULT_BRIDGE_TLS 1
#endif

typedef void (*tuya_os_ws_cmd_cb_t)(const char *json_text);
typedef void (*tuya_os_ws_audio_cb_t)(uint8_t pkt_type, const uint8_t *data, uint32_t len);

/**
 * @brief Initialize and start the WebSocket client task.
 */
OPERATE_RET tuya_os_ws_init(tuya_os_ws_cmd_cb_t cmd_cb);

/**
 * @brief Register handler for binary speaker audio frames (0x03 one-shot MP3, 0x05..0x07 stream).
 */
void tuya_os_ws_set_audio_cb(tuya_os_ws_audio_cb_t audio_cb);

/**
 * @brief Update cached speaker volume/mute state reported in hello telemetry.
 */
void tuya_os_ws_set_audio_state(uint8_t volume, bool muted);

/**
 * @brief Persist target URL (supports ws://host:port/path, wss://domain/path, or raw host).
 */
OPERATE_RET tuya_os_ws_set_url(const char *url_or_host, uint16_t fallback_port, bool fallback_tls);

/**
 * @brief Persist host/port/tls in KV and trigger immediate reconnect.
 */
OPERATE_RET tuya_os_ws_set_target(const char *host, uint16_t port, bool use_tls, const char *path);

/**
 * @brief Read current configured bridge target.
 */
void tuya_os_ws_get_target(char *host_buf, size_t host_buf_len, uint16_t *port_out,
                           bool *tls_out, char *path_buf, size_t path_buf_len);

/**
 * @brief Check whether WebSocket is currently connected.
 */
bool tuya_os_ws_is_connected(void);

/**
 * @brief Send a touch event JSON payload to the bridge.
 */
void tuya_os_ws_send_touch(const char *action, int32_t x, int32_t y);

/**
 * @brief Send AI state update JSON payload to the bridge.
 */
void tuya_os_ws_send_ai_state(const char *state_str);

/**
 * @brief Update cached onboard LED state and notify the bridge if connected.
 */
void tuya_os_ws_set_led_state(bool on);

/**
 * @brief Send a raw JSON text message over WebSocket.
 */
OPERATE_RET tuya_os_ws_send_text(const char *json_str);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_WS_H__ */
