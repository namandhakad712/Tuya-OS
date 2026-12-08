/**
 * @file tuya_os_native_priv.h
 * @brief Shared state, design tokens and widget helpers for Tuya Home OS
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
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OS_MAX_WIFI_AP   16
#define OS_MAX_SHORTCUTS 8
#define OS_MAX_NEWS      10
#define OS_MAX_NOTES     6

typedef struct {
    char   ssid[36];
    int8_t rssi;
} os_wifi_ap_t;

typedef struct {
    char title[24];
    char url[128];
} os_shortcut_t;

typedef struct {
    char title[48];
    char url[128];
    char meta[24];
} os_news_t;

typedef struct {
    char title[32];
    char body[220];
} os_note_t;

typedef struct {
    bool     dark;
    uint8_t  accent;      /* 0 cobalt, 1 coral, 2 emerald, 3 ochre */
    bool     time_24h;
    int32_t  tz_sec;
    uint8_t  font_scale;  /* 0 std, 1 large, 2 xl */
    int      volume;
    bool     muted;
    int      brightness;
    bool     led_on;
    bool     sound;
    bool     pcb_on[4];
    uint8_t  pcb_pattern; /* 0 solid, 1 blink, 2 chase */
    uint8_t  pcb_pwm;
    uint8_t  room_pct;
    uint8_t  room_kelvin; /* 0 candle, 1 warm, 2 day, 3 crisp */
    uint8_t  lock_clock;  /* 0 serif, 1 mono, 2 bold */
    uint8_t  lock_bg;     /* 0 wave, 1 thermal, 2 globe, 3 flora, 4 paint */

    /* Palette (filled by os_theme_refresh) */
    uint32_t c_bg, c_surface, c_subtle, c_hairline, c_ink, c_secondary, c_muted;
    uint32_t c_accent, c_accent_soft, c_peri, c_coral, c_emerald, c_ochre;
    uint32_t c_jet, c_jet_fg, c_pcb;
} os_theme_t;

typedef struct {
    lv_obj_t *root;
    lv_obj_t *stage;
    lv_obj_t *chrome;
    lv_obj_t *island;
    lv_obj_t *lbl_clock;
    lv_obj_t *lbl_island;
    lv_obj_t *gesture;

    lv_obj_t *pages[TUYA_OS_APP_COUNT];
    tuya_os_app_id_t active;
    tuya_os_app_id_t last_app;

    /* Keyboard overlay */
    lv_obj_t *kb_wrap;
    lv_obj_t *kb_ta;
    lv_obj_t *kb;
    lv_obj_t *kb_title;
    void (*kb_cb)(const char *text, void *ud);
    void *kb_ud;

    /* Live data */
    char wifi_ip[24];
    char bridge_url[160];
    char ws_state[32];
    char ai_state[32];
    os_wifi_ap_t aps[OS_MAX_WIFI_AP];
    uint32_t ap_cnt;
    tuya_os_ble_dev_t ble[TUYA_OS_BLE_MAX_DEVS];
    uint32_t ble_cnt;
    os_shortcut_t shortcuts[OS_MAX_SHORTCUTS];
    uint32_t shortcut_cnt;
    os_news_t news[OS_MAX_NEWS];
    uint32_t news_cnt;
    os_note_t notes[OS_MAX_NOTES];
    uint32_t note_cnt;

    /* Lock wallpaper from Paint (PSRAM, 320x480 RGB565) */
    uint16_t *lock_paint;

    /* Running timer mirrored to island / lock */
    bool timer_run;
    int32_t timer_left;

    char toast_msg[48];
    uint32_t toast_ticks;

    os_theme_t th;
    tuya_os_native_cb_t cb;
} os_ctx_t;

extern os_ctx_t g_os;

/* ---- Tokens & typography ---- */
void            os_theme_refresh(void);
const lv_font_t *F_micro(void);
const lv_font_t *F_body(void);
const lv_font_t *F_title(void);
const lv_font_t *F_display(void);
const lv_font_t *F_hero(void);
int32_t         ui_btn_h(int32_t base);

/* ---- Widget factories ---- */
void      ui_card(lv_obj_t *o);
void      ui_subtle(lv_obj_t *o);
void      ui_jet(lv_obj_t *o);
void      ui_ghost(lv_obj_t *o);
void      ui_press(lv_obj_t *o);
lv_obj_t *ui_label(lv_obj_t *parent, const char *txt, const lv_font_t *font, uint32_t color);
lv_obj_t *ui_btn_jet(lv_obj_t *parent, const char *txt);
lv_obj_t *ui_btn_ghost(lv_obj_t *parent, const char *txt);
lv_obj_t *ui_bracket(lv_obj_t *parent, const char *txt, lv_event_cb_t cb);
lv_obj_t *ui_switch(lv_obj_t *parent, bool on, lv_event_cb_t cb);
lv_obj_t *ui_slider(lv_obj_t *parent, int32_t min, int32_t max, int32_t val);
lv_obj_t *ui_seg_pill(lv_obj_t *parent, const char *txt, bool active);
lv_obj_t *ui_card_title(lv_obj_t *parent, const char *txt);

/* ---- Canvas engines ---- */
lv_obj_t *ui_canvas(lv_obj_t *parent, int32_t w, int32_t h);
void      ui_canvas_free_all(void);
void cv_wave(lv_obj_t *canvas, uint32_t t);
void cv_thermal(lv_obj_t *canvas, uint32_t t);
void cv_globe(lv_obj_t *canvas, uint32_t t);
void cv_curtain(lv_obj_t *canvas, uint8_t pct, uint8_t kelvin);
void cv_energy(lv_obj_t *canvas, uint32_t t);
void cv_analog(lv_obj_t *canvas, int h, int m, int s);
void cv_fill(lv_obj_t *canvas, uint32_t color);

/* ---- App builders (apps_a.c / apps_b.c) ---- */
void  apps_build_a(void);
void  apps_build_b(void);
void  apps_tick_a(void);
void  apps_tick_b(void);
void  apps_anim_a(void);
void  apps_anim_b(void);
void  apps_enter_a(tuya_os_app_id_t id);
void  apps_enter_b(tuya_os_app_id_t id);
void  apps_sync_a(void);
void  apps_sync_b(void);
void  apps_wifi_a(void);
void  apps_ble_a(void);
void  apps_news_refresh(void);
void  apps_ai_reply(const char *text);

void                    app_build_all(void);
void                    app_tick_1s(void);
void                    app_tick_anim(void);
void                    app_on_enter(tuya_os_app_id_t id);
void                    app_on_sync(void);
lv_obj_t               *app_shell(tuya_os_app_id_t id, const char *title,
                                  const char *right_txt, lv_event_cb_t right_cb);
void                    app_open_kbd(const char *title, const char *initial, bool password,
                                     void (*cb)(const char *text, void *ud), void *ud);
void                    app_on_wifi(void);
void                    app_on_ble(void);

/* ---- Misc ---- */
void os_get_local_tm(POSIX_TM_S *out);
void os_format_clock(char *buf, size_t len, const POSIX_TM_S *tm, bool secs);
void os_toast(const char *msg);
void os_rebuild(void);
void os_defer(void (*fn)(void));

#ifdef __cplusplus
}
#endif

#endif /* __TUYA_OS_NATIVE_PRIV_H__ */
