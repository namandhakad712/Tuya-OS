/**
 * @file tuya_os_ws.c
 * @brief RFC 6455 WebSocket client over Tuya TCP/TLS transporters (supports ws://, wss://, DNS)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cJSON.h"
#include "mbedtls/error.h"
#include "mbedtls/net_sockets.h"
#include "mbedtls/ssl.h"
#include "netmgr.h"
#include "tal_api.h"
#include "tal_network.h"
#include "tuya_tls.h"
#include "tuya_transporter.h"

#include "tuya_os_display.h"
#include "tuya_os_ws.h"

#define KV_KEY_BRIDGE_HOST   "tuyaos_host"
#define KV_KEY_BRIDGE_PORT   "tuyaos_port"
#define KV_KEY_BRIDGE_TLS    "tuyaos_tls"
#define KV_KEY_BRIDGE_PATH   "tuyaos_path"
#define KV_KEY_BRIDGE_MIG_V2 "tuyaos_mig_v3"

#define WS_MAX_FRAME_BYTES (340 * 1024)
#define WS_TEXT_MAX_BYTES  (8 * 1024)

typedef struct {
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config  conf;
    tuya_transporter_t  tcp;
} ws_tls_ctx_t;

static char                sg_host[128]     = TUYA_OS_DEFAULT_BRIDGE_HOST;
static char                sg_path[64]      = TUYA_OS_DEFAULT_BRIDGE_PATH;
static uint16_t            sg_port          = TUYA_OS_DEFAULT_BRIDGE_PORT;
static uint8_t             sg_use_tls       = TUYA_OS_DEFAULT_BRIDGE_TLS;

static tuya_transporter_t  sg_trans         = NULL;
static ws_tls_ctx_t       *sg_tls           = NULL;
static bool                sg_connected     = false;
static bool                sg_force_reconn  = false;
static MUTEX_HANDLE        sg_send_mutex    = NULL;
static THREAD_HANDLE       sg_ws_thread     = NULL;
static tuya_os_ws_cmd_cb_t   sg_cmd_cb        = NULL;
static tuya_os_ws_audio_cb_t sg_audio_cb      = NULL;
static uint8_t              *sg_rx_buf        = NULL;
static bool                  sg_led_on        = false;
static uint8_t               sg_volume        = 75;
static bool                  sg_muted         = false;

static void __load_target_from_kv(void)
{
    uint8_t *buf = NULL;
    size_t   len = 0;

    if (tal_kv_get(KV_KEY_BRIDGE_MIG_V2, &buf, &len) != OPRT_OK) {
        /* First boot on v2 cloud-default firmware: migrate stale LAN/http target once */
        uint8_t mig = 1;
        tal_kv_set(KV_KEY_BRIDGE_HOST, (const uint8_t *)sg_host, strlen(sg_host));
        tal_kv_set(KV_KEY_BRIDGE_PORT, (const uint8_t *)&sg_port, sizeof(sg_port));
        tal_kv_set(KV_KEY_BRIDGE_TLS, &sg_use_tls, sizeof(sg_use_tls));
        tal_kv_set(KV_KEY_BRIDGE_PATH, (const uint8_t *)sg_path, strlen(sg_path));
        tal_kv_set(KV_KEY_BRIDGE_MIG_V2, &mig, sizeof(mig));
        return;
    }
    if (buf) {
        tal_kv_free(buf);
    }

    buf = NULL;
    len = 0;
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

static int __ws_tls_rng(void *p_rng, unsigned char *output, size_t output_len)
{
    (void)p_rng;
    return tuya_tls_random(output, output_len);
}

static int __ws_bio_send(void *ctx, const unsigned char *buf, size_t len)
{
    tuya_transporter_t tcp = (tuya_transporter_t)ctx;
    int                n   = tuya_transporter_write(tcp, (uint8_t *)buf, (int)len, 5000);
    if (n == OPRT_RESOURCE_NOT_READY) {
        return MBEDTLS_ERR_SSL_WANT_WRITE;
    }
    if (n <= 0) {
        return MBEDTLS_ERR_NET_SEND_FAILED;
    }
    return n;
}

