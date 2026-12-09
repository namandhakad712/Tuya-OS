/**
 * @file tuya_app_main.c
 * @brief Tuya OS T5-AI Hybrid Firmware (0x01 Bridge + LVGL Wi-Fi/Setup + Native Tuya AI)
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cJSON.h"
#include "tal_api.h"
#include "tal_cli.h"
#include "tal_workq_service.h"
#include "tkl_output.h"
#include "tuya_authorize.h"
#include "tuya_config.h"
#include "tuya_iot.h"
#include "tuya_iot_dp.h"
#include "netmgr.h"
#include "board_com_api.h"

#if defined(ENABLE_WIFI) && (ENABLE_WIFI == 1)
#include "netconn_wifi.h"
#include "tal_wifi.h"
#endif
#if defined(ENABLE_LIBLWIP) && (ENABLE_LIBLWIP == 1)
#include "lwip_init.h"
#endif
#if defined(ENABLE_BLUETOOTH) && (ENABLE_BLUETOOTH == 1)
#include "tal_bluetooth.h"
#include "tuya_os_ble.h"
#endif

#include "ai_chat_main.h"
#include "ai_audio_player.h"
#include "ai_manage_mode.h"
#include "tuya_ai_agent.h"
#include "tuya_ai_input.h"
#include "tdl_button_manage.h"
#include "tdl_led_manage.h"
#include "tuya_hw_bridge.h"

#include "tuya_os_display.h"
#include "tuya_os_ws.h"

#ifndef PROJECT_VERSION
#define PROJECT_VERSION "1.0.0"
#endif

#define KV_KEY_WIFI_SSID "tuyaos_ssid"
#define KV_KEY_WIFI_PASS "tuyaos_pass"
#define KV_KEY_VOL       "tuyaos_vol"
#define KV_KEY_MUTE      "tuyaos_mute"

tuya_iot_client_t       ai_client;
tuya_iot_license_t      license;
static TDL_LED_HANDLE_T sg_led_hdl    = NULL;
static uint8_t          sg_vol        = 75;
static bool             sg_muted      = false;
static uint8_t          sg_brightness = 90;
static bool             sg_led_on     = false;
static char             sg_ai_acc[320] = {0};

static void __apply_audio_volume(uint8_t vol, bool muted, bool persist)
{
    sg_vol   = (vol > 100) ? 100 : vol;
    sg_muted = muted;
    int eff  = muted ? 0 : (int)sg_vol;
    ai_audio_player_set_vol(eff);
    ai_chat_set_volume(eff);
    tuya_os_ws_set_audio_state(sg_vol, sg_muted);
    if (persist) {
        uint8_t m = sg_muted ? 1 : 0;
        tal_kv_set(KV_KEY_VOL, &sg_vol, sizeof(sg_vol));
        tal_kv_set(KV_KEY_MUTE, &m, sizeof(m));
    }
}

static void __on_ws_audio(uint8_t pkt_type, const uint8_t *data, uint32_t len)
{
    if (sg_muted || sg_vol == 0) {
        return;
    }
    if (pkt_type == 0x03u && data && len > 0) {
        ai_audio_play_data(AI_AUDIO_CODEC_MP3, (uint8_t *)data, len);
    } else if (pkt_type == 0x05u) {
        ai_audio_play_tts_stream(AI_AUDIO_PLAYER_TTS_START, AI_AUDIO_CODEC_MP3, NULL, 0);
        if (data && len > 0) {
            ai_audio_play_tts_stream(AI_AUDIO_PLAYER_TTS_DATA, AI_AUDIO_CODEC_MP3, (char *)data, (int)len);
        }
    } else if (pkt_type == 0x06u && data && len > 0) {
        ai_audio_play_tts_stream(AI_AUDIO_PLAYER_TTS_DATA, AI_AUDIO_CODEC_MP3, (char *)data, (int)len);
    } else if (pkt_type == 0x07u) {
        ai_audio_play_tts_stream(AI_AUDIO_PLAYER_TTS_STOP, AI_AUDIO_CODEC_MP3, NULL, 0);
    }
}

#if defined(BUTTON_NAME)
static TDL_BUTTON_HANDLE sg_usr_btn_hdl = NULL;

static void __on_user_btn_event(char *name, TDL_BUTTON_TOUCH_EVENT_E event, void *arg)
{
    (void)name;
    (void)arg;
    if (event == TDL_BUTTON_PRESS_SINGLE_CLICK) {
        if (tuya_os_display_is_browser_mode()) {
            PR_NOTICE("User button click -> rotate browser");
            if (tuya_os_ws_is_connected()) {
                tuya_os_ws_send_text("{\"type\":\"rotate_button\"}");
            }
        } else {
            PR_NOTICE("User button click -> Home");
            tuya_os_display_open_app(TUYA_OS_APP_HOME);
        }
    } else if (event == TDL_BUTTON_PRESS_DOUBLE_CLICK) {
        PR_NOTICE("User button double-click -> Exit Browser / Home");
        if (tuya_os_display_is_browser_mode()) {
            tuya_os_display_set_browser_mode(false);
            if (tuya_os_ws_is_connected()) {
                tuya_os_ws_send_text("{\"type\":\"browser_close\"}");
            }
        }
        tuya_os_display_open_app(TUYA_OS_APP_HOME);
    } else if (event == TDL_BUTTON_LONG_PRESS_START) {
        PR_NOTICE("User button long-press -> Wake AI");
        if (!tuya_os_display_is_browser_mode()) {
            tuya_os_display_open_app(TUYA_OS_APP_AI);
        }
        ai_mode_handle_key(TDL_BUTTON_PRESS_SINGLE_CLICK, NULL);
    }
}
#endif

#if defined(ENABLE_BLUETOOTH) && (ENABLE_BLUETOOTH == 1)
static volatile bool sg_ble_scan_busy = false;

static void __ble_scan_work(void *arg)
{
    (void)arg;
    if (sg_ble_scan_busy) {
        return;
    }
    sg_ble_scan_busy = true;
    tuya_os_ble_begin_collect();

    TAL_BLE_SCAN_PARAMS_T scan_cfg = {
        .type          = TAL_BLE_SCAN_TYPE_ACTIVE,
        .scan_interval = 100,
        .scan_window   = 60,
        .timeout       = 2200,
        .filter_dup    = 0,
    };
    OPERATE_RET rt = tal_ble_scan_start(&scan_cfg);
    if (rt == OPRT_OK) {
        tal_system_sleep(2200);
        tal_ble_scan_stop();
    } else {
        PR_WARN("BLE scan start rt=%d", rt);
    }
    tuya_os_ble_end_collect();
    sg_ble_scan_busy = false;

    tuya_os_ble_dev_t devs[TUYA_OS_BLE_MAX_DEVS];
    uint32_t          cnt  = tuya_os_ble_get_results(devs, TUYA_OS_BLE_MAX_DEVS);
    tuya_os_display_set_ble_list(devs, cnt);

    if (!tuya_os_ws_is_connected()) {
        return;
    }

    cJSON            *root = cJSON_CreateObject();
    cJSON            *arr  = cJSON_CreateArray();
    if (!root || !arr) {
        cJSON_Delete(root);
        cJSON_Delete(arr);
        return;
    }

    for (uint32_t i = 0; i < cnt; i++) {
        cJSON *item = cJSON_CreateObject();
        char   mac[20];
        snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
                 devs[i].addr[5], devs[i].addr[4], devs[i].addr[3],
                 devs[i].addr[2], devs[i].addr[1], devs[i].addr[0]);
        char disp_name[48];
        if (devs[i].name[0]) {
            snprintf(disp_name, sizeof(disp_name), "%s", devs[i].name);
        } else if (devs[i].vendor[0]) {
            snprintf(disp_name, sizeof(disp_name), "%s BLE", devs[i].vendor);
        } else {
            snprintf(disp_name, sizeof(disp_name), "BLE %02X:%02X",
                     devs[i].addr[1], devs[i].addr[0]);
        }
        cJSON_AddStringToObject(item, "name", disp_name);
        cJSON_AddStringToObject(item, "mac", mac);
        cJSON_AddNumberToObject(item, "rssi", devs[i].rssi);
        cJSON_AddStringToObject(item, "vendor", devs[i].vendor[0] ? devs[i].vendor : "BLE");
        cJSON_AddStringToObject(item, "addrType", devs[i].addr_type == 0 ? "PUBLIC" : "RANDOM");
        cJSON_AddItemToArray(arr, item);
    }

    cJSON_AddStringToObject(root, "type", "ble_scan");
    cJSON_AddItemToObject(root, "devices", arr);
    char *s = cJSON_PrintUnformatted(root);
    if (s) {
        tuya_os_ws_send_text(s);
        cJSON_free(s);
    }
    cJSON_Delete(root);
}

static void __schedule_ble_scan(void)
{
    tal_workq_schedule(WORKQ_SYSTEM, __ble_scan_work, NULL);
}
#endif

static const char *__ai_state_str(AI_MODE_STATE_E st)
{
    switch (st) {
    case AI_MODE_STATE_LISTEN:
        return "LISTENING";
    case AI_MODE_STATE_UPLOAD:
        return "UPLOADING";
    case AI_MODE_STATE_THINK:
        return "THINKING";
    case AI_MODE_STATE_SPEAK:
        return "SPEAKING";
    default:
        return "STANDBY";
    }
}

static void __send_ai_text_evt(const char *type, const char *phase, const char *txt, uint16_t txt_len, bool is_empty)
{
    if (!tuya_os_ws_is_connected()) {
        return;
    }
    cJSON *root = cJSON_CreateObject();
    if (!root) {
        return;
    }
    cJSON_AddStringToObject(root, "type", type);
    if (phase) {
        cJSON_AddStringToObject(root, "phase", phase);
    }
    if (is_empty) {
        cJSON_AddBoolToObject(root, "empty", true);
    }
    if (txt && txt_len > 0) {
        char   buf[512];
        size_t n = (txt_len < sizeof(buf) - 1) ? txt_len : (sizeof(buf) - 1);
        memcpy(buf, txt, n);
        buf[n] = '\0';
        cJSON_AddStringToObject(root, "text", buf);
    }
    char *s = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    if (s) {
        tuya_os_ws_send_text(s);
        cJSON_free(s);
    }
}

static void __ai_chat_event_cb(AI_NOTIFY_EVENT_T *event)
{
    if (!event) {
        return;
    }
    switch (event->type) {
    case AI_USER_EVT_MODE_STATE_UPDATE: {
        AI_MODE_STATE_E st  = (AI_MODE_STATE_E)(intptr_t)event->data;
        const char     *str = __ai_state_str(st);
        tuya_os_display_set_status(NULL, NULL, NULL, str);
        tuya_os_ws_send_ai_state(str);
    } break;
    case AI_USER_EVT_ASR_OK: {
        AI_NOTIFY_TEXT_T *t = (AI_NOTIFY_TEXT_T *)event->data;
        if (t && t->data && t->datalen > 0) {
            char asr_buf[192];
            size_t cpy = (t->datalen < sizeof(asr_buf) - 1) ? t->datalen : (sizeof(asr_buf) - 1);
            memcpy(asr_buf, t->data, cpy);
            asr_buf[cpy] = '\0';
            tuya_os_display_on_ai_text(true, asr_buf);
            __send_ai_text_evt("ai_asr", NULL, t->data, t->datalen, false);
        }
    } break;
    case AI_USER_EVT_ASR_EMPTY:
    case AI_USER_EVT_ASR_ERROR:
    case AI_USER_EVT_VAD_TIMEOUT: {
        __send_ai_text_evt("ai_asr", NULL, NULL, 0, true);
    } break;
    case AI_USER_EVT_TEXT_STREAM_START: {
        AI_NOTIFY_TEXT_T *t = (AI_NOTIFY_TEXT_T *)event->data;
        sg_ai_acc[0] = '\0';
        if (t && t->data && t->datalen > 0) {
            size_t cpy = (t->datalen < sizeof(sg_ai_acc) - 1) ? t->datalen : (sizeof(sg_ai_acc) - 1);
            memcpy(sg_ai_acc, t->data, cpy);
            sg_ai_acc[cpy] = '\0';
        }
        __send_ai_text_evt("ai_reply", "start", t ? t->data : NULL, t ? t->datalen : 0, false);
    } break;
    case AI_USER_EVT_TEXT_STREAM_DATA: {
        AI_NOTIFY_TEXT_T *t = (AI_NOTIFY_TEXT_T *)event->data;
        if (t && t->data && t->datalen > 0) {
            size_t cur = strlen(sg_ai_acc);
            if (cur + 1 < sizeof(sg_ai_acc)) {
                size_t room = sizeof(sg_ai_acc) - 1 - cur;
                size_t cpy  = (t->datalen < room) ? t->datalen : room;
                memcpy(sg_ai_acc + cur, t->data, cpy);
                sg_ai_acc[cur + cpy] = '\0';
            }
            __send_ai_text_evt("ai_reply", "data", t->data, t->datalen, false);
        }
    } break;
    case AI_USER_EVT_TEXT_STREAM_STOP: {
        AI_NOTIFY_TEXT_T *t = (AI_NOTIFY_TEXT_T *)event->data;
        if (t && t->data && t->datalen > 0 && sg_ai_acc[0] == '\0') {
            size_t cpy = (t->datalen < sizeof(sg_ai_acc) - 1) ? t->datalen : (sizeof(sg_ai_acc) - 1);
            memcpy(sg_ai_acc, t->data, cpy);
            sg_ai_acc[cpy] = '\0';
        }
        if (sg_ai_acc[0] != '\0') {
            tuya_os_display_on_ai_text(false, sg_ai_acc);
        }
        __send_ai_text_evt("ai_reply", "stop", t ? t->data : NULL, t ? t->datalen : 0, false);
    } break;
    default:
        break;
    }
}

static void __wifi_scan_work(void *arg)
{
    (void)arg;
#if defined(ENABLE_WIFI) && (ENABLE_WIFI == 1)
    AP_IF_S *ap_ary = NULL;
    uint32_t num    = 0;
    if (tal_wifi_all_ap_scan(&ap_ary, &num) != OPRT_OK || ap_ary == NULL) {
        tuya_os_display_set_wifi_list(NULL, NULL, 0);
        return;
    }

    const char *ssids[12] = {0};
    int8_t      rssis[12] = {0};
    uint32_t    max_send  = (num > 12) ? 12 : num;

    cJSON *root = cJSON_CreateObject();
    cJSON *arr  = cJSON_CreateArray();

    for (uint32_t i = 0; i < max_send; i++) {
        ssids[i] = (const char *)ap_ary[i].ssid;
        rssis[i] = ap_ary[i].rssi;

        cJSON *item = cJSON_CreateObject();
        char bssid_str[20];
        snprintf(bssid_str, sizeof(bssid_str), "%02X:%02X:%02X:%02X:%02X:%02X",
                 ap_ary[i].bssid[0], ap_ary[i].bssid[1], ap_ary[i].bssid[2],
                 ap_ary[i].bssid[3], ap_ary[i].bssid[4], ap_ary[i].bssid[5]);
        cJSON_AddStringToObject(item, "ssid", (const char *)ap_ary[i].ssid);
        cJSON_AddNumberToObject(item, "rssi", ap_ary[i].rssi);
        cJSON_AddNumberToObject(item, "channel", ap_ary[i].channel);
        cJSON_AddStringToObject(item, "bssid", bssid_str);
        cJSON_AddItemToArray(arr, item);
    }

    tuya_os_display_set_wifi_list(ssids, rssis, max_send);
    tal_wifi_release_ap(ap_ary);

    if (tuya_os_ws_is_connected()) {
        cJSON_AddStringToObject(root, "type", "scan");
        cJSON_AddItemToObject(root, "aps", arr);
        char *s = cJSON_PrintUnformatted(root);
        if (s) {
            tuya_os_ws_send_text(s);
            cJSON_free(s);
        }
    } else {
        cJSON_Delete(arr);
    }
    cJSON_Delete(root);
#endif
}

static void __schedule_wifi_scan(void)
{
    tal_workq_schedule(WORKQ_SYSTEM, __wifi_scan_work, NULL);
}

static void __connect_and_persist_wifi(const char *ssid, const char *pass)
{
    if (!ssid || !ssid[0]) {
        return;
    }
#if defined(ENABLE_WIFI) && (ENABLE_WIFI == 1)
    tal_kv_set(KV_KEY_WIFI_SSID, (const uint8_t *)ssid, strlen(ssid));
    tal_kv_set(KV_KEY_WIFI_PASS, (const uint8_t *)(pass ? pass : ""), pass ? strlen(pass) : 0);

    netconn_wifi_info_t info = {0};
    snprintf(info.ssid, sizeof(info.ssid), "%s", ssid);
    if (pass) {
        snprintf(info.pswd, sizeof(info.pswd), "%s", pass);
    }
    OPERATE_RET rt = netmgr_conn_set(NETCONN_WIFI, NETCONN_CMD_SSID_PSWD, &info);
    PR_NOTICE("wifi connect (%s) -> rt=%d", info.ssid, rt);
#endif
}

static void __restore_wifi_from_kv(void)
{
#if defined(ENABLE_WIFI) && (ENABLE_WIFI == 1)
    uint8_t *sbuf = NULL, *pbuf = NULL;
    size_t   slen = 0, plen = 0;

    if (tal_kv_get(KV_KEY_WIFI_SSID, &sbuf, &slen) == OPRT_OK && sbuf && slen > 0) {
        netconn_wifi_info_t info = {0};
        size_t cp = (slen < WIFI_SSID_LEN) ? slen : WIFI_SSID_LEN;
        memcpy(info.ssid, sbuf, cp);
        tal_kv_free(sbuf);

        if (tal_kv_get(KV_KEY_WIFI_PASS, &pbuf, &plen) == OPRT_OK && pbuf) {
            size_t pcp = (plen < WIFI_PASSWD_LEN) ? plen : WIFI_PASSWD_LEN;
            memcpy(info.pswd, pbuf, pcp);
            tal_kv_free(pbuf);
        }
        PR_NOTICE("Auto-connecting saved Wi-Fi: %s", info.ssid);
        netmgr_conn_set(NETCONN_WIFI, NETCONN_CMD_SSID_PSWD, &info);
    }
#endif
}

static void __ui_set_bridge_url(const char *url)
{
    tuya_os_ws_set_url(url, TUYA_OS_DEFAULT_BRIDGE_PORT, false);
}

static void __send_ws_kv_json(const char *type, const char *k1, const char *v1,
                              const char *k2, const char *v2)
{
    if (!tuya_os_ws_is_connected()) {
        return;
    }
    cJSON *root = cJSON_CreateObject();
    if (!root) {
        return;
    }
    cJSON_AddStringToObject(root, "type", type);
    if (k1 && v1) {
        cJSON_AddStringToObject(root, k1, v1);
    }
    if (k2 && v2) {
        cJSON_AddStringToObject(root, k2, v2);
    }
    char *s = cJSON_PrintUnformatted(root);
    if (s) {
        tuya_os_ws_send_text(s);
        cJSON_free(s);
    }
    cJSON_Delete(root);
}

static void __ui_rf_scan(void)
{
    __schedule_wifi_scan();
#if defined(ENABLE_BLUETOOTH) && (ENABLE_BLUETOOTH == 1)
    __schedule_ble_scan();
#endif
}

static void __ui_browser_open(const char *url)
{
    if (!tuya_os_ws_is_connected()) {
        tuya_os_native_ui_show_toast("Connect Bridge for Web");
        return;
    }
    cJSON *root = cJSON_CreateObject();
    if (root) {
        cJSON_AddStringToObject(root, "type", "browser_open");
        cJSON_AddStringToObject(root, "url", url ? url : "https://www.google.com");
        cJSON_AddNumberToObject(root, "width", 390);
        cJSON_AddNumberToObject(root, "height", 585);
        char *s = cJSON_PrintUnformatted(root);
        if (s) {
            tuya_os_ws_send_text(s);
            cJSON_free(s);
        }
        cJSON_Delete(root);
    }
    tuya_os_display_set_browser_mode(true);
}

static void __ui_ai_wake(void)
{
    ai_mode_handle_key(TDL_BUTTON_PRESS_SINGLE_CLICK, NULL);
}

static void __ui_ai_stop(void)
{
    ai_audio_player_stop(AI_AUDIO_PLAYER_ALL);
    tuya_ai_agent_event(AI_EVENT_CHAT_BREAK, 0);
}

static void __inject_ai_text(const char *text);

static void __ui_ai_text(const char *prompt, bool use_cloud_groq)
{
    if (!prompt || !prompt[0]) {
        return;
    }
    if (!use_cloud_groq) {
        __inject_ai_text(prompt);
        return;
    }
    if (!tuya_os_ws_is_connected()) {
        tuya_os_display_on_ai_text(false, "Offline: connect Bridge or switch to Tuya AI.");
        return;
    }
    __send_ws_kv_json("groq_req", "prompt", prompt, NULL, NULL);
}

static void __ui_chime_req(const char *kind)
{
    __send_ws_kv_json("chime_req", "kind", kind ? kind : "timer", NULL, NULL);
}

static void __ui_news_req(void)
{
    __send_ws_kv_json("news_req", NULL, NULL, NULL, NULL);
}

static void __ui_setting_sync(const char *key, const char *val);

static void __ui_set_volume(int vol)
{
    __apply_audio_volume((uint8_t)vol, sg_muted, true);
    char buf[8];
    snprintf(buf, sizeof(buf), "%d", vol);
    __ui_setting_sync("volume", buf);
}

static void __ui_set_mute(bool muted)
{
    __apply_audio_volume(sg_vol, muted, true);
    __ui_setting_sync("muted", muted ? "true" : "false");
}

static void __ui_set_brightness(int pct)
{
    if (pct < 5) pct = 5;
    if (pct > 100) pct = 100;
    sg_brightness = (uint8_t)pct;
    tuya_os_display_set_brightness(sg_brightness);
    char buf[8];
    snprintf(buf, sizeof(buf), "%d", pct);
    __ui_setting_sync("brightness", buf);
}

static void __ui_set_led(bool on)
{
    sg_led_on = on;
    if (sg_led_hdl != NULL) {
        tdl_led_set_status(sg_led_hdl, on ? TDL_LED_ON : TDL_LED_OFF);
    }
    tuya_os_ws_set_led_state(on);
    __ui_setting_sync("ledOn", on ? "true" : "false");
}

static void __ui_setting_sync(const char *key, const char *val)
{
    __send_ws_kv_json("os_setting", "key", key, "value", val);
}

static void __inject_ai_text(const char *text)
{
    if (!text || !text[0]) {
        return;
    }
    if (!tuya_ai_agent_is_ready()) {
        PR_WARN("Tuya AI agent not ready yet");
        return;
    }
    tuya_ai_input_start(false);
    tuya_ai_text_input((BYTE_T *)text, strlen(text), strlen(text));
}

/* ---------------- Chunked RGB565 uploads (paint save + native screenshot) ---------------- */
#define UPLOAD_CHUNK_BYTES 3072

