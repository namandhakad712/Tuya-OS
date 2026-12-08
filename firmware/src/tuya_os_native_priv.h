/**
 * @file tuya_os_native_priv.h
 * @brief Internal shared state, theme palette, typography, and widgets for Native LVGL OS
 */

#ifndef __TUYA_OS_NATIVE_PRIV_H__
#define __TUYA_OS_NATIVE_PRIV_H__

#include "tuya_os_native_ui.h"
#include "tal_api.h"
#include "tal_memory.h"
#include "tal_time_service.h"
#include "tal_kv.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TUYA_OS_MAX_WIFI_AP   14
#define TUYA_OS_MAX_SHORTCUTS 8
#define TUYA_OS_MAX_NEWS      10

typedef struct {
    char ssid[36];
    int8_t rssi;
} native_wifi_ap_t;

typedef struct {
    char title[24];
    char url[128];
} native_shortcut_t;

typedef struct {
    bool dark_theme;
    bool time_24h;
    int32_t tz_sec;
    bool tz_synced;
    uint8_t font_scale;   /* 0=Std, 1=Large, 2=XL */
    uint8_t btn_scale;    /* 0=Std, 1=Large, 2=XL */
    int volume;
    bool muted;
    int brightness;
    bool led_on;
    bool sound_fx;
    bool auto_speak_ai;

    /* Palette colors updated by tuya_os_priv_theme() */
    uint32_t c_bg;
    uint32_t c_surface;
    uint32_t c_surface2;
    uint32_t c_border;
    uint32_t c_text;
    uint32_t c_muted;
    uint32_t c_accent;
    uint32_t c_green;
    uint32_t c_amber;
    uint32_t c_red;
    uint32_t c_purple;
} native_os_prefs_t;

typedef void (*native_kb_done_cb_t)(const char *text, void *user_data);

typedef struct {
    lv_obj_t *root;
    lv_obj_t *topbar;
    lv_obj_t *lbl_top_time;
    lv_obj_t *pill_status;
    lv_obj_t *lbl_pill;
    lv_obj_t *lbl_top_net;
    lv_obj_t *app_stage;      /* Full-area below topbar (320 x 452) */

    /* Active app pages */
    lv_obj_t *pages[12];
    tuya_os_app_id_t active_app;

    /* Shared keyboard overlay */
    lv_obj_t *kb_wrap;
    lv_obj_t *kb_ta;
    lv_obj_t *kb;
    lv_obj_t *kb_title;
    native_kb_done_cb_t kb_cb;
    void *kb_user;

    /* Live network / device data */
    char wifi_ip[24];
    char bridge_url[160];
    char ws_state[32];
    char ai_state[32];

    native_wifi_ap_t wifi_aps[TUYA_OS_MAX_WIFI_AP];
    uint32_t wifi_cnt;

    tuya_os_ble_dev_t ble_devs[TUYA_OS_BLE_MAX_DEVS];
    uint32_t ble_cnt;

    native_shortcut_t shortcuts[TUYA_OS_MAX_SHORTCUTS];
    uint32_t shortcut_cnt;

    /* Background timer badge synced across OS */
    bool bg_timer_running;
    int32_t bg_timer_left_sec;
    char toast_msg[48];
    uint32_t toast_ticks;

    native_os_prefs_t prefs;
    tuya_os_native_cb_t cb;
} native_os_ctx_t;

extern native_os_ctx_t g_native_os;

/* Font helpers respecting font_scale */
const lv_font_t *native_font_sm(void);
const lv_font_t *native_font_md(void);
const lv_font_t *native_font_lg(void);
const lv_font_t *native_font_xl(void);
int32_t native_btn_h(int32_t base_h);

/* Theme / Time / Toast / Nav helpers in tuya_os_native_ui.c */
void native_theme_refresh_colors(void);
void native_get_local_tm(POSIX_TM_S *out_tm);
void native_format_clock(char *buf, size_t len, const POSIX_TM_S *tm, bool with_sec);
lv_obj_t *native_create_app_shell(tuya_os_app_id_t id, const char *title,
                                  const char *right_txt, lv_event_cb_t right_cb);
void native_open_kbd(const char *title, const char *initial, bool password,
                     native_kb_done_cb_t cb, void *user_data);
void native_rebuild_current_theme(void);

/* Built-in app builders & hooks in tuya_os_native_apps.c */
void native_apps_build_all(void);
void native_apps_tick_1s(void);
void native_apps_tick_anim(void);
void native_apps_on_enter(tuya_os_app_id_t id);
void native_apps_on_wifi_updated(void);
void native_apps_on_ble_updated(void);
void native_apps_on_ai_text(bool is_user, const char *text);
void native_apps_on_ai_state(const char *ai_state);
void native_apps_on_news(const char *json_payload);

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_NATIVE_PRIV_H__ */