static int __ws_bio_recv(void *ctx, unsigned char *buf, size_t len)
{
    tuya_transporter_t tcp = (tuya_transporter_t)ctx;
    int                n   = tuya_transporter_read(tcp, (uint8_t *)buf, (int)len, 5000);
    if (n == OPRT_RESOURCE_NOT_READY) {
        return MBEDTLS_ERR_SSL_WANT_READ;
    }
    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        return MBEDTLS_ERR_NET_RECV_FAILED;
    }
    return n;
}

static void __ws_tls_close(ws_tls_ctx_t *tls)
{
    if (!tls) {
        return;
    }
    mbedtls_ssl_free(&tls->ssl);
    mbedtls_ssl_config_free(&tls->conf);
    tal_psram_free(tls);
}

/**
 * @brief Open a direct mbedTLS client session over an already-connected TCP transporter.
 *
 * Uses MBEDTLS_SSL_VERIFY_NONE so user-supplied wss:// tunnels (ngrok, Cloudflare, HF)
 * connect reliably without failing Tuya IoT DNS cert-manager lookups.
 */
static ws_tls_ctx_t *__ws_tls_open(tuya_transporter_t tcp, const char *host)
{
    ws_tls_ctx_t *tls = (ws_tls_ctx_t *)tal_psram_malloc(sizeof(ws_tls_ctx_t));
    if (!tls) {
        return NULL;
    }
    memset(tls, 0, sizeof(ws_tls_ctx_t));
    tls->tcp = tcp;

    mbedtls_ssl_init(&tls->ssl);
    mbedtls_ssl_config_init(&tls->conf);

    int ret = mbedtls_ssl_config_defaults(&tls->conf, MBEDTLS_SSL_IS_CLIENT,
                                          MBEDTLS_SSL_TRANSPORT_STREAM,
                                          MBEDTLS_SSL_PRESET_DEFAULT);
    if (ret != 0) {
        PR_ERR("tuya_os_ws: mbedtls config err -0x%x", -ret);
        __ws_tls_close(tls);
        return NULL;
    }

    /* Force RSA leaf chain + secp256r1 ECDHE because libtls on T5AI omits P-384 / Curve25519 */
    static const int sg_ws_ciphersuites[] = {
        MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256,
        MBEDTLS_TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305_SHA256,
        MBEDTLS_TLS_RSA_WITH_AES_128_GCM_SHA256,
        0,
    };
    static const uint16_t sg_ws_groups[] = {
        MBEDTLS_SSL_IANA_TLS_GROUP_SECP256R1,
        0,
    };
    mbedtls_ssl_conf_ciphersuites(&tls->conf, sg_ws_ciphersuites);
    mbedtls_ssl_conf_groups(&tls->conf, sg_ws_groups);

    mbedtls_ssl_conf_rng(&tls->conf, __ws_tls_rng, NULL);
    mbedtls_ssl_conf_authmode(&tls->conf, MBEDTLS_SSL_VERIFY_NONE);

    if (host && host[0]) {
        ret = mbedtls_ssl_set_hostname(&tls->ssl, host);
        if (ret != 0) {
            PR_ERR("tuya_os_ws: set_hostname err -0x%x", -ret);
            __ws_tls_close(tls);
            return NULL;
        }
    }

    ret = mbedtls_ssl_setup(&tls->ssl, &tls->conf);
    if (ret != 0) {
        PR_ERR("tuya_os_ws: ssl_setup err -0x%x", -ret);
        __ws_tls_close(tls);
        return NULL;
    }

    mbedtls_ssl_set_bio(&tls->ssl, tcp, __ws_bio_send, __ws_bio_recv, NULL);

    SYS_TICK_T deadline = tal_system_get_millisecond() + 12000;
    while ((ret = mbedtls_ssl_handshake(&tls->ssl)) != 0) {
        if (ret != MBEDTLS_ERR_SSL_WANT_READ &&
            ret != MBEDTLS_ERR_SSL_WANT_WRITE &&
            ret != MBEDTLS_ERR_SSL_CRYPTO_IN_PROGRESS) {
            PR_ERR("tuya_os_ws: tls handshake err -0x%x", -ret);
            __ws_tls_close(tls);
            return NULL;
        }
        if (sg_force_reconn || tal_system_get_millisecond() >= deadline) {
            PR_ERR("tuya_os_ws: tls handshake timeout");
            __ws_tls_close(tls);
            return NULL;
        }
    }

    PR_NOTICE("tuya_os_ws: TLS ready (%s)", mbedtls_ssl_get_ciphersuite(&tls->ssl));
    return tls;
}