typedef struct {
    const char *type; /* "paint" or "shot" */
    uint16_t    w;
    uint16_t    h;
    uint32_t    chunks;
    uint32_t    len;
    uint8_t    *raw;
} __upload_job_t;

static void __upload_send_job(__upload_job_t *job)
{
    if (job == NULL) {
        return;
    }
    static const char hexd[] = "0123456789abcdef";
    char hdr[112];
    PR_NOTICE("upload: %s %ux%u chunks=%u len=%u", job->type,
              (unsigned)job->w, (unsigned)job->h, (unsigned)job->chunks, (unsigned)job->len);
    snprintf(hdr, sizeof(hdr), "{\"type\":\"%s_begin\",\"w\":%u,\"h\":%u,\"chunks\":%u}",
             job->type, (unsigned)job->w, (unsigned)job->h, (unsigned)job->chunks);
    tuya_os_ws_send_text(hdr);

    char *msg = (char *)tal_psram_malloc(2 * UPLOAD_CHUNK_BYTES + 112);
    if (msg != NULL) {
        for (uint32_t c = 0; c < job->chunks; c++) {
            if (!tuya_os_ws_is_connected()) {
                break;
            }
            uint32_t off = c * UPLOAD_CHUNK_BYTES;
            uint32_t n   = (job->len - off > UPLOAD_CHUNK_BYTES) ? UPLOAD_CHUNK_BYTES : (job->len - off);
            int      pos = snprintf(msg, 112, "{\"type\":\"%s_chunk\",\"seq\":%u,\"data\":\"",
                                    job->type, (unsigned)c);
            for (uint32_t i = 0; i < n; i++) {
                uint8_t b = job->raw[off + i];
                msg[pos++] = hexd[b >> 4];
                msg[pos++] = hexd[b & 0x0Fu];
            }
            msg[pos++] = '"';
            msg[pos++] = '}';
            msg[pos]   = '\0';
            tuya_os_ws_send_text(msg);
            tal_system_sleep(2);
        }
        if (tuya_os_ws_is_connected()) {
            char tail[48];
            snprintf(tail, sizeof(tail), "{\"type\":\"%s_end\"}", job->type);
            tuya_os_ws_send_text(tail);
        }
        tal_psram_free(msg);
    }
    tal_psram_free(job->raw);
    tal_psram_free(job);
}

