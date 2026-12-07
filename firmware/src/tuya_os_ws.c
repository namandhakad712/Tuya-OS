/**
 * @file tuya_os_ws.c
 * @brief RFC 6455 WebSocket client over Tuya TCP/TLS transporters (supports ws://, wss://, DNS)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cJSON.h"
#include "netmgr.h"
#include "tal_api.h"
#include "tuya_tls.h"
#include "tuya_transporter.h"

#include "tuya_os_display.h"
#include "tuya_os_ws.h"

#define KV_KEY_BRIDGE_HOST "tuyaos_host"
#define KV_KEY_BRIDGE_PORT "tuyaos_port"
#define KV_KEY_BRIDGE_TLS  "tuyaos_tls"
#define KV_KEY_BRIDGE_PATH "tuyaos_path"

#define WS_MAX_FRAME_BYTES (256 * 1024)
#define WS_TEXT_MAX_BYTES  (8 * 1024)

static char                sg_host[128]     = TUYA_OS_DEFAULT_BRIDGE_HOST;
static char                sg_path[64]      = TUYA_OS_DEFAULT_BRIDGE_PATH;
static uint16_t            sg_port          = TUYA_OS_DEFAULT_BRIDGE_PORT;
static uint8_t             sg_use_tls       = TUYA_OS_DEFAULT_BRIDGE_TLS;

static tuya_transporter_t  sg_trans         = NULL;
static bool                sg_connected     = false;
static bool                sg_force_reconn  = false;
static MUTEX_HANDLE        sg_send_mutex    = NULL;
static THREAD_HANDLE       sg_ws_thread     = NULL;
static tuya_os_ws_cmd_cb_t sg_cmd_cb        = NULL;
static uint8_t            *sg_rx_buf        = NULL;

static void __load_target_from_kv(void)
{
    uint8_t *buf = NULL;
    size_t   len = 0;

    if (tal_kv_get(KV_KEY_BRIDGE_HOST, &buf, &len) == OPRT_OK && buf && len > 0) {
        size_t cp = (len < sizeof(sg_host) - 1) ? len : (sizeof(sg_host) - 1);
        memcpy(sg_host, buf, cp);
        sg_host[cp] = '\0';
        tal_kv_free(buf);
    }
    buf = NULL;
    len = 0;
    if (tal_kv_get(KV_KEY_BRIDGE_PORT, &buf, &len) == OPRT_OK && buf && len == sizeof(uint16_t)) {
        memcpy(&sg_port, buf, sizeof(uint16_t));
        tal_kv_free(buf);
    }
    buf = NULL;
    len = 0;
    if (tal_kv_get(KV_KEY_BRIDGE_TLS, &buf, &len) == OPRT_OK && buf && len == sizeof(uint8_t)) {
        sg_use_tls = buf[0] ? 1 : 0;
        tal_kv_free(buf);
    }
    buf = NULL;
    len = 0;
    if (tal_kv_get(KV_KEY_BRIDGE_PATH, &buf, &len) == OPRT_OK && buf && len > 0) {
        size_t cp = (len < sizeof(sg_path) - 1) ? len : (sizeof(sg_path) - 1);
        memcpy(sg_path, buf, cp);
        sg_path[cp] = '\0';
        tal_kv_free(buf);
    }
}

static int __recv_exact(tuya_transporter_t t, uint8_t *buf, uint32_t need)
{
    uint32_t got = 0;
    while (got < need) {
        if (sg_force_reconn) {
            return -1;
        }
        int n = tuya_transporter_read(t, buf + got, (int)(need - got), 15000);
        if (n <= 0) {
            return -1;
        }
        got += (uint32_t)n;
    }
    return (int)got;
}

static OPERATE_RET __ws_send_frame(uint8_t opcode, const uint8_t *payload, uint32_t len)
{
    if (sg_trans == NULL || !sg_connected) {
        return OPRT_COM_ERROR;
    }

    uint8_t  header[14];
    uint32_t hlen     = 0;
    uint32_t mask_key = (uint32_t)tal_system_get_millisecond() ^ 0xA55A1234u;
    uint8_t  mask[4]  = {
        (uint8_t)(mask_key & 0xFFu),
        (uint8_t)((mask_key >> 8) & 0xFFu),
        (uint8_t)((mask_key >> 16) & 0xFFu),
        (uint8_t)((mask_key >> 24) & 0xFFu),
    };

    header[0] = (uint8_t)(0x80u | (opcode & 0x0Fu));
    if (len <= 125u) {
        header[1] = (uint8_t)(0x80u | len);
        hlen      = 2;
    } else if (len <= 65535u) {
        header[1] = (uint8_t)(0x80u | 126u);
        header[2] = (uint8_t)((len >> 8) & 0xFFu);
        header[3] = (uint8_t)(len & 0xFFu);
        hlen      = 4;
    } else {
        return OPRT_INVALID_PARM;
    }
    memcpy(header + hlen, mask, 4);
    hlen += 4;

    uint8_t *pkt = (uint8_t *)tal_malloc(hlen + len);
    if (pkt == NULL) {
        return OPRT_MALLOC_FAILED;
    }
    memcpy(pkt, header, hlen);
    for (uint32_t i = 0; i < len; i++) {
        pkt[hlen + i] = (uint8_t)(payload[i] ^ mask[i & 3u]);
    }

    tal_mutex_lock(sg_send_mutex);
    int sent = (sg_trans != NULL) ? tuya_transporter_write(sg_trans, pkt, (int)(hlen + len), 3000) : -1;
    tal_mutex_unlock(sg_send_mutex);

    tal_free(pkt);
    return (sent == (int)(hlen + len)) ? OPRT_OK : OPRT_COM_ERROR;
}

static bool __ws_handshake(tuya_transporter_t t, const char *host, uint16_t port, const char *path)
{
    char req[512];
    int  req_len = snprintf(
        req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s:%u\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
        "Sec-WebSocket-Version: 13\r\n\r\n",
        (path && path[0]) ? path : "/ws", host, (unsigned)port);

    if (tuya_transporter_write(t, (uint8_t *)req, req_len, 5000) != req_len) {
        return false;
    }

    char resp[768];
    int  pos = 0;
    while (pos < (int)sizeof(resp) - 1) {
        int n = tuya_transporter_read(t, (uint8_t *)(resp + pos), 1, 5000);
        if (n <= 0) {
            return false;
        }
        pos += n;
        resp[pos] = '\0';
        if (pos >= 4 && strstr(resp, "\r\n\r\n") != NULL) {
            break;
        }
    }
    return (strstr(resp, "101") != NULL);
}

static void __send_hello(void)
{
    NW_IP_S ip = {0};
    netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_IP, &ip);

    cJSON *root = cJSON_CreateObject();
    if (!root) {
        return;
    }
    cJSON_AddStringToObject(root, "type", "hello");
    cJSON_AddStringToObject(root, "board", "TUYA_T5AI_BOARD");
    cJSON_AddStringToObject(root, "ip", ip.ip[0] ? ip.ip : "0.0.0.0");
    cJSON_AddStringToObject(root, "aiState", "READY");
    cJSON_AddNumberToObject(root, "heap", (double)tal_system_get_free_heap_size());
    cJSON_AddNumberToObject(root, "psram", (double)tal_psram_get_free_heap_size());
    char *s = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    if (s) {
        tuya_os_ws_send_text(s);
        cJSON_free(s);
    }
}

static void __ws_task(void *arg)
{
    (void)arg;
    sg_rx_buf = (uint8_t *)tal_psram_malloc(WS_MAX_FRAME_BYTES);
    if (sg_rx_buf == NULL) {
        PR_ERR("tuya_os_ws: PSRAM rx alloc failed");
        tal_thread_delete(sg_ws_thread);
        sg_ws_thread = NULL;
        return;
    }

    while (1) {
        netmgr_status_e net_stat = NETMGR_LINK_DOWN;
        netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_STATUS, &net_stat);
        if (net_stat == NETMGR_LINK_DOWN) {
            tuya_os_display_set_stream_active(false);
            tal_system_sleep(1000);
            continue;
        }

        char     host[128];
        char     path[64];
        uint16_t port    = 8765;
        bool     use_tls = false;
        tuya_os_ws_get_target(host, sizeof(host), &port, &use_tls, path, sizeof(path));

        char target_str[200];
        snprintf(target_str, sizeof(target_str), "%s://%s:%u",
                 use_tls ? "wss" : "ws", host, (unsigned)port);
        NW_IP_S ip = {0};
        netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_IP, &ip);
        tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "Connecting...", NULL);

        tuya_transporter_t t = tuya_transporter_create(
            use_tls ? TRANSPORT_TYPE_TLS : TRANSPORT_TYPE_TCP, NULL);
        if (t == NULL) {
            tal_system_sleep(2000);
            continue;
        }

        if (use_tls) {
            tuya_tls_config_t tls_cfg = {
                .mode   = TUYA_TLS_SERVER_CERT_MODE,
                .verify = false,
            };
            tuya_transporter_ctrl(t, TUYA_TRANSPORTER_SET_TLS_CONFIG, &tls_cfg);
        }

        if (tuya_transporter_connect(t, host, (int)port, 8000) != OPRT_OK) {
            tuya_transporter_close(t);
            tuya_transporter_destroy(t);
            tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "Bridge offline", NULL);
            tuya_os_display_set_stream_active(false);
            tal_system_sleep(2500);
            continue;
        }

        if (!__ws_handshake(t, host, port, path)) {
            tuya_transporter_close(t);
            tuya_transporter_destroy(t);
            tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "WS handshake fail", NULL);
            tal_system_sleep(2500);
            continue;
        }

        sg_trans        = t;
        sg_connected    = true;
        sg_force_reconn = false;

        PR_NOTICE("tuya_os_ws: connected to %s%s", target_str, path);
        tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "Connected", NULL);
        __send_hello();

        SYS_TICK_T last_hb = tal_system_get_millisecond();

        while (!sg_force_reconn) {
            uint8_t hdr[2];
            if (__recv_exact(t, hdr, 2) < 0) {
                break;
            }

            uint8_t  opcode = (uint8_t)(hdr[0] & 0x0Fu);
            bool     masked = (hdr[1] & 0x80u) != 0;
            uint64_t plen   = (uint64_t)(hdr[1] & 0x7Fu);

            if (plen == 126u) {
                uint8_t ext[2];
                if (__recv_exact(t, ext, 2) < 0) {
                    break;
                }
                plen = ((uint64_t)ext[0] << 8) | (uint64_t)ext[1];
            } else if (plen == 127u) {
                uint8_t ext[8];
                if (__recv_exact(t, ext, 8) < 0) {
                    break;
                }
                plen = 0;
                for (int i = 0; i < 8; i++) {
                    plen = (plen << 8) | ext[i];
                }
            }

            uint8_t mkey[4] = {0};
            if (masked && __recv_exact(t, mkey, 4) < 0) {
                break;
            }

            if (plen >= WS_MAX_FRAME_BYTES) {
                PR_WARN("tuya_os_ws: frame too large (%u)", (unsigned)plen);
                break;
            }

            if (plen > 0 && __recv_exact(t, sg_rx_buf, (uint32_t)plen) < 0) {
                break;
            }
            if (masked) {
                for (uint32_t i = 0; i < (uint32_t)plen; i++) {
                    sg_rx_buf[i] ^= mkey[i & 3u];
                }
            }

            if (opcode == 0x02u) {
                if (plen > 1 && sg_rx_buf[0] == 0x01u) {
                    tuya_os_display_push_jpeg(sg_rx_buf + 1, (uint32_t)(plen - 1));
                } else if (plen > 2 && sg_rx_buf[0] == 0xFFu && sg_rx_buf[1] == 0xD8u) {
                    tuya_os_display_push_jpeg(sg_rx_buf, (uint32_t)plen);
                }
            } else if (opcode == 0x01u) {
                uint32_t tlen   = (plen < WS_TEXT_MAX_BYTES - 1) ? (uint32_t)plen : (WS_TEXT_MAX_BYTES - 1);
                sg_rx_buf[tlen] = '\0';
                if (sg_cmd_cb) {
                    sg_cmd_cb((const char *)sg_rx_buf);
                }
            } else if (opcode == 0x09u) {
                __ws_send_frame(0x0Au, sg_rx_buf, (uint32_t)plen);
            } else if (opcode == 0x08u) {
                break;
            }

            SYS_TICK_T now = tal_system_get_millisecond();
            if (now - last_hb >= 5000) {
                last_hb = now;
                __send_hello();
            }
        }

        sg_connected = false;
        tal_mutex_lock(sg_send_mutex);
        tuya_transporter_close(sg_trans);
        tuya_transporter_destroy(sg_trans);
        sg_trans = NULL;
        tal_mutex_unlock(sg_send_mutex);

        tuya_os_display_set_stream_active(false);
        tuya_os_display_set_status(NULL, NULL, "Reconnecting...", NULL);
        tal_system_sleep(1500);
    }
}

OPERATE_RET tuya_os_ws_init(tuya_os_ws_cmd_cb_t cmd_cb)
{
    OPERATE_RET rt = OPRT_OK;

    sg_cmd_cb = cmd_cb;
    __load_target_from_kv();
    TUYA_CALL_ERR_RETURN(tal_mutex_create_init(&sg_send_mutex));

    THREAD_CFG_T cfg = {
        .thrdname   = "tuya_os_ws",
        .priority   = THREAD_PRIO_2,
        .stackDepth = 1024 * 8,
    };
    return tal_thread_create_and_start(&sg_ws_thread, NULL, NULL, __ws_task, NULL, &cfg);
}

OPERATE_RET tuya_os_ws_set_target(const char *host, uint16_t port, bool use_tls, const char *path)
{
    if (!host || !host[0] || port == 0) {
        return OPRT_INVALID_PARM;
    }
    snprintf(sg_host, sizeof(sg_host), "%s", host);
    sg_port    = port;
    sg_use_tls = use_tls ? 1 : 0;
    snprintf(sg_path, sizeof(sg_path), "%s", (path && path[0]) ? path : "/ws");

    tal_kv_set(KV_KEY_BRIDGE_HOST, (const uint8_t *)sg_host, strlen(sg_host));
    tal_kv_set(KV_KEY_BRIDGE_PORT, (const uint8_t *)&sg_port, sizeof(sg_port));
    tal_kv_set(KV_KEY_BRIDGE_TLS, &sg_use_tls, sizeof(sg_use_tls));
    tal_kv_set(KV_KEY_BRIDGE_PATH, (const uint8_t *)sg_path, strlen(sg_path));

    sg_force_reconn = true;
    return OPRT_OK;
}

OPERATE_RET tuya_os_ws_set_url(const char *url_or_host, uint16_t fallback_port, bool fallback_tls)
{
    if (!url_or_host || !url_or_host[0]) {
        return OPRT_INVALID_PARM;
    }

    const char *p       = url_or_host;
    bool        use_tls = fallback_tls;
    uint16_t    port    = fallback_port;

    if (strncmp(p, "wss://", 6) == 0) {
        use_tls = true;
        port    = 443;
        p      += 6;
    } else if (strncmp(p, "https://", 8) == 0) {
        use_tls = true;
        port    = 443;
        p      += 8;
    } else if (strncmp(p, "ws://", 5) == 0) {
        use_tls = false;
        port    = 80;
        p      += 5;
    } else if (strncmp(p, "http://", 7) == 0) {
        use_tls = false;
        port    = 80;
        p      += 7;
    }

    char host[128] = {0};
    char path[64]  = "/ws";

    const char *slash = strchr(p, '/');
    size_t      hlen  = slash ? (size_t)(slash - p) : strlen(p);
    if (hlen >= sizeof(host)) {
        hlen = sizeof(host) - 1;
    }
    memcpy(host, p, hlen);
    host[hlen] = '\0';

    if (slash && slash[0]) {
        snprintf(path, sizeof(path), "%s", slash);
    }

    char *colon = strchr(host, ':');
    if (colon) {
        *colon = '\0';
        int parsed = atoi(colon + 1);
        if (parsed > 0 && parsed <= 65535) {
            port = (uint16_t)parsed;
        }
    }

    return tuya_os_ws_set_target(host, port, use_tls, path);
}

void tuya_os_ws_get_target(char *host_buf, size_t host_buf_len, uint16_t *port_out,
                           bool *tls_out, char *path_buf, size_t path_buf_len)
{
    if (host_buf && host_buf_len > 0) {
        snprintf(host_buf, host_buf_len, "%s", sg_host);
    }
    if (port_out) {
        *port_out = sg_port;
    }
    if (tls_out) {
        *tls_out = (sg_use_tls != 0);
    }
    if (path_buf && path_buf_len > 0) {
        snprintf(path_buf, path_buf_len, "%s", sg_path);
    }
}

bool tuya_os_ws_is_connected(void)
{
    return sg_connected;
}

OPERATE_RET tuya_os_ws_send_text(const char *json_str)
{
    if (!json_str) {
        return OPRT_INVALID_PARM;
    }
    return __ws_send_frame(0x01u, (const uint8_t *)json_str, (uint32_t)strlen(json_str));
}

void tuya_os_ws_send_touch(const char *action, int32_t x, int32_t y)
{
    char buf[128];
    snprintf(buf, sizeof(buf), "{\"type\":\"%s\",\"x\":%d,\"y\":%d}",
             action ? action : "touch_start", (int)x, (int)y);
    tuya_os_ws_send_text(buf);
}

void tuya_os_ws_send_ai_state(const char *state_str)
{
    char buf[96];
    snprintf(buf, sizeof(buf), "{\"type\":\"ai_state\",\"state\":\"%s\"}",
             state_str ? state_str : "STANDBY");
    tuya_os_ws_send_text(buf);
}