static int __io_write_all(tuya_transporter_t tcp, ws_tls_ctx_t *tls, const uint8_t *buf, uint32_t len)
{
    uint32_t   sent     = 0;
    SYS_TICK_T deadline = tal_system_get_millisecond() + 5000;
    while (sent < len) {
        if (sg_force_reconn) {
            return -1;
        }
        int n = 0;
        if (tls) {
            n = mbedtls_ssl_write(&tls->ssl, buf + sent, len - sent);
            if (n == MBEDTLS_ERR_SSL_WANT_WRITE ||
                n == MBEDTLS_ERR_SSL_WANT_READ ||
                n == MBEDTLS_ERR_SSL_CRYPTO_IN_PROGRESS) {
                if (tal_system_get_millisecond() >= deadline) {
                    return -1;
                }
                continue;
            }
        } else {
            n = tuya_transporter_write(tcp, (uint8_t *)(buf + sent), (int)(len - sent), 3000);
            if (n == OPRT_RESOURCE_NOT_READY && tal_system_get_millisecond() < deadline) {
                continue;
            }
        }
        if (n <= 0) {
            return -1;
        }
        sent += (uint32_t)n;
    }
    return (int)sent;
}

static int __recv_exact(tuya_transporter_t tcp, ws_tls_ctx_t *tls, uint8_t *buf, uint32_t need)
{
    uint32_t   got      = 0;
    SYS_TICK_T deadline = tal_system_get_millisecond() + 18000;
    while (got < need) {
        if (sg_force_reconn) {
            return -1;
        }
        int n = 0;
        if (tls) {
            n = mbedtls_ssl_read(&tls->ssl, buf + got, need - got);
            if (n == MBEDTLS_ERR_SSL_WANT_READ ||
                n == MBEDTLS_ERR_SSL_WANT_WRITE ||
                n == MBEDTLS_ERR_SSL_CRYPTO_IN_PROGRESS) {
                if (tal_system_get_millisecond() >= deadline) {
                    return -1;
                }
                continue;
            }
        } else {
            n = tuya_transporter_read(tcp, buf + got, (int)(need - got), 5000);
            if (n == OPRT_RESOURCE_NOT_READY && tal_system_get_millisecond() < deadline) {
                continue;
            }
        }
        if (n <= 0) {
            return -1;
        }
        got      += (uint32_t)n;
        deadline  = tal_system_get_millisecond() + 18000;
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
    int sent = (sg_trans != NULL) ? __io_write_all(sg_trans, sg_tls, pkt, hlen + len) : -1;
    tal_mutex_unlock(sg_send_mutex);

    tal_free(pkt);
    return (sent == (int)(hlen + len)) ? OPRT_OK : OPRT_COM_ERROR;
}

static bool __ws_handshake(tuya_transporter_t tcp, ws_tls_ctx_t *tls,
                           const char *host, uint16_t port, const char *path)
{
    char host_hdr[160];
    if ((tls && port == 443) || (!tls && port == 80)) {
        snprintf(host_hdr, sizeof(host_hdr), "%s", host);
    } else {
        snprintf(host_hdr, sizeof(host_hdr), "%s:%u", host, (unsigned)port);
    }

    char req[640];
    int  req_len = snprintf(
        req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "User-Agent: TuyaOS-T5/1.0\r\n"
        "ngrok-skip-browser-warning: 1\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
        "Sec-WebSocket-Version: 13\r\n\r\n",
        (path && path[0]) ? path : "/ws", host_hdr);

    if (__io_write_all(tcp, tls, (const uint8_t *)req, (uint32_t)req_len) != req_len) {
        PR_ERR("tuya_os_ws: hs write fail");
        return false;
    }

    char resp[1024];
    int  pos = 0;
    while (pos < (int)sizeof(resp) - 1) {
        uint8_t ch = 0;
        if (__recv_exact(tcp, tls, &ch, 1) < 0) {
            PR_ERR("tuya_os_ws: hs recv fail pos=%d", pos);
            return false;
        }
        resp[pos++] = (char)ch;
        resp[pos]   = '\0';
        if (pos >= 4 && strstr(resp, "\r\n\r\n") != NULL) {
            break;
        }
    }
    if (strstr(resp, "101") == NULL) {
        PR_WARN("tuya_os_ws: hs bad resp: %.160s", resp);
        return false;
    }
    return true;
}

static void __send_hello(void)
{
    NW_IP_S ip = {0};
    netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_IP, &ip);

    tuya_os_disp_stats_t ds = {0};
    tuya_os_display_get_stats(&ds);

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
    cJSON_AddNumberToObject(root, "rxFps", (double)ds.rx_fps);
    cJSON_AddNumberToObject(root, "decFps", (double)ds.dec_fps);
    cJSON_AddNumberToObject(root, "dropFrames", (double)ds.drop_frames);
    cJSON_AddNumberToObject(root, "decMs", (double)ds.last_dec_ms);
    cJSON_AddNumberToObject(root, "frameBytes", (double)ds.last_frame_bytes);
    cJSON_AddBoolToObject(root, "hwDec", ds.hw_dec);
    cJSON_AddBoolToObject(root, "ledOn", sg_led_on);
    cJSON_AddNumberToObject(root, "volume", (double)sg_volume);
    cJSON_AddBoolToObject(root, "muted", sg_muted);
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

        tuya_transporter_t t = tuya_transporter_create(TRANSPORT_TYPE_TCP, NULL);
        if (t == NULL) {
            tal_system_sleep(2000);
            continue;
        }

        if (tuya_transporter_connect(t, host, (int)port, 8000) != OPRT_OK) {
            tuya_transporter_close(t);
            tuya_transporter_destroy(t);
            tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "Bridge offline", NULL);
            tuya_os_display_set_stream_active(false);
            tal_system_sleep(2500);
            continue;
        }

        int sock_fd = -1;
        if (tuya_transporter_ctrl(t, TUYA_TRANSPORTER_GET_TCP_SOCKET, &sock_fd) == OPRT_OK && sock_fd >= 0) {
            tal_net_disable_nagle(sock_fd);
            tal_net_set_keepalive(sock_fd, TRUE, 15, 5, 3);
        }

        ws_tls_ctx_t *tls = NULL;
        if (use_tls) {
            tls = __ws_tls_open(t, host);
            if (tls == NULL) {
                tuya_transporter_close(t);
                tuya_transporter_destroy(t);
                tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "TLS fail", NULL);
                tuya_os_display_set_stream_active(false);
                tal_system_sleep(2500);
                continue;
            }
        }

        if (!__ws_handshake(t, tls, host, port, path)) {
            __ws_tls_close(tls);
            tuya_transporter_close(t);
            tuya_transporter_destroy(t);
            tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "WS handshake fail", NULL);
            tal_system_sleep(2500);
            continue;
        }

        sg_trans        = t;
        sg_tls          = tls;
        sg_connected    = true;
        sg_force_reconn = false;

        PR_NOTICE("tuya_os_ws: connected to %s%s", target_str, path);
        tuya_os_display_set_status(ip.ip[0] ? ip.ip : "UP", target_str, "Connected", NULL);
        __send_hello();

        SYS_TICK_T last_hb = tal_system_get_millisecond();

        while (!sg_force_reconn) {
            uint8_t hdr[2];
            if (__recv_exact(t, tls, hdr, 2) < 0) {
                break;
            }

            uint8_t  opcode = (uint8_t)(hdr[0] & 0x0Fu);
            bool     masked = (hdr[1] & 0x80u) != 0;
            uint64_t plen   = (uint64_t)(hdr[1] & 0x7Fu);

            if (plen == 126u) {
                uint8_t ext[2];
                if (__recv_exact(t, tls, ext, 2) < 0) {
                    break;
                }
                plen = ((uint64_t)ext[0] << 8) | (uint64_t)ext[1];
            } else if (plen == 127u) {
                uint8_t ext[8];
                if (__recv_exact(t, tls, ext, 8) < 0) {
                    break;
                }
                plen = 0;
                for (int i = 0; i < 8; i++) {
                    plen = (plen << 8) | ext[i];
                }
            }

            uint8_t mkey[4] = {0};
            if (masked && __recv_exact(t, tls, mkey, 4) < 0) {
                break;
            }

            if (plen >= WS_MAX_FRAME_BYTES) {
                PR_WARN("tuya_os_ws: frame too large (%u)", (unsigned)plen);
                break;
            }

            if (plen > 0 && __recv_exact(t, tls, sg_rx_buf, (uint32_t)plen) < 0) {
                break;
            }
            if (masked) {
                for (uint32_t i = 0; i < (uint32_t)plen; i++) {
                    sg_rx_buf[i] ^= mkey[i & 3u];
                }
            }

            if (opcode == 0x02u) {
                if (plen >= 1) {
                    uint8_t ptype = sg_rx_buf[0];
                    if (ptype == 0x03u || ptype == 0x05u || ptype == 0x06u || ptype == 0x07u) {
                        if (sg_audio_cb) {
                            sg_audio_cb(ptype, sg_rx_buf + 1, (uint32_t)(plen - 1));
                        }
                    } else if (plen >= 4) {
                        tuya_os_display_push_frame(sg_rx_buf, (uint32_t)plen);
                    }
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
            if (now - last_hb >= 2000) {
                last_hb = now;
                __send_hello();
            }
        }

        sg_connected = false;
        tal_mutex_lock(sg_send_mutex);
        __ws_tls_close(sg_tls);
        sg_tls = NULL;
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

    char        trimmed[256] = {0};
    const char *start        = url_or_host;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') {
        start++;
    }
    snprintf(trimmed, sizeof(trimmed), "%s", start);
    size_t tlen = strlen(trimmed);
    while (tlen > 0 && (trimmed[tlen - 1] == ' ' || trimmed[tlen - 1] == '\t' ||
                        trimmed[tlen - 1] == '\r' || trimmed[tlen - 1] == '\n')) {
        trimmed[--tlen] = '\0';
    }
    if (!trimmed[0]) {
        return OPRT_INVALID_PARM;
    }

    const char *p          = trimmed;
    bool        has_scheme = false;
    bool        use_tls    = fallback_tls;
    uint16_t    port       = fallback_port;

    if (strncmp(p, "wss://", 6) == 0) {
        use_tls    = true;
        port       = 443;
        p         += 6;
        has_scheme = true;
    } else if (strncmp(p, "https://", 8) == 0) {
        use_tls    = true;
        port       = 443;
        p         += 8;
        has_scheme = true;
    } else if (strncmp(p, "ws://", 5) == 0) {
        use_tls    = false;
        port       = 80;
        p         += 5;
        has_scheme = true;
    } else if (strncmp(p, "http://", 7) == 0) {
        use_tls    = false;
        port       = 80;
        p         += 7;
        has_scheme = true;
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
    } else if (!has_scheme &&
               (strstr(host, ".ngrok") != NULL || strstr(host, ".trycloudflare.com") != NULL ||
                strstr(host, ".hf.space") != NULL || strstr(host, ".altare.") != NULL)) {
        use_tls = true;
        port    = 443;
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

void tuya_os_ws_set_led_state(bool on)
{
    sg_led_on = on;
    if (sg_connected) {
        char buf[64];
        snprintf(buf, sizeof(buf), "{\"type\":\"led_state\",\"on\":%s}", on ? "true" : "false");
        tuya_os_ws_send_text(buf);
    }
}

void tuya_os_ws_set_audio_cb(tuya_os_ws_audio_cb_t audio_cb)
{
    sg_audio_cb = audio_cb;
}

void tuya_os_ws_set_audio_state(uint8_t volume, bool muted)
{
    sg_volume = (volume > 100) ? 100 : volume;
    sg_muted  = muted;
}