static SEM_HANDLE       sg_upload_sem   = NULL;
static __upload_job_t  *sg_upload_job   = NULL;
static THREAD_HANDLE    sg_upload_thrd  = NULL;
static volatile bool    sg_shot_req     = false;

static void __upload_capture_and_send(void)
{
    uint16_t    *buf = NULL;
    uint16_t     w   = 0;
    uint16_t     h   = 0;
    OPERATE_RET  rt  = tuya_os_display_capture_rgb565(&buf, &w, &h);
    PR_NOTICE("screenshot: capture rt=%d w=%u h=%u buf=%p", rt, (unsigned)w, (unsigned)h, (void *)buf);
    if (rt != OPRT_OK || buf == NULL) {
        tuya_os_display_toast("Snapshot failed");
        return;
    }
    uint32_t len  = (uint32_t)w * (uint32_t)h * 2u;
    uint8_t *copy = (uint8_t *)tal_psram_malloc(len);
    if (copy == NULL) {
        tal_psram_free(buf);
        tuya_os_display_toast("PSRAM full");
        return;
    }
    memcpy(copy, buf, len);
    tal_psram_free(buf);

    __upload_job_t *job = (__upload_job_t *)tal_psram_malloc(sizeof(__upload_job_t));
    if (job == NULL) {
        tal_psram_free(copy);
        return;
    }
    job->type   = "shot";
    job->w      = w;
    job->h      = h;
    job->len    = len;
    job->chunks = (len + UPLOAD_CHUNK_BYTES - 1u) / UPLOAD_CHUNK_BYTES;
    job->raw    = copy;
    sg_upload_job = job;
    tal_semaphore_post(sg_upload_sem);
}

static void __upload_thread(void *arg)
{
    (void)arg;
    for (;;) {
        tal_semaphore_wait_forever(sg_upload_sem);
        if (sg_shot_req) {
            sg_shot_req = false;
            __upload_capture_and_send();
            continue;
        }
        __upload_job_t *job = sg_upload_job;
        sg_upload_job = NULL;
        if (job != NULL) {
            __upload_send_job(job);
        }
    }
}

static void __ui_upload_start(const char *type, const uint8_t *src, uint16_t w, uint16_t h)
{
    uint32_t len  = (uint32_t)w * (uint32_t)h * 2u;
    uint8_t *copy = (uint8_t *)tal_psram_malloc(len);
    if (copy == NULL) {
        PR_WARN("upload: psram alloc %u failed", (unsigned)len);
        tuya_os_display_toast("PSRAM full");
        return;
    }
    memcpy(copy, src, len);

    __upload_job_t *job = (__upload_job_t *)tal_psram_malloc(sizeof(__upload_job_t));
    if (job == NULL) {
        tal_psram_free(copy);
        return;
    }
    job->type   = type;
    job->w      = w;
    job->h      = h;
    job->len    = len;
    job->chunks = (len + UPLOAD_CHUNK_BYTES - 1u) / UPLOAD_CHUNK_BYTES;
    job->raw    = copy;
    if (sg_upload_job != NULL) {
        PR_WARN("upload: busy, dropping %s", type);
        tal_psram_free(job->raw);
        tal_psram_free(job);
        return;
    }
    sg_upload_job = job;
    tal_semaphore_post(sg_upload_sem);
}

static void __ui_paint_save(uint16_t w, uint16_t h, const uint16_t *rgb565)
{
    if (rgb565 == NULL || w == 0 || h == 0) {
        return;
    }
    if (!tuya_os_ws_is_connected()) {
        tuya_os_native_ui_show_toast("Connect Bridge to save");
        return;
    }
    __ui_upload_start("paint", (const uint8_t *)rgb565, w, h);
    tuya_os_native_ui_show_toast("Saving painting...");
}

static void __ui_screenshot(void)
{
    PR_NOTICE("screenshot: requested");
    if (!tuya_os_ws_is_connected()) {
        tuya_os_display_toast("Connect Bridge to capture");
        return;
    }
    sg_shot_req = true;
    tal_semaphore_post(sg_upload_sem);
}

/* ---------------- Periodic Native OS status refresh ---------------- */
static void __status_tick(TIMER_ID timer_id, void *arg)
{
    (void)timer_id;
    (void)arg;
    NW_IP_S  ip = {0};
    char     host[128];
    char     path[64];
    char     ws_url[200];
    uint16_t port    = 0;
    bool     use_tls = false;

    netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_IP, &ip);
    tuya_os_ws_get_target(host, sizeof(host), &port, &use_tls, path, sizeof(path));
    snprintf(ws_url, sizeof(ws_url), "%s://%s:%u%s", use_tls ? "wss" : "ws",
             host, (unsigned)port, path);
    tuya_os_display_set_status(ip.ip[0] ? ip.ip : "--", ws_url,
                               tuya_os_ws_is_connected() ? "Connected" : "Offline", NULL);
}

static void __on_bridge_cmd(const char *json_text)
{
    cJSON *root = cJSON_Parse(json_text);
    if (!root) {
        return;
    }

    cJSON *cmd_item = cJSON_GetObjectItem(root, "cmd");
    if (!cJSON_IsString(cmd_item)) {
        cJSON_Delete(root);
        return;
    }
    const char *cmd = cmd_item->valuestring;

    if (strcmp(cmd, "led") == 0) {
        cJSON *on    = cJSON_GetObjectItem(root, "on");
        bool   is_on = cJSON_IsTrue(on);
        sg_led_on    = is_on;
        if (sg_led_hdl != NULL) {
            tdl_led_set_status(sg_led_hdl, is_on ? TDL_LED_ON : TDL_LED_OFF);
        }
        tuya_os_ws_set_led_state(is_on);
        tuya_os_display_sync_hw(sg_vol, sg_muted, sg_brightness, sg_led_on);
    } else if (strcmp(cmd, "backlight") == 0) {
        cJSON *val = cJSON_GetObjectItem(root, "value");
        if (cJSON_IsNumber(val)) {
            int pct = val->valueint;
            pct = (pct < 5) ? 5 : (pct > 100 ? 100 : pct);
            sg_brightness = (uint8_t)pct;
            tuya_os_display_set_brightness(sg_brightness);
            tuya_os_display_sync_hw(sg_vol, sg_muted, sg_brightness, sg_led_on);
        }
    } else if (strcmp(cmd, "wifi_scan") == 0) {
        __schedule_wifi_scan();
#if defined(ENABLE_BLUETOOTH) && (ENABLE_BLUETOOTH == 1)
    } else if (strcmp(cmd, "ble_scan") == 0) {
        __schedule_ble_scan();
    } else if (strcmp(cmd, "rf_scan") == 0) {
        __schedule_wifi_scan();
        __schedule_ble_scan();
#endif
    } else if (strcmp(cmd, "wifi_connect") == 0) {
        cJSON *ssid = cJSON_GetObjectItem(root, "ssid");
        cJSON *pass = cJSON_GetObjectItem(root, "pass");
        if (cJSON_IsString(ssid)) {
            __connect_and_persist_wifi(ssid->valuestring, cJSON_IsString(pass) ? pass->valuestring : "");
        }
    } else if (strcmp(cmd, "bridge_set") == 0) {
        cJSON *url = cJSON_GetObjectItem(root, "url");
        if (cJSON_IsString(url)) {
            tuya_os_ws_set_url(url->valuestring, TUYA_OS_DEFAULT_BRIDGE_PORT, false);
            tuya_os_display_set_bridge_input(url->valuestring);
        }
    } else if (strcmp(cmd, "ai_wake") == 0) {
        ai_mode_handle_key(TDL_BUTTON_PRESS_SINGLE_CLICK, NULL);
    } else if (strcmp(cmd, "ai_stop") == 0) {
        ai_audio_player_stop(AI_AUDIO_PLAYER_ALL);
        tuya_ai_agent_event(AI_EVENT_CHAT_BREAK, 0);
    } else if (strcmp(cmd, "volume") == 0) {
        cJSON *val = cJSON_GetObjectItem(root, "value");
        if (cJSON_IsNumber(val)) {
            int v = val->valueint;
            v     = (v < 0) ? 0 : (v > 100 ? 100 : v);
            __apply_audio_volume((uint8_t)v, sg_muted, true);
            tuya_os_display_sync_hw(sg_vol, sg_muted, sg_brightness, sg_led_on);
        }
    } else if (strcmp(cmd, "mute") == 0) {
        cJSON *m = cJSON_GetObjectItem(root, "muted");
        __apply_audio_volume(sg_vol, cJSON_IsTrue(m), true);
        tuya_os_display_sync_hw(sg_vol, sg_muted, sg_brightness, sg_led_on);
    } else if (strcmp(cmd, "speaker_stop") == 0) {
        ai_audio_player_stop(AI_AUDIO_PLAYER_ALL);
    } else if (strcmp(cmd, "ping") == 0) {
        cJSON *ts = cJSON_GetObjectItem(root, "ts");
        char   pong[96];
        snprintf(pong, sizeof(pong), "{\"type\":\"pong\",\"ts\":%.0f}",
                 cJSON_IsNumber(ts) ? ts->valuedouble : 0.0);
        tuya_os_ws_send_text(pong);
    } else if (strcmp(cmd, "ai_text") == 0) {
        cJSON *txt = cJSON_GetObjectItem(root, "text");
        if (cJSON_IsString(txt)) {
            __inject_ai_text(txt->valuestring);
        }
    } else if (strcmp(cmd, "exit_browser") == 0) {
        tuya_os_display_set_browser_mode(false);
        tuya_os_display_open_app(TUYA_OS_APP_HOME);
    } else if (strcmp(cmd, "open_browser") == 0) {
        tuya_os_display_set_browser_mode(true);
    } else if (strcmp(cmd, "open_app") == 0) {
        cJSON *a = cJSON_GetObjectItem(root, "app");
        if (cJSON_IsNumber(a)) {
            tuya_os_display_open_app((tuya_os_app_id_t)a->valueint);
        }
    } else if (strcmp(cmd, "screenshot") == 0) {
        __ui_screenshot();
    } else if (strcmp(cmd, "groq_resp") == 0) {
        cJSON *txt = cJSON_GetObjectItem(root, "text");
        if (cJSON_IsString(txt)) {
            tuya_os_display_on_ai_text(false, txt->valuestring);
        }
    } else if (strcmp(cmd, "news_resp") == 0) {
        tuya_os_display_on_news(json_text);
    } else if (strcmp(cmd, "os_sync") == 0) {
        tuya_os_display_on_sync(json_text);
    }

    cJSON_Delete(root);
}

/* ---------------- Serial CLI Commands ---------------- */
static void __cli_wifi(int argc, char *argv[])
{
    if (argc < 2) {
        PR_NOTICE("Usage: wifi <ssid> [password]");
        return;
    }
    __connect_and_persist_wifi(argv[1], (argc >= 3) ? argv[2] : "");
}

static void __cli_bridge(int argc, char *argv[])
{
    char     host[128];
    char     path[64];
    uint16_t port    = 0;
    bool     use_tls = false;

    if (argc < 2) {
        tuya_os_ws_get_target(host, sizeof(host), &port, &use_tls, path, sizeof(path));
        PR_NOTICE("Bridge: %s://%s:%u%s (connected=%d)",
                  use_tls ? "wss" : "ws", host, (unsigned)port, path, tuya_os_ws_is_connected());
        return;
    }

    if (strstr(argv[1], "://") != NULL) {
        tuya_os_ws_set_url(argv[1], TUYA_OS_DEFAULT_BRIDGE_PORT, false);
    } else {
        uint16_t p   = (argc >= 3) ? (uint16_t)atoi(argv[2]) : TUYA_OS_DEFAULT_BRIDGE_PORT;
        bool     tls = (argc >= 4) ? (atoi(argv[3]) != 0) : (p == 443);
        tuya_os_ws_set_target(argv[1], p, tls, "/ws");
    }

    tuya_os_ws_get_target(host, sizeof(host), &port, &use_tls, path, sizeof(path));
    PR_NOTICE("Bridge target updated -> %s://%s:%u%s",
              use_tls ? "wss" : "ws", host, (unsigned)port, path);
}

static void __cli_ai_text(int argc, char *argv[])
{
    if (argc < 2) {
        PR_NOTICE("Usage: ai_text <message>");
        return;
    }
    __inject_ai_text(argv[1]);
}

static void __cli_status(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    NW_IP_S  ip = {0};
    char     host[128];
    char     path[64];
    uint16_t port    = 0;
    bool     use_tls = false;
    netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_IP, &ip);
    tuya_os_ws_get_target(host, sizeof(host), &port, &use_tls, path, sizeof(path));
    PR_NOTICE("IP: %s | Bridge: %s://%s:%u%s (ws=%d) | Heap: %u | PSRAM: %u",
              ip.ip[0] ? ip.ip : "none", use_tls ? "wss" : "ws",
              host, (unsigned)port, path,
              tuya_os_ws_is_connected(),
              (unsigned)tal_system_get_free_heap_size(),
              (unsigned)tal_psram_get_free_heap_size());
}

static const cli_cmd_t sg_cli_cmds[] = {
    {.name = "wifi",    .help = "Connect Wi-Fi: wifi <ssid> [pass]",   .func = __cli_wifi},
    {.name = "bridge",  .help = "Set bridge: bridge <url|ip> [port]",  .func = __cli_bridge},
    {.name = "ai_text", .help = "Send text to Tuya AI: ai_text <msg>", .func = __cli_ai_text},
    {.name = "status",  .help = "Show Tuya OS runtime status",         .func = __cli_status},
};

/* ---------------- Tuya IoT Callbacks ---------------- */
static void __user_event_cb(tuya_iot_client_t *client, tuya_event_msg_t *event)
{
    (void)client;
    if (!event) {
        return;
    }
    switch (event->id) {
    case TUYA_EVENT_MQTT_CONNECTED:
        PR_INFO("Tuya MQTT Connected");
        tuya_os_display_set_status(NULL, NULL, NULL, "CLOUD READY");
        break;
    case TUYA_EVENT_MQTT_DISCONNECT:
        PR_INFO("Tuya MQTT Disconnected");
        break;
    case TUYA_EVENT_RESET_COMPLETE:
        tal_system_reset();
        break;
    default:
        break;
    }
}

static bool __user_net_check(void)
{
    netmgr_status_e status = NETMGR_LINK_DOWN;
    netmgr_conn_get(NETCONN_AUTO, NETCONN_CMD_STATUS, &status);
    return status != NETMGR_LINK_DOWN;
}

void user_main(void)
{
    int ret = OPRT_OK;

    cJSON_InitHooks(&(cJSON_Hooks){.malloc_fn = tal_psram_malloc, .free_fn = tal_psram_free});
    tal_log_init(TAL_LOG_LEVEL_DEBUG, 1024, (TAL_LOG_OUTPUT_CB)tkl_log_output);

    PR_NOTICE("Tuya OS T5-AI booting (v%s, board=%s)", PROJECT_VERSION, PLATFORM_BOARD);

    tal_kv_init(&(tal_kv_cfg_t){
        .seed = "vmlkasdh93dlvlcy",
        .key  = "dflfuap134ddlduq",
    });
    tal_sw_timer_init();
    tal_workq_init();
    tal_time_service_init();
    tal_cli_init();
    tal_cli_cmd_register(sg_cli_cmds, sizeof(sg_cli_cmds) / sizeof(sg_cli_cmds[0]));
    tuya_authorize_init();

    if (OPRT_OK != tuya_authorize_read(&license)) {
        license.uuid    = TUYA_OPENSDK_UUID;
        license.authkey = TUYA_OPENSDK_AUTHKEY;
        PR_WARN("No burned Tuya license found; using tuya_config.h placeholders");
    }

    ret = tuya_iot_init(&ai_client, &(const tuya_iot_config_t){
                                        .software_ver  = PROJECT_VERSION,
                                        .productkey    = TUYA_PRODUCT_ID,
                                        .uuid          = license.uuid,
                                        .authkey       = license.authkey,
                                        .event_handler = __user_event_cb,
                                        .network_check = __user_net_check,
                                    });
    assert(ret == OPRT_OK);

#if defined(ENABLE_LIBLWIP) && (ENABLE_LIBLWIP == 1)
    TUYA_LwIP_Init();
#endif

    netmgr_type_e type = 0;
#if defined(ENABLE_WIFI) && (ENABLE_WIFI == 1)
    type |= NETCONN_WIFI;
#endif
    netmgr_init(type);
#if defined(ENABLE_WIFI) && (ENABLE_WIFI == 1)
    netmgr_conn_set(NETCONN_WIFI, NETCONN_CMD_NETCFG, &(netcfg_args_t){.type = NETCFG_TUYA_BLE | NETCFG_TUYA_WIFI_AP});
#endif

    board_register_hardware();

#if defined(LED_NAME)
    sg_led_hdl = tdl_led_find_dev(LED_NAME);
    if (sg_led_hdl != NULL) {
        tdl_led_open(sg_led_hdl);
        tdl_led_set_status(sg_led_hdl, TDL_LED_OFF);
    }
    tuya_os_ws_set_led_state(false);
#endif

    tuya_os_ui_cb_t ui_cb = {
        .on_wifi_scan    = __schedule_wifi_scan,
        .on_wifi_connect = __connect_and_persist_wifi,
        .on_bridge_set   = __ui_set_bridge_url,
        .native = {
            .on_wifi_scan      = __schedule_wifi_scan,
            .on_wifi_connect   = __connect_and_persist_wifi,
            .on_bridge_set     = __ui_set_bridge_url,
            .on_rf_scan        = __ui_rf_scan,
            .on_browser_open   = __ui_browser_open,
            .on_ai_wake        = __ui_ai_wake,
            .on_ai_stop        = __ui_ai_stop,
            .on_ai_text        = __ui_ai_text,
            .on_chime_req      = __ui_chime_req,
            .on_news_req       = __ui_news_req,
            .on_paint_save     = __ui_paint_save,
            .on_set_volume     = __ui_set_volume,
            .on_set_mute       = __ui_set_mute,
            .on_set_brightness = __ui_set_brightness,
            .on_set_led        = __ui_set_led,
            .on_setting_sync   = __ui_setting_sync,
        },
    };
    tuya_os_display_init(&ui_cb);
    tuya_hw_bridge_init(sg_led_hdl);
    tuya_os_ws_init(__on_bridge_cmd);

    char     bhost[128], bpath[64], burl[200];
    uint16_t bport = 0;
    bool     btls  = false;
    tuya_os_ws_get_target(bhost, sizeof(bhost), &bport, &btls, bpath, sizeof(bpath));
    snprintf(burl, sizeof(burl), "%s://%s:%u%s", btls ? "wss" : "ws", bhost, (unsigned)bport, bpath);
    tuya_os_display_set_bridge_input(burl);

    AI_CHAT_MODE_CFG_T ai_cfg = {
        .default_mode = AI_CHAT_MODE_WAKEUP,
        .default_vol  = 70,
        .evt_cb       = __ai_chat_event_cb,
    };
    if (ai_chat_init(&ai_cfg) != OPRT_OK) {
        PR_ERR("ai_chat_init failed");
    }

    uint8_t *vbuf = NULL;
    size_t   vlen = 0;
    if (tal_kv_get(KV_KEY_VOL, &vbuf, &vlen) == OPRT_OK && vbuf && vlen == 1) {
        sg_vol = (vbuf[0] > 100) ? 100 : vbuf[0];
        tal_kv_free(vbuf);
    }
    vbuf = NULL;
    vlen = 0;
    if (tal_kv_get(KV_KEY_MUTE, &vbuf, &vlen) == OPRT_OK && vbuf && vlen == 1) {
        sg_muted = (vbuf[0] != 0);
        tal_kv_free(vbuf);
    }
    __apply_audio_volume(sg_vol, sg_muted, false);
    tuya_os_display_sync_hw(sg_vol, sg_muted, sg_brightness, sg_led_on);
    tuya_os_ws_set_audio_cb(__on_ws_audio);

    TIMER_ID status_timer = NULL;
    if (tal_sw_timer_create(__status_tick, NULL, &status_timer) == OPRT_OK) {
        tal_sw_timer_start(status_timer, 2000, TAL_TIMER_CYCLE);
    }
    __status_tick(NULL, NULL);

    tal_semaphore_create_init(&sg_upload_sem, 0, 1);
    THREAD_CFG_T up_cfg = {
        .thrdname   = "tuya_upload",
        .priority   = THREAD_PRIO_2,
        .stackDepth = 12288,
        .psram_mode = 1,
    };
    tal_thread_create_and_start(&sg_upload_thrd, NULL, NULL, __upload_thread, NULL, &up_cfg);

#if defined(BUTTON_NAME)
    TDL_BUTTON_CFG_T usr_btn_cfg = {
        .long_start_valid_time     = 600,
        .long_keep_timer           = 0,
        .button_debounce_time      = 50,
        .button_repeat_valid_count = 2,
        .button_repeat_valid_time  = 320,
    };
    if (tdl_button_create(BUTTON_NAME, &usr_btn_cfg, &sg_usr_btn_hdl) == OPRT_OK && sg_usr_btn_hdl != NULL) {
        tdl_button_event_register(sg_usr_btn_hdl, TDL_BUTTON_PRESS_SINGLE_CLICK, __on_user_btn_event);
        tdl_button_event_register(sg_usr_btn_hdl, TDL_BUTTON_PRESS_DOUBLE_CLICK, __on_user_btn_event);
        tdl_button_event_register(sg_usr_btn_hdl, TDL_BUTTON_LONG_PRESS_START, __on_user_btn_event);
        PR_NOTICE("User button bound: click=rotate, double=home, hold=AI");
    }
#endif

    tuya_iot_start(&ai_client);
    __restore_wifi_from_kv();
    tkl_wifi_set_lp_mode(0, 0);

    for (;;) {
        tuya_iot_yield(&ai_client);
    }
}

static THREAD_HANDLE ty_app_thread = NULL;

static void __tuya_app_thread(void *arg)
{
    (void)arg;
    user_main();
    tal_thread_delete(ty_app_thread);
    ty_app_thread = NULL;
}

void tuya_app_main(void)
{
    THREAD_CFG_T thrd_param = {
        .stackDepth = 4096,
        .priority   = 4,
        .thrdname   = "tuya_app_main",
        .psram_mode = 0,
    };
    tal_thread_create_and_start(&ty_app_thread, NULL, NULL, __tuya_app_thread, NULL, &thrd_param);
}
