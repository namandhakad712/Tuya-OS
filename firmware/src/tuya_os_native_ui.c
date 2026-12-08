/**
 * @file tuya_os_native_ui.c
 * @brief Core Native LVGL v9 Phone OS Shell (Home, Dock, Settings, Setup, Browser Launcher)
 */

#include "tuya_os_native_priv.h"

native_os_ctx_t g_native_os;

/* Dynamic UI handles updated on tick/events */
static lv_obj_t *sg_tileview = NULL;
static lv_obj_t *sg_tile0 = NULL;
static lv_obj_t *sg_tile1 = NULL;
static lv_obj_t *sg_dot0 = NULL;
static lv_obj_t *sg_dot1 = NULL;
static lv_obj_t *sg_lbl_hero_time = NULL;
static lv_obj_t *sg_lbl_hero_date = NULL;
static lv_obj_t *sg_lbl_hero_sub = NULL;
static lv_obj_t *sg_hero_secbar = NULL;
static lv_obj_t *sg_lbl_led_badge = NULL;
static lv_obj_t *sg_shortcuts_row = NULL;

/* Settings handles */
static lv_obj_t *sg_sw_dark = NULL;
static lv_obj_t *sg_sw_24h = NULL;
static lv_obj_t *sg_sw_mute = NULL;
static lv_obj_t *sg_sw_sfx = NULL;
static lv_obj_t *sg_sw_autospeak = NULL;
static lv_obj_t *sg_sw_led = NULL;
static lv_obj_t *sg_sld_vol = NULL;
static lv_obj_t *sg_lbl_vol = NULL;
static lv_obj_t *sg_sld_bri = NULL;
static lv_obj_t *sg_lbl_bri = NULL;
static lv_obj_t *sg_lbl_devinfo = NULL;

/* Setup handles */
static lv_obj_t *sg_ta_bridge = NULL;
static lv_obj_t *sg_setup_wifi_list = NULL;
static lv_obj_t *sg_lbl_setup_net = NULL;

/* Browser Launcher handles */
static lv_obj_t *sg_browser_quick_list = NULL;

static lv_timer_t *sg_timer_1s = NULL;
static lv_timer_t *sg_timer_anim = NULL;
static uint32_t sg_last_clock_sec = 0xFFFFFFFFu;
static char sg_pending_ssid[36];

static void __build_home_page(void);
static void __build_settings_page(void);
static void __build_setup_page(void);
static void __build_browser_launcher_page(void);
static void __refresh_shortcuts_ui(void);
static void __refresh_browser_shortcuts(void);
static void __update_clocks(bool force);

const lv_font_t *native_font_sm(void)
{
    switch (g_native_os.prefs.font_scale) {
    case 2:  return &lv_font_montserrat_16;
    case 1:  return &lv_font_montserrat_14;
    default: return &lv_font_montserrat_12;
    }
}

const lv_font_t *native_font_md(void)
{
    switch (g_native_os.prefs.font_scale) {
    case 2:  return &lv_font_montserrat_18;
    case 1:  return &lv_font_montserrat_16;
    default: return &lv_font_montserrat_14;
    }
}

const lv_font_t *native_font_lg(void)
{
    switch (g_native_os.prefs.font_scale) {
    case 2:  return &lv_font_montserrat_24;
    case 1:  return &lv_font_montserrat_20;
    default: return &lv_font_montserrat_18;
    }
}

const lv_font_t *native_font_xl(void)
{
    switch (g_native_os.prefs.font_scale) {
    case 2:  return &lv_font_montserrat_36;
    case 1:  return &lv_font_montserrat_32;
    default: return &lv_font_montserrat_28;
    }
}

int32_t native_btn_h(int32_t base_h)
{
    if (g_native_os.prefs.btn_scale == 2) {
        return base_h + 12;
    }
    if (g_native_os.prefs.btn_scale == 1) {
        return base_h + 6;
    }
    return base_h;
}

void native_theme_refresh_colors(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    if (p->dark_theme) {
        p->c_bg       = 0x07080C;
        p->c_surface  = 0x11141C;
        p->c_surface2 = 0x1A1F2B;
        p->c_border   = 0x263043;
        p->c_text     = 0xF4F6FB;
        p->c_muted    = 0x8B93A7;
        p->c_accent   = 0x6F8DFF;
        p->c_green    = 0x34D399;
        p->c_amber    = 0xFBBF24;
        p->c_red      = 0xFB7185;
        p->c_purple   = 0xA78BFA;
    } else {
        p->c_bg       = 0xF4F6FB;
        p->c_surface  = 0xFFFFFF;
        p->c_surface2 = 0xEAEFF7;
        p->c_border   = 0xD7DEEA;
        p->c_text     = 0x0F1420;
        p->c_muted    = 0x5C667A;
        p->c_accent   = 0x3B6CF6;
        p->c_green    = 0x059669;
        p->c_amber    = 0xB45309;
        p->c_red      = 0xE11D48;
        p->c_purple   = 0x7C3AED;
    }
}

/* ---------------- Motion helpers ---------------- */
static void __anim_scale_exec(void *obj, int32_t v)
{
    lv_obj_set_style_transform_scale_x((lv_obj_t *)obj, v, 0);
    lv_obj_set_style_transform_scale_y((lv_obj_t *)obj, v, 0);
}

static void __anim_opa_exec(void *obj, int32_t v)
{
    lv_obj_set_style_opa((lv_obj_t *)obj, (lv_opa_t)v, 0);
}

static void __press_anim(lv_obj_t *obj, int32_t from, int32_t to, uint32_t ms)
{
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, __anim_scale_exec);
    lv_anim_set_values(&a, from, to);
    lv_anim_set_time(&a, ms);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);
}

static void __on_card_pressed(lv_event_t *e)
{
    __press_anim(lv_event_get_current_target(e), 256, 236, 90);
}

static void __on_card_released(lv_event_t *e)
{
    __press_anim(lv_event_get_current_target(e), 236, 256, 150);
}

static void __fade_in(lv_obj_t *obj, uint32_t ms)
{
    lv_obj_set_style_opa(obj, LV_OPA_TRANSP, 0);
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, __anim_opa_exec);
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_time(&a, ms);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);
}

static uint8_t __calc_wday(int y, int m, int d)
{
    /* Sakamoto's algorithm: m in 1..12, returns 0=Sun..6=Sat */
    static const int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    if (m < 3) {
        y -= 1;
    }
    return (uint8_t)((y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7);
}

static void __epoch_to_tm(int64_t sec, POSIX_TM_S *out)
{
    if (sec < 0) {
        sec = 0;
    }
    int64_t days = sec / 86400;
    int64_t rem  = sec % 86400;
    out->tm_hour = (int)(rem / 3600);
    rem %= 3600;
    out->tm_min  = (int)(rem / 60);
    out->tm_sec  = (int)(rem % 60);

    /* Civil from days algorithm (1970-01-01 = day 0) */
    int64_t z = days + 719468;
    int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    uint32_t doe = (uint32_t)(z - era * 146097);
    uint32_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int64_t y = (int64_t)yoe + era * 400;
    uint32_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    uint32_t mp = (5 * doy + 2) / 153;
    uint32_t d = doy - (153 * mp + 2) / 5 + 1;
    uint32_t m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2);

    out->tm_year = (int)(y - 1900);
    out->tm_mon  = (int)(m - 1);
    out->tm_mday = (int)d;
    out->tm_wday = __calc_wday((int)y, (int)m, (int)d);
}

void native_get_local_tm(POSIX_TM_S *out_tm)
{
    if (!out_tm) {
        return;
    }
    TIME_T now_utc = tal_time_get_posix();
    if (now_utc < 1700000000) {
        /* Fallback monotonic uptime clock starting at 12:00:00 if NTP/bridge not synced yet */
        uint32_t up = (uint32_t)(tal_system_get_millisecond() / 1000u);
        __epoch_to_tm(1733659200ll + (int64_t)up + g_native_os.prefs.tz_sec, out_tm);
        return;
    }
    __epoch_to_tm((int64_t)now_utc + (int64_t)g_native_os.prefs.tz_sec, out_tm);
}

void native_format_clock(char *buf, size_t len, const POSIX_TM_S *tm, bool with_sec)
{
    int h = tm->tm_hour;
    if (g_native_os.prefs.time_24h) {
        if (with_sec) {
            snprintf(buf, len, "%02d:%02d:%02d", h, tm->tm_min, tm->tm_sec);
        } else {
            snprintf(buf, len, "%02d:%02d", h, tm->tm_min);
        }
    } else {
        const char *ampm = (h >= 12) ? "PM" : "AM";
        int h12 = h % 12;
        if (h12 == 0) {
            h12 = 12;
        }
        if (with_sec) {
            snprintf(buf, len, "%d:%02d:%02d %s", h12, tm->tm_min, tm->tm_sec, ampm);
        } else {
            snprintf(buf, len, "%d:%02d %s", h12, tm->tm_min, ampm);
        }
    }
}

static void __on_back_home_btn(lv_event_t *e)
{
    LV_UNUSED(e);
    tuya_os_native_ui_open_app(TUYA_OS_APP_HOME);
}

lv_obj_t *native_create_app_shell(tuya_os_app_id_t id, const char *title,
                                  const char *right_txt, lv_event_cb_t right_cb)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    if (g_native_os.pages[id]) {
        lv_obj_del(g_native_os.pages[id]);
    }
    lv_obj_t *page = lv_obj_create(g_native_os.app_stage);
    lv_obj_remove_style_all(page);
    lv_obj_set_size(page, 320, 452);
    lv_obj_set_pos(page, 0, 0);
    lv_obj_set_style_bg_color(page, lv_color_hex(p->c_bg), 0);
    lv_obj_set_style_bg_opa(page, LV_OPA_COVER, 0);
    lv_obj_add_flag(page, LV_OBJ_FLAG_HIDDEN);
    g_native_os.pages[id] = page;

    /* Top Header */
    lv_obj_t *hdr = lv_obj_create(page);
    lv_obj_remove_style_all(hdr);
    lv_obj_set_size(hdr, 320, 48);
    lv_obj_set_pos(hdr, 0, 0);
    lv_obj_set_style_bg_color(hdr, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_bg_opa(hdr, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(hdr, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(hdr, 1, 0);
    lv_obj_set_style_border_side(hdr, LV_BORDER_SIDE_BOTTOM, 0);

    lv_obj_t *btn_back = lv_button_create(hdr);
    lv_obj_set_size(btn_back, 36, 36);
    lv_obj_align(btn_back, LV_ALIGN_LEFT_MID, 8, 0);
    lv_obj_set_style_bg_color(btn_back, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_radius(btn_back, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_shadow_width(btn_back, 0, 0);
    lv_obj_add_event_cb(btn_back, __on_back_home_btn, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(btn_back, __on_card_pressed, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(btn_back, __on_card_released, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(btn_back, __on_card_released, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_t *lbl_bk = lv_label_create(btn_back);
    lv_label_set_text(lbl_bk, LV_SYMBOL_LEFT);
    lv_obj_set_style_text_color(lbl_bk, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(lbl_bk, &lv_font_montserrat_18, 0);
    lv_obj_center(lbl_bk);

    lv_obj_t *lbl_ttl = lv_label_create(hdr);
    lv_label_set_text(lbl_ttl, title);
    lv_obj_set_style_text_color(lbl_ttl, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(lbl_ttl, native_font_lg(), 0);
    lv_obj_align(lbl_ttl, LV_ALIGN_LEFT_MID, 56, 0);

    if (right_txt && right_cb) {
        lv_obj_t *btn_r = lv_button_create(hdr);
        lv_obj_set_size(btn_r, 78, 34);
        lv_obj_align(btn_r, LV_ALIGN_RIGHT_MID, -8, 0);
        lv_obj_set_style_bg_color(btn_r, lv_color_hex(p->c_accent), 0);
        lv_obj_set_style_bg_grad_color(btn_r, lv_color_hex(p->c_purple), 0);
        lv_obj_set_style_bg_grad_dir(btn_r, LV_GRAD_DIR_HOR, 0);
        lv_obj_set_style_radius(btn_r, 12, 0);
        lv_obj_set_style_shadow_width(btn_r, 0, 0);
        lv_obj_add_event_cb(btn_r, right_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(btn_r, __on_card_pressed, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(btn_r, __on_card_released, LV_EVENT_RELEASED, NULL);
        lv_obj_add_event_cb(btn_r, __on_card_released, LV_EVENT_PRESS_LOST, NULL);
        lv_obj_t *lbl_r = lv_label_create(btn_r);
        lv_label_set_text(lbl_r, right_txt);
        lv_obj_set_style_text_color(lbl_r, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(lbl_r, native_font_sm(), 0);
        lv_obj_center(lbl_r);
    }

    lv_obj_t *body = lv_obj_create(page);
    lv_obj_remove_style_all(body);
    lv_obj_set_size(body, 320, 404);
    lv_obj_set_pos(body, 0, 48);
    lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_AUTO);
    return body;
}

/* ==================== Shared On-Screen Keyboard Overlay ==================== */
static void __kb_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY) {
        const char *txt = lv_textarea_get_text(g_native_os.kb_ta);
        char copy[192];
        snprintf(copy, sizeof(copy), "%s", txt ? txt : "");
        native_kb_done_cb_t cb = g_native_os.kb_cb;
        void *ud = g_native_os.kb_user;
        lv_obj_add_flag(g_native_os.kb_wrap, LV_OBJ_FLAG_HIDDEN);
        g_native_os.kb_cb = NULL;
        if (cb) {
            cb(copy, ud);
        }
    } else if (code == LV_EVENT_CANCEL) {
        lv_obj_add_flag(g_native_os.kb_wrap, LV_OBJ_FLAG_HIDDEN);
        g_native_os.kb_cb = NULL;
    }
}

void native_open_kbd(const char *title, const char *initial, bool password,
                     native_kb_done_cb_t cb, void *user_data)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    if (!g_native_os.kb_wrap) {
        lv_obj_t *wrap = lv_obj_create(g_native_os.root);
        lv_obj_remove_style_all(wrap);
        lv_obj_set_size(wrap, 320, 480);
        lv_obj_set_pos(wrap, 0, 0);
        lv_obj_set_style_bg_color(wrap, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(wrap, LV_OPA_80, 0);

        lv_obj_t *card = lv_obj_create(wrap);
        lv_obj_set_size(card, 304, 130);
        lv_obj_align(card, LV_ALIGN_TOP_MID, 0, 48);
        lv_obj_set_style_bg_color(card, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_border_color(card, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(card, 1, 0);
        lv_obj_set_style_radius(card, 14, 0);
        lv_obj_set_style_pad_all(card, 12, 0);

        lv_obj_t *lbl = lv_label_create(card);
        lv_label_set_text(lbl, "Enter Text");
        lv_obj_set_style_text_color(lbl, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(lbl, native_font_md(), 0);
        lv_obj_align(lbl, LV_ALIGN_TOP_LEFT, 0, 0);
        g_native_os.kb_title = lbl;

        lv_obj_t *ta = lv_textarea_create(card);
        lv_obj_set_size(ta, 276, 46);
        lv_obj_align(ta, LV_ALIGN_TOP_LEFT, 0, 30);
        lv_textarea_set_one_line(ta, true);
        lv_obj_set_style_bg_color(ta, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_text_color(ta, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_border_color(ta, lv_color_hex(p->c_accent), 0);
        lv_obj_set_style_border_width(ta, 1, 0);
        g_native_os.kb_ta = ta;

        lv_obj_t *hint = lv_label_create(card);
        lv_label_set_text(hint, "Tap " LV_SYMBOL_OK " to submit, " LV_SYMBOL_CLOSE " to cancel");
        lv_obj_set_style_text_color(hint, lv_color_hex(p->c_muted), 0);
        lv_obj_set_style_text_font(hint, native_font_sm(), 0);
        lv_obj_align(hint, LV_ALIGN_BOTTOM_LEFT, 0, 0);

        lv_obj_t *kb = lv_keyboard_create(wrap);
        lv_obj_set_size(kb, 320, 230);
        lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_add_event_cb(kb, __kb_event_cb, LV_EVENT_ALL, NULL);
        g_native_os.kb = kb;
        g_native_os.kb_wrap = wrap;
    }

    lv_label_set_text(g_native_os.kb_title, title ? title : "Input");
    lv_textarea_set_password_mode(g_native_os.kb_ta, password);
    lv_textarea_set_text(g_native_os.kb_ta, initial ? initial : "");
    g_native_os.kb_cb = cb;
    g_native_os.kb_user = user_data;
    lv_obj_clear_flag(g_native_os.kb_wrap, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(g_native_os.kb_wrap);
}

/* ==================== Home Tileview + Dock ==================== */
typedef struct {
    const char *label;
    const char *glyph;
    uint32_t    color;
    tuya_os_app_id_t app;
    bool        is_led_btn;
} home_tile_item_t;

static const home_tile_item_t sg_page0_apps[6] = {
    { "Timer",    LV_SYMBOL_BELL,      0xF59E0B, TUYA_OS_APP_TIMER,            false },
    { "Calendar", LV_SYMBOL_LIST,      0xF43F5E, TUYA_OS_APP_CALENDAR,         false },
    { "Browser",  LV_SYMBOL_WIFI,      0x4F8CFF, TUYA_OS_APP_BROWSER_LAUNCHER, false },
    { "RF Radar", LV_SYMBOL_BLUETOOTH, 0x10B981, TUYA_OS_APP_RF_RADAR,         false },
    { "Orb AI",   LV_SYMBOL_AUDIO,     0x8B5CF6, TUYA_OS_APP_ORB_AI,           false },
    { "Paint",    LV_SYMBOL_EDIT,      0x06B6D4, TUYA_OS_APP_PAINT,            false },
};

static const home_tile_item_t sg_page1_apps[6] = {
    { "Calc",     LV_SYMBOL_PLUS,      0x64748B, TUYA_OS_APP_CALC,     false },
    { "Notes",    LV_SYMBOL_FILE,      0xEAB308, TUYA_OS_APP_NOTES,    false },
    { "News",     LV_SYMBOL_IMAGE,     0xEC4899, TUYA_OS_APP_NEWS,     false },
    { "Setup",    LV_SYMBOL_SHUFFLE,   0x3B82F6, TUYA_OS_APP_SETUP,    false },
    { "Settings", LV_SYMBOL_SETTINGS,  0x6366F1, TUYA_OS_APP_SETTINGS, false },
    { "LED",      LV_SYMBOL_POWER,     0x22C55E, TUYA_OS_APP_HOME,     true  },
};

static void __on_app_card_click(lv_event_t *e)
{
    const home_tile_item_t *item = (const home_tile_item_t *)lv_event_get_user_data(e);
    if (!item) {
        return;
    }
    if (item->is_led_btn) {
        g_native_os.prefs.led_on = !g_native_os.prefs.led_on;
        if (sg_lbl_led_badge) {
            lv_label_set_text(sg_lbl_led_badge, g_native_os.prefs.led_on ? "LED ON" : "LED OFF");
        }
        if (sg_sw_led) {
            if (g_native_os.prefs.led_on) {
                lv_obj_add_state(sg_sw_led, LV_STATE_CHECKED);
            } else {
                lv_obj_clear_state(sg_sw_led, LV_STATE_CHECKED);
            }
        }
        if (g_native_os.cb.on_set_led) {
            g_native_os.cb.on_set_led(g_native_os.prefs.led_on);
        }
        tuya_os_native_ui_show_toast(g_native_os.prefs.led_on ? "Board LED On" : "Board LED Off");
        return;
    }
    tuya_os_native_ui_open_app(item->app);
}

static void __on_dock_click(lv_event_t *e)
{
    tuya_os_app_id_t app = (tuya_os_app_id_t)(intptr_t)lv_event_get_user_data(e);
    tuya_os_native_ui_open_app(app);
}

static void __on_tile_changed(lv_event_t *e)
{
    LV_UNUSED(e);
    lv_obj_t *act = lv_tileview_get_tile_active(sg_tileview);
    native_os_prefs_t *p = &g_native_os.prefs;
    bool is_p1 = (act == sg_tile1);
    if (sg_dot0 && sg_dot1) {
        lv_obj_set_style_bg_color(sg_dot0, lv_color_hex(is_p1 ? p->c_border : p->c_accent), 0);
        lv_obj_set_style_bg_color(sg_dot1, lv_color_hex(is_p1 ? p->c_accent : p->c_border), 0);
    }
}

static void __on_shortcut_click(lv_event_t *e)
{
    uint32_t idx = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    if (idx < g_native_os.shortcut_cnt && g_native_os.cb.on_browser_open) {
        g_native_os.cb.on_browser_open(g_native_os.shortcuts[idx].url);
    }
}

static void __build_grid(lv_obj_t *parent, int32_t y_start, const home_tile_item_t *items, uint32_t count)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    int32_t card_w = 94;
    int32_t card_h = native_btn_h(118);
    int32_t gap_x = 10;
    int32_t gap_y = 12;
    int32_t x0 = 9;

    for (uint32_t i = 0; i < count; i++) {
        uint32_t col = i % 3;
        uint32_t row = i / 3;
        lv_obj_t *btn = lv_button_create(parent);
        lv_obj_remove_style_all(btn);
        lv_obj_set_size(btn, card_w, card_h);
        lv_obj_set_pos(btn, x0 + (int32_t)col * (card_w + gap_x),
                       y_start + (int32_t)row * (card_h + gap_y));
        lv_obj_set_style_bg_color(btn, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_bg_grad_color(btn, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_bg_grad_dir(btn, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(btn, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(btn, 1, 0);
        lv_obj_set_style_radius(btn, 20, 0);
        lv_obj_set_style_shadow_width(btn, 0, 0);
        lv_obj_set_style_pad_all(btn, 0, 0);
        lv_obj_add_event_cb(btn, __on_app_card_click, LV_EVENT_CLICKED, (void *)&items[i]);
        lv_obj_add_event_cb(btn, __on_card_pressed, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(btn, __on_card_released, LV_EVENT_RELEASED, NULL);
        lv_obj_add_event_cb(btn, __on_card_released, LV_EVENT_PRESS_LOST, NULL);

        lv_obj_t *icon_box = lv_obj_create(btn);
        lv_obj_remove_style_all(icon_box);
        lv_obj_set_size(icon_box, 46, 46);
        lv_obj_align(icon_box, LV_ALIGN_TOP_MID, 0, 13);
        lv_obj_set_style_bg_color(icon_box, lv_color_hex(items[i].color), 0);
        lv_obj_set_style_bg_grad_color(icon_box, lv_color_darken(lv_color_hex(items[i].color), 90), 0);
        lv_obj_set_style_bg_grad_dir(icon_box, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_opa(icon_box, LV_OPA_COVER, 0);
        lv_obj_set_style_radius(icon_box, 16, 0);
        lv_obj_set_style_shadow_color(icon_box, lv_color_hex(items[i].color), 0);
        lv_obj_set_style_shadow_width(icon_box, 10, 0);
        lv_obj_set_style_shadow_opa(icon_box, 55, 0);
        lv_obj_clear_flag(icon_box, LV_OBJ_FLAG_CLICKABLE);

        lv_obj_t *ig = lv_label_create(icon_box);
        lv_label_set_text(ig, items[i].glyph);
        lv_obj_set_style_text_color(ig, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(ig, &lv_font_montserrat_20, 0);
        lv_obj_center(ig);

        lv_obj_t *lbl = lv_label_create(btn);
        if (items[i].is_led_btn) {
            lv_label_set_text(lbl, p->led_on ? "LED ON" : "LED OFF");
            sg_lbl_led_badge = lbl;
        } else {
            lv_label_set_text(lbl, items[i].label);
        }
        lv_obj_set_style_text_color(lbl, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(lbl, native_font_sm(), 0);
        lv_obj_align(lbl, LV_ALIGN_BOTTOM_MID, 0, -12);
    }
}

static void __refresh_shortcuts_ui(void)
{
    if (!sg_shortcuts_row) {
        return;
    }
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_clean(sg_shortcuts_row);
    for (uint32_t i = 0; i < g_native_os.shortcut_cnt; i++) {
        lv_obj_t *chip = lv_button_create(sg_shortcuts_row);
        lv_obj_set_size(chip, LV_SIZE_CONTENT, 34);
        lv_obj_set_style_bg_color(chip, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_border_color(chip, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(chip, 1, 0);
        lv_obj_set_style_radius(chip, 12, 0);
        lv_obj_set_style_shadow_width(chip, 0, 0);
        lv_obj_set_style_pad_hor(chip, 12, 0);
        lv_obj_add_event_cb(chip, __on_shortcut_click, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_add_event_cb(chip, __on_card_pressed, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(chip, __on_card_released, LV_EVENT_RELEASED, NULL);
        lv_obj_add_event_cb(chip, __on_card_released, LV_EVENT_PRESS_LOST, NULL);

        lv_obj_t *lbl = lv_label_create(chip);
        lv_label_set_text(lbl, g_native_os.shortcuts[i].title);
        lv_obj_set_style_text_color(lbl, lv_color_hex(p->c_accent), 0);
        lv_obj_set_style_text_font(lbl, native_font_sm(), 0);
        lv_obj_center(lbl);
    }
}

static void __refresh_browser_shortcuts(void)
{
    if (!sg_browser_quick_list) {
        return;
    }
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_clean(sg_browser_quick_list);
    for (uint32_t i = 0; i < g_native_os.shortcut_cnt && i < 8; i++) {
        lv_obj_t *chip = lv_button_create(sg_browser_quick_list);
        lv_obj_remove_style_all(chip);
        lv_obj_set_size(chip, LV_SIZE_CONTENT, 32);
        lv_obj_set_style_bg_color(chip, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_bg_opa(chip, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(chip, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(chip, 1, 0);
        lv_obj_set_style_radius(chip, 16, 0);
        lv_obj_set_style_pad_hor(chip, 14, 0);
        lv_obj_add_event_cb(chip, __on_shortcut_click, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_add_event_cb(chip, __on_card_pressed, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(chip, __on_card_released, LV_EVENT_RELEASED, NULL);
        lv_obj_add_event_cb(chip, __on_card_released, LV_EVENT_PRESS_LOST, NULL);
        lv_obj_t *lbl = lv_label_create(chip);
        lv_label_set_text(lbl, g_native_os.shortcuts[i].title);
        lv_obj_set_style_text_color(lbl, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(lbl, native_font_sm(), 0);
        lv_obj_center(lbl);
    }
}

static void __build_home_page(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    if (g_native_os.pages[TUYA_OS_APP_HOME]) {
        lv_obj_del(g_native_os.pages[TUYA_OS_APP_HOME]);
    }
    lv_obj_t *home = lv_obj_create(g_native_os.app_stage);
    lv_obj_remove_style_all(home);
    lv_obj_set_size(home, 320, 452);
    lv_obj_set_pos(home, 0, 0);
    lv_obj_set_style_bg_color(home, lv_color_hex(p->c_bg), 0);
    lv_obj_set_style_bg_opa(home, LV_OPA_COVER, 0);
    g_native_os.pages[TUYA_OS_APP_HOME] = home;

    /* Swipeable 2-page Tileview */
    sg_tileview = lv_tileview_create(home);
    lv_obj_set_size(sg_tileview, 320, 382);
    lv_obj_set_pos(sg_tileview, 0, 0);
    lv_obj_set_style_bg_opa(sg_tileview, LV_OPA_TRANSP, 0);
    lv_obj_set_scrollbar_mode(sg_tileview, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_event_cb(sg_tileview, __on_tile_changed, LV_EVENT_VALUE_CHANGED, NULL);

    sg_tile0 = lv_tileview_add_tile(sg_tileview, 0, 0, LV_DIR_RIGHT);
    sg_tile1 = lv_tileview_add_tile(sg_tileview, 1, 0, LV_DIR_LEFT);
    lv_obj_set_scrollbar_mode(sg_tile0, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollbar_mode(sg_tile1, LV_SCROLLBAR_MODE_OFF);

    /* Hero Clock Card on Tile 0 */
    lv_obj_t *hero = lv_obj_create(sg_tile0);
    lv_obj_remove_style_all(hero);
    lv_obj_set_size(hero, 302, 118);
    lv_obj_set_pos(hero, 9, 8);
    lv_obj_set_style_bg_color(hero, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_bg_grad_color(hero, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_bg_grad_dir(hero, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_opa(hero, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(hero, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(hero, 1, 0);
    lv_obj_set_style_radius(hero, 24, 0);
    lv_obj_set_style_shadow_width(hero, 0, 0);
    lv_obj_set_style_clip_corner(hero, true, 0);

    sg_lbl_hero_time = lv_label_create(hero);
    lv_label_set_text(sg_lbl_hero_time, "12:00 PM");
    lv_obj_set_style_text_color(sg_lbl_hero_time, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_lbl_hero_time, native_font_xl(), 0);
    lv_obj_set_pos(sg_lbl_hero_time, 18, 10);

    sg_lbl_hero_date = lv_label_create(hero);
    lv_label_set_text(sg_lbl_hero_date, "Tuya OS");
    lv_obj_set_style_text_color(sg_lbl_hero_date, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(sg_lbl_hero_date, native_font_sm(), 0);
    lv_obj_set_pos(sg_lbl_hero_date, 19, 62);

    sg_lbl_hero_sub = lv_label_create(hero);
    lv_label_set_text(sg_lbl_hero_sub, "Offline / Ready");
    lv_obj_set_style_text_color(sg_lbl_hero_sub, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_text_font(sg_lbl_hero_sub, native_font_sm(), 0);
    lv_obj_set_pos(sg_lbl_hero_sub, 19, 84);

    lv_obj_t *btn_orb_quick = lv_button_create(hero);
    lv_obj_remove_style_all(btn_orb_quick);
    lv_obj_set_size(btn_orb_quick, 54, 54);
    lv_obj_align(btn_orb_quick, LV_ALIGN_TOP_RIGHT, -16, 18);
    lv_obj_set_style_bg_color(btn_orb_quick, lv_color_hex(p->c_purple), 0);
    lv_obj_set_style_bg_grad_color(btn_orb_quick, lv_color_darken(lv_color_hex(p->c_purple), 110), 0);
    lv_obj_set_style_bg_grad_dir(btn_orb_quick, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_opa(btn_orb_quick, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(btn_orb_quick, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_shadow_color(btn_orb_quick, lv_color_hex(p->c_purple), 0);
    lv_obj_set_style_shadow_width(btn_orb_quick, 18, 0);
    lv_obj_set_style_shadow_opa(btn_orb_quick, 90, 0);
    lv_obj_add_event_cb(btn_orb_quick, __on_dock_click, LV_EVENT_CLICKED,
                        (void *)(intptr_t)TUYA_OS_APP_ORB_AI);
    lv_obj_add_event_cb(btn_orb_quick, __on_card_pressed, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(btn_orb_quick, __on_card_released, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(btn_orb_quick, __on_card_released, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_t *lbl_oq = lv_label_create(btn_orb_quick);
    lv_label_set_text(lbl_oq, LV_SYMBOL_AUDIO);
    lv_obj_set_style_text_color(lbl_oq, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(lbl_oq, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_oq);

    /* Seconds progress line inside the hero card */
    sg_hero_secbar = lv_obj_create(hero);
    lv_obj_remove_style_all(sg_hero_secbar);
    lv_obj_set_size(sg_hero_secbar, 20, 3);
    lv_obj_set_pos(sg_hero_secbar, 0, 115);
    lv_obj_set_style_bg_color(sg_hero_secbar, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_bg_grad_color(sg_hero_secbar, lv_color_hex(p->c_purple), 0);
    lv_obj_set_style_bg_grad_dir(sg_hero_secbar, LV_GRAD_DIR_HOR, 0);
    lv_obj_set_style_bg_opa(sg_hero_secbar, LV_OPA_COVER, 0);

    __build_grid(sg_tile0, 134, sg_page0_apps, 6);

    /* Tile 1: Utility Apps + Quick Cloud Shortcuts */
    __build_grid(sg_tile1, 10, sg_page1_apps, 6);

    lv_obj_t *lbl_sc = lv_label_create(sg_tile1);
    lv_label_set_text(lbl_sc, "SAVED PAGES");
    lv_obj_set_style_text_color(lbl_sc, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(lbl_sc, native_font_sm(), 0);
    lv_obj_set_pos(lbl_sc, 12, 268);

    sg_shortcuts_row = lv_obj_create(sg_tile1);
    lv_obj_remove_style_all(sg_shortcuts_row);
    lv_obj_set_size(sg_shortcuts_row, 302, 82);
    lv_obj_set_pos(sg_shortcuts_row, 9, 288);
    lv_obj_set_flex_flow(sg_shortcuts_row, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_row(sg_shortcuts_row, 8, 0);
    lv_obj_set_style_pad_column(sg_shortcuts_row, 8, 0);
    __refresh_shortcuts_ui();

    /* Page Indicator Dots */
    sg_dot0 = lv_obj_create(home);
    lv_obj_remove_style_all(sg_dot0);
    lv_obj_set_size(sg_dot0, 16, 5);
    lv_obj_set_pos(sg_dot0, 143, 382);
    lv_obj_set_style_radius(sg_dot0, 3, 0);
    lv_obj_set_style_bg_color(sg_dot0, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_bg_opa(sg_dot0, LV_OPA_COVER, 0);

    sg_dot1 = lv_obj_create(home);
    lv_obj_remove_style_all(sg_dot1);
    lv_obj_set_size(sg_dot1, 8, 5);
    lv_obj_set_pos(sg_dot1, 165, 382);
    lv_obj_set_style_radius(sg_dot1, 3, 0);
    lv_obj_set_style_bg_color(sg_dot1, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_bg_opa(sg_dot1, LV_OPA_COVER, 0);

    /* Bottom Dock */
    lv_obj_t *dock = lv_obj_create(home);
    lv_obj_remove_style_all(dock);
    lv_obj_set_size(dock, 304, 56);
    lv_obj_set_pos(dock, 8, 390);
    lv_obj_set_style_bg_color(dock, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_bg_grad_color(dock, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_bg_grad_dir(dock, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_opa(dock, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(dock, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(dock, 1, 0);
    lv_obj_set_style_radius(dock, 22, 0);
    lv_obj_set_flex_flow(dock, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(dock, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    struct {
        const char *name;
        const char *glyph;
        uint32_t col;
        tuya_os_app_id_t app;
    } dock_items[4] = {
        { "Browser",  LV_SYMBOL_WIFI,     p->c_accent, TUYA_OS_APP_BROWSER_LAUNCHER },
        { "AI",       LV_SYMBOL_AUDIO,    p->c_purple, TUYA_OS_APP_ORB_AI           },
        { "Timer",    LV_SYMBOL_BELL,     p->c_amber,  TUYA_OS_APP_TIMER            },
        { "Settings", LV_SYMBOL_SETTINGS, p->c_muted,  TUYA_OS_APP_SETTINGS         },
    };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *db = lv_button_create(dock);
        lv_obj_remove_style_all(db);
        lv_obj_set_size(db, 66, 44);
        lv_obj_set_style_bg_color(db, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_bg_opa(db, LV_OPA_TRANSP, 0);
        lv_obj_set_style_radius(db, 14, 0);
        lv_obj_set_style_shadow_width(db, 0, 0);
        lv_obj_add_event_cb(db, __on_dock_click, LV_EVENT_CLICKED,
                            (void *)(intptr_t)dock_items[i].app);
        lv_obj_add_event_cb(db, __on_card_pressed, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(db, __on_card_released, LV_EVENT_RELEASED, NULL);
        lv_obj_add_event_cb(db, __on_card_released, LV_EVENT_PRESS_LOST, NULL);
        lv_obj_t *di = lv_label_create(db);
        lv_label_set_text(di, dock_items[i].glyph);
        lv_obj_set_style_text_color(di, lv_color_hex(dock_items[i].col), 0);
        lv_obj_set_style_text_font(di, &lv_font_montserrat_18, 0);
        lv_obj_align(di, LV_ALIGN_TOP_MID, 0, 6);
        lv_obj_t *dl = lv_label_create(db);
        lv_label_set_text(dl, dock_items[i].name);
        lv_obj_set_style_text_color(dl, lv_color_hex(p->c_muted), 0);
        lv_obj_set_style_text_font(dl, native_font_sm(), 0);
        lv_obj_align(dl, LV_ALIGN_BOTTOM_MID, 0, -6);
    }
}

/* ==================== Settings & Sound / Accessibility App ==================== */
static void __on_sw_dark(lv_event_t *e)
{
    LV_UNUSED(e);
    g_native_os.prefs.dark_theme = lv_obj_has_state(sg_sw_dark, LV_STATE_CHECKED);
    if (g_native_os.cb.on_setting_sync) {
        g_native_os.cb.on_setting_sync("theme", g_native_os.prefs.dark_theme ? "dark" : "light");
    }
    native_rebuild_current_theme();
    tuya_os_native_ui_open_app(TUYA_OS_APP_SETTINGS);
}

static void __on_sw_24h(lv_event_t *e)
{
    LV_UNUSED(e);
    g_native_os.prefs.time_24h = lv_obj_has_state(sg_sw_24h, LV_STATE_CHECKED);
    __update_clocks(true);
    if (g_native_os.cb.on_setting_sync) {
        g_native_os.cb.on_setting_sync("timeFormat", g_native_os.prefs.time_24h ? "24" : "12");
    }
}

static void __on_sld_vol(lv_event_t *e)
{
    LV_UNUSED(e);
    int v = (int)lv_slider_get_value(sg_sld_vol);
    g_native_os.prefs.volume = v;
    if (sg_lbl_vol) {
        lv_label_set_text_fmt(sg_lbl_vol, "%d%%", v);
    }
    if (g_native_os.cb.on_set_volume) {
        g_native_os.cb.on_set_volume(v);
    }
}

static void __on_sw_mute(lv_event_t *e)
{
    LV_UNUSED(e);
    bool m = lv_obj_has_state(sg_sw_mute, LV_STATE_CHECKED);
    g_native_os.prefs.muted = m;
    if (g_native_os.cb.on_set_mute) {
        g_native_os.cb.on_set_mute(m);
    }
}

static void __on_sw_sfx(lv_event_t *e)
{
    LV_UNUSED(e);
    g_native_os.prefs.sound_fx = lv_obj_has_state(sg_sw_sfx, LV_STATE_CHECKED);
    if (g_native_os.cb.on_setting_sync) {
        g_native_os.cb.on_setting_sync("soundFx", g_native_os.prefs.sound_fx ? "true" : "false");
    }
}

static void __on_sw_autospeak(lv_event_t *e)
{
    LV_UNUSED(e);
    g_native_os.prefs.auto_speak_ai = lv_obj_has_state(sg_sw_autospeak, LV_STATE_CHECKED);
    if (g_native_os.cb.on_setting_sync) {
        g_native_os.cb.on_setting_sync("autoSpeakAi", g_native_os.prefs.auto_speak_ai ? "true" : "false");
    }
}

static void __on_sld_bri(lv_event_t *e)
{
    LV_UNUSED(e);
    int b = (int)lv_slider_get_value(sg_sld_bri);
    g_native_os.prefs.brightness = b;
    if (sg_lbl_bri) {
        lv_label_set_text_fmt(sg_lbl_bri, "%d%%", b);
    }
    if (g_native_os.cb.on_set_brightness) {
        g_native_os.cb.on_set_brightness(b);
    }
}

static void __on_sw_led(lv_event_t *e)
{
    LV_UNUSED(e);
    bool on = lv_obj_has_state(sg_sw_led, LV_STATE_CHECKED);
    g_native_os.prefs.led_on = on;
    if (sg_lbl_led_badge) {
        lv_label_set_text(sg_lbl_led_badge, on ? "LED ON" : "LED OFF");
    }
    if (g_native_os.cb.on_set_led) {
        g_native_os.cb.on_set_led(on);
    }
}

static void __on_btn_chime_test(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_chime_req) {
        g_native_os.cb.on_chime_req("timer");
    }
    tuya_os_native_ui_show_toast("Playing speaker chime...");
}

static void __on_font_scale_btn(lv_event_t *e)
{
    uint8_t s = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    g_native_os.prefs.font_scale = s;
    const char *v = (s == 2) ? "130" : (s == 1 ? "115" : "100");
    if (g_native_os.cb.on_setting_sync) {
        g_native_os.cb.on_setting_sync("fontScale", v);
    }
    native_rebuild_current_theme();
    tuya_os_native_ui_open_app(TUYA_OS_APP_SETTINGS);
}

static void __on_btn_scale_btn(lv_event_t *e)
{
    uint8_t s = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    g_native_os.prefs.btn_scale = s;
    const char *v = (s == 2) ? "1.35" : (s == 1 ? "1.18" : "1");
    if (g_native_os.cb.on_setting_sync) {
        g_native_os.cb.on_setting_sync("buttonScale", v);
    }
    native_rebuild_current_theme();
    tuya_os_native_ui_open_app(TUYA_OS_APP_SETTINGS);
}

static lv_obj_t *__add_setting_card(lv_obj_t *list, const char *section_title)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    if (section_title) {
        lv_obj_t *h = lv_label_create(list);
        lv_label_set_text(h, section_title);
        lv_obj_set_style_text_color(h, lv_color_hex(p->c_muted), 0);
        lv_obj_set_style_text_font(h, native_font_sm(), 0);
    }
    lv_obj_t *card = lv_obj_create(list);
    lv_obj_set_size(card, 300, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(card, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_border_color(card, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 14, 0);
    lv_obj_set_style_pad_all(card, 12, 0);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(card, 10, 0);
    return card;
}

static void __style_switch(lv_obj_t *sw)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_set_style_bg_color(sw, lv_color_hex(p->c_surface2), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(sw, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(sw, lv_color_hex(p->c_accent), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(sw, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_style_shadow_width(sw, 0, 0);
}

static void __style_slider(lv_obj_t *s)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_set_style_bg_color(s, lv_color_hex(p->c_surface2), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s, lv_color_hex(p->c_accent), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(s, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(s, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_style_shadow_width(s, 0, 0);
}

static lv_obj_t *__add_switch_row(lv_obj_t *card, const char *label, bool checked, lv_event_cb_t cb)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *row = lv_obj_create(card);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, 274, 34);
    lv_obj_t *lbl = lv_label_create(row);
    lv_label_set_text(lbl, label);
    lv_obj_set_style_text_color(lbl, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(lbl, native_font_md(), 0);
    lv_obj_align(lbl, LV_ALIGN_LEFT_MID, 0, 0);

    lv_obj_t *sw = lv_switch_create(row);
    lv_obj_align(sw, LV_ALIGN_RIGHT_MID, 0, 0);
    __style_switch(sw);
    if (checked) {
        lv_obj_add_state(sw, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(sw, cb, LV_EVENT_VALUE_CHANGED, NULL);
    return sw;
}

static void __build_settings_page(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_SETTINGS, "Settings & Sound", NULL, NULL);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 10, 0);
    lv_obj_set_style_pad_row(body, 10, 0);

    /* Audio & Speaker */
    lv_obj_t *c_aud = __add_setting_card(body, "SPEAKER & AUDIO");
    lv_obj_t *vrow = lv_obj_create(c_aud);
    lv_obj_remove_style_all(vrow);
    lv_obj_set_size(vrow, 274, 24);
    lv_obj_t *vlbl = lv_label_create(vrow);
    lv_label_set_text(vlbl, "Speaker Volume");
    lv_obj_set_style_text_color(vlbl, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(vlbl, native_font_md(), 0);
    lv_obj_align(vlbl, LV_ALIGN_LEFT_MID, 0, 0);
    sg_lbl_vol = lv_label_create(vrow);
    lv_label_set_text_fmt(sg_lbl_vol, "%d%%", p->volume);
    lv_obj_set_style_text_color(sg_lbl_vol, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_text_font(sg_lbl_vol, native_font_md(), 0);
    lv_obj_align(sg_lbl_vol, LV_ALIGN_RIGHT_MID, 0, 0);

    sg_sld_vol = lv_slider_create(c_aud);
    lv_obj_set_size(sg_sld_vol, 270, 14);
    lv_slider_set_range(sg_sld_vol, 0, 100);
    lv_slider_set_value(sg_sld_vol, p->volume, LV_ANIM_OFF);
    __style_slider(sg_sld_vol);
    lv_obj_add_event_cb(sg_sld_vol, __on_sld_vol, LV_EVENT_VALUE_CHANGED, NULL);

    sg_sw_mute = __add_switch_row(c_aud, "Mute Speaker", p->muted, __on_sw_mute);
    sg_sw_sfx = __add_switch_row(c_aud, "Alert Chimes", p->sound_fx, __on_sw_sfx);
    sg_sw_autospeak = __add_switch_row(c_aud, "Auto-Speak AI Reply", p->auto_speak_ai, __on_sw_autospeak);

    lv_obj_t *btn_ch = lv_button_create(c_aud);
    lv_obj_set_size(btn_ch, 274, native_btn_h(36));
    lv_obj_set_style_bg_color(btn_ch, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_radius(btn_ch, 10, 0);
    lv_obj_set_style_shadow_width(btn_ch, 0, 0);
    lv_obj_add_event_cb(btn_ch, __on_btn_chime_test, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lch = lv_label_create(btn_ch);
    lv_label_set_text(lch, LV_SYMBOL_VOLUME_MAX " Play Test Chime");
    lv_obj_set_style_text_color(lch, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(lch, native_font_sm(), 0);
    lv_obj_center(lch);

    /* Display & Hardware */
    lv_obj_t *c_disp = __add_setting_card(body, "DISPLAY & HARDWARE");
    lv_obj_t *brow = lv_obj_create(c_disp);
    lv_obj_remove_style_all(brow);
    lv_obj_set_size(brow, 274, 24);
    lv_obj_t *blbl = lv_label_create(brow);
    lv_label_set_text(blbl, "Backlight");
    lv_obj_set_style_text_color(blbl, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(blbl, native_font_md(), 0);
    lv_obj_align(blbl, LV_ALIGN_LEFT_MID, 0, 0);
    sg_lbl_bri = lv_label_create(brow);
    lv_label_set_text_fmt(sg_lbl_bri, "%d%%", p->brightness);
    lv_obj_set_style_text_color(sg_lbl_bri, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_text_font(sg_lbl_bri, native_font_md(), 0);
    lv_obj_align(sg_lbl_bri, LV_ALIGN_RIGHT_MID, 0, 0);

    sg_sld_bri = lv_slider_create(c_disp);
    lv_obj_set_size(sg_sld_bri, 270, 14);
    lv_slider_set_range(sg_sld_bri, 5, 100);
    lv_slider_set_value(sg_sld_bri, p->brightness, LV_ANIM_OFF);
    __style_slider(sg_sld_bri);
    lv_obj_add_event_cb(sg_sld_bri, __on_sld_bri, LV_EVENT_VALUE_CHANGED, NULL);

    sg_sw_led  = __add_switch_row(c_disp, "Board LED", p->led_on, __on_sw_led);
    sg_sw_dark = __add_switch_row(c_disp, "Obsidian Dark Theme", p->dark_theme, __on_sw_dark);
    sg_sw_24h  = __add_switch_row(c_disp, "24-Hour Clock", p->time_24h, __on_sw_24h);

    /* Accessibility */
    lv_obj_t *c_acc = __add_setting_card(body, "ACCESSIBILITY");
    lv_obj_t *lbl_ft = lv_label_create(c_acc);
    lv_label_set_text(lbl_ft, "Text Size");
    lv_obj_set_style_text_color(lbl_ft, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(lbl_ft, native_font_sm(), 0);

    lv_obj_t *f_row = lv_obj_create(c_acc);
    lv_obj_remove_style_all(f_row);
    lv_obj_set_size(f_row, 274, 38);
    lv_obj_set_flex_flow(f_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(f_row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    const char *sz_names[3] = { "Std", "Large", "XL" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = lv_button_create(f_row);
        lv_obj_set_size(b, 86, 34);
        lv_obj_set_style_bg_color(b, lv_color_hex(p->font_scale == i ? p->c_accent : p->c_surface2), 0);
        lv_obj_set_style_radius(b, 10, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_add_event_cb(b, __on_font_scale_btn, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, sz_names[i]);
        lv_obj_set_style_text_color(l, lv_color_hex(p->font_scale == i ? 0xFFFFFF : p->c_text), 0);
        lv_obj_center(l);
    }

    lv_obj_t *lbl_bt = lv_label_create(c_acc);
    lv_label_set_text(lbl_bt, "Button Touch Size");
    lv_obj_set_style_text_color(lbl_bt, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(lbl_bt, native_font_sm(), 0);

    lv_obj_t *b_row = lv_obj_create(c_acc);
    lv_obj_remove_style_all(b_row);
    lv_obj_set_size(b_row, 274, 38);
    lv_obj_set_flex_flow(b_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(b_row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = lv_button_create(b_row);
        lv_obj_set_size(b, 86, 34);
        lv_obj_set_style_bg_color(b, lv_color_hex(p->btn_scale == i ? p->c_accent : p->c_surface2), 0);
        lv_obj_set_style_radius(b, 10, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_add_event_cb(b, __on_btn_scale_btn, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, sz_names[i]);
        lv_obj_set_style_text_color(l, lv_color_hex(p->btn_scale == i ? 0xFFFFFF : p->c_text), 0);
        lv_obj_center(l);
    }

    lv_obj_t *c_inf = __add_setting_card(body, "SYSTEM");
    sg_lbl_devinfo = lv_label_create(c_inf);
    lv_label_set_text_fmt(sg_lbl_devinfo, "IP: %s\nWS: %s\nSRAM Heap: %d KB",
                          g_native_os.wifi_ip, g_native_os.ws_state,
                          tal_system_get_free_heap_size() / 1024);
    lv_obj_set_style_text_color(sg_lbl_devinfo, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(sg_lbl_devinfo, native_font_sm(), 0);
}

/* ==================== Wi-Fi & Bridge Setup App ==================== */
static void __on_bridge_kb_done(const char *txt, void *ud)
{
    LV_UNUSED(ud);
    if (sg_ta_bridge) {
        lv_textarea_set_text(sg_ta_bridge, txt);
    }
    snprintf(g_native_os.bridge_url, sizeof(g_native_os.bridge_url), "%s", txt);
    if (g_native_os.cb.on_bridge_set) {
        g_native_os.cb.on_bridge_set(txt);
    }
    tuya_os_native_ui_show_toast("Bridge URL updated");
}

static void __on_bridge_ta_click(lv_event_t *e)
{
    LV_UNUSED(e);
    native_open_kbd("Bridge WSS URL", g_native_os.bridge_url, false, __on_bridge_kb_done, NULL);
}

static void __on_setup_save_bridge(lv_event_t *e)
{
    LV_UNUSED(e);
    const char *u = sg_ta_bridge ? lv_textarea_get_text(sg_ta_bridge) : g_native_os.bridge_url;
    if (g_native_os.cb.on_bridge_set && u) {
        g_native_os.cb.on_bridge_set(u);
        tuya_os_native_ui_show_toast("Reconnecting bridge...");
    }
}

static void __on_setup_scan_btn(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_wifi_scan) {
        g_native_os.cb.on_wifi_scan();
    }
    tuya_os_native_ui_show_toast("Scanning Wi-Fi...");
}

static void __on_wifi_pass_done(const char *pass, void *ud)
{
    LV_UNUSED(ud);
    if (g_native_os.cb.on_wifi_connect) {
        g_native_os.cb.on_wifi_connect(sg_pending_ssid, pass ? pass : "");
        tuya_os_native_ui_show_toast("Connecting Wi-Fi...");
    }
}

static void __on_setup_ap_click(lv_event_t *e)
{
    uint32_t idx = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    if (idx < g_native_os.wifi_cnt) {
        snprintf(sg_pending_ssid, sizeof(sg_pending_ssid), "%s", g_native_os.wifi_aps[idx].ssid);
        char title[56];
        snprintf(title, sizeof(title), "Password: %s", sg_pending_ssid);
        native_open_kbd(title, "", true, __on_wifi_pass_done, NULL);
    }
}

static void __refresh_setup_wifi_list(void)
{
    if (!sg_setup_wifi_list) {
        return;
    }
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_clean(sg_setup_wifi_list);
    for (uint32_t i = 0; i < g_native_os.wifi_cnt; i++) {
        lv_obj_t *row = lv_button_create(sg_setup_wifi_list);
        lv_obj_set_size(row, 276, native_btn_h(36));
        lv_obj_set_style_bg_color(row, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_radius(row, 10, 0);
        lv_obj_set_style_shadow_width(row, 0, 0);
        lv_obj_add_event_cb(row, __on_setup_ap_click, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t *l = lv_label_create(row);
        lv_label_set_text_fmt(l, "%s   (%d dBm)",
                              g_native_os.wifi_aps[i].ssid, (int)g_native_os.wifi_aps[i].rssi);
        lv_obj_set_style_text_color(l, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(l, native_font_sm(), 0);
        lv_obj_align(l, LV_ALIGN_LEFT_MID, 4, 0);
    }
}

static void __build_setup_page(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_SETUP, "Wi-Fi & Bridge", "Scan", __on_setup_scan_btn);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 10, 0);
    lv_obj_set_style_pad_row(body, 10, 0);

    lv_obj_t *c_br = __add_setting_card(body, "ALTARE CLOUD BRIDGE");
    sg_lbl_setup_net = lv_label_create(c_br);
    lv_label_set_text_fmt(sg_lbl_setup_net, "IP: %s | WS: %s", g_native_os.wifi_ip, g_native_os.ws_state);
    lv_obj_set_style_text_color(sg_lbl_setup_net, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_text_font(sg_lbl_setup_net, native_font_sm(), 0);

    sg_ta_bridge = lv_textarea_create(c_br);
    lv_obj_set_size(sg_ta_bridge, 274, 42);
    lv_textarea_set_one_line(sg_ta_bridge, true);
    lv_textarea_set_text(sg_ta_bridge, g_native_os.bridge_url);
    lv_obj_set_style_bg_color(sg_ta_bridge, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_text_color(sg_ta_bridge, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_ta_bridge, native_font_sm(), 0);
    lv_obj_add_event_cb(sg_ta_bridge, __on_bridge_ta_click, LV_EVENT_CLICKED, NULL);

    lv_obj_t *btn_sv = lv_button_create(c_br);
    lv_obj_set_size(btn_sv, 274, native_btn_h(36));
    lv_obj_set_style_bg_color(btn_sv, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_radius(btn_sv, 10, 0);
    lv_obj_set_style_shadow_width(btn_sv, 0, 0);
    lv_obj_add_event_cb(btn_sv, __on_setup_save_bridge, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lsv = lv_label_create(btn_sv);
    lv_label_set_text(lsv, "Connect Bridge");
    lv_obj_set_style_text_color(lsv, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(lsv);

    lv_obj_t *c_wf = __add_setting_card(body, "WI-FI NETWORKS");
    sg_setup_wifi_list = lv_obj_create(c_wf);
    lv_obj_remove_style_all(sg_setup_wifi_list);
    lv_obj_set_size(sg_setup_wifi_list, 276, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(sg_setup_wifi_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(sg_setup_wifi_list, 6, 0);
    __refresh_setup_wifi_list();
}

/* ==================== Cloud Browser Launcher App ==================== */
static void __launch_url(const char *raw)
{
    if (!raw || !raw[0] || !g_native_os.cb.on_browser_open) {
        return;
    }
    char url[256];
    if (strncmp(raw, "http://", 7) == 0 || strncmp(raw, "https://", 8) == 0) {
        snprintf(url, sizeof(url), "%s", raw);
    } else if (strchr(raw, '.') != NULL && strchr(raw, ' ') == NULL) {
        snprintf(url, sizeof(url), "https://%s", raw);
    } else {
        /* Encode spaces lightly as + for Google Search */
        snprintf(url, sizeof(url), "https://www.google.com/search?q=");
        size_t pos = strlen(url);
        for (size_t i = 0; raw[i] && pos + 4 < sizeof(url); i++) {
            char c = raw[i];
            if (c == ' ') {
                url[pos++] = '+';
            } else {
                url[pos++] = c;
            }
        }
        url[pos] = '\0';
    }
    g_native_os.cb.on_browser_open(url);
}

static void __on_browser_kbd_done(const char *txt, void *ud)
{
    LV_UNUSED(ud);
    __launch_url(txt);
}

static void __on_browser_search_click(lv_event_t *e)
{
    LV_UNUSED(e);
    native_open_kbd("Search Google or URL", "", false, __on_browser_kbd_done, NULL);
}

static void __on_quick_site_click(lv_event_t *e)
{
    const char *url = (const char *)lv_event_get_user_data(e);
    __launch_url(url);
}

static void __build_browser_launcher_page(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_BROWSER_LAUNCHER, "Cloud Browser", NULL, NULL);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 12, 0);
    lv_obj_set_style_pad_row(body, 12, 0);

    lv_obj_t *info = lv_obj_create(body);
    lv_obj_set_size(info, 296, 68);
    lv_obj_set_style_bg_color(info, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_border_color(info, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(info, 1, 0);
    lv_obj_set_style_radius(info, 14, 0);
    lv_obj_set_style_pad_all(info, 10, 0);
    lv_obj_t *li = lv_label_create(info);
    lv_label_set_text(li, "Altare Cloud Chromium (390x585)\nDouble-click Board Button or tap\n[Home] in browser to return.");
    lv_obj_set_style_text_color(li, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(li, native_font_sm(), 0);

    lv_obj_t *btn_srch = lv_button_create(body);
    lv_obj_set_size(btn_srch, 296, native_btn_h(48));
    lv_obj_set_style_bg_color(btn_srch, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_radius(btn_srch, 14, 0);
    lv_obj_set_style_shadow_width(btn_srch, 0, 0);
    lv_obj_add_event_cb(btn_srch, __on_browser_search_click, LV_EVENT_CLICKED, NULL);
    lv_obj_t *ls = lv_label_create(btn_srch);
    lv_label_set_text(ls, LV_SYMBOL_EDIT " Search Google or Enter URL...");
    lv_obj_set_style_text_color(ls, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(ls, native_font_md(), 0);
    lv_obj_center(ls);

    static const struct {
        const char *title;
        const char *url;
        uint32_t col;
    } presets[4] = {
        { "Google",      "https://www.google.com",          0x4F8CFF },
        { "Wikipedia",   "https://en.m.wikipedia.org",      0x64748B },
        { "Hacker News", "https://news.ycombinator.com",    0xF59E0B },
        { "GitHub",      "https://github.com/trending",     0x8B5CF6 },
    };

    lv_obj_t *grid = lv_obj_create(body);
    lv_obj_remove_style_all(grid);
    lv_obj_set_size(grid, 296, 132);
    lv_obj_set_flex_flow(grid, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_row(grid, 10, 0);
    lv_obj_set_style_pad_column(grid, 10, 0);

    for (int i = 0; i < 4; i++) {
        lv_obj_t *b = lv_button_create(grid);
        lv_obj_set_size(b, 143, native_btn_h(56));
        lv_obj_set_style_bg_color(b, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_border_color(b, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(b, 1, 0);
        lv_obj_set_style_radius(b, 14, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_add_event_cb(b, __on_quick_site_click, LV_EVENT_CLICKED, (void *)presets[i].url);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, presets[i].title);
        lv_obj_set_style_text_color(l, lv_color_hex(presets[i].col), 0);
        lv_obj_set_style_text_font(l, native_font_md(), 0);
        lv_obj_center(l);
    }

    sg_browser_quick_list = lv_obj_create(body);
    lv_obj_remove_style_all(sg_browser_quick_list);
    lv_obj_set_size(sg_browser_quick_list, 296, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(sg_browser_quick_list, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_row(sg_browser_quick_list, 8, 0);
    lv_obj_set_style_pad_column(sg_browser_quick_list, 8, 0);
    __refresh_browser_shortcuts();
}

/* ==================== Timers & Status Update ==================== */
static void __update_clocks(bool force)
{
    POSIX_TM_S tm;
    native_get_local_tm(&tm);
    uint32_t sec_key = (uint32_t)(tm.tm_hour * 3600 + tm.tm_min * 60 + tm.tm_sec);
    if (!force && sec_key == sg_last_clock_sec) {
        return;
    }
    sg_last_clock_sec = sec_key;

    char hm[24], hms[24], date_buf[48];
    native_format_clock(hm, sizeof(hm), &tm, false);
    native_format_clock(hms, sizeof(hms), &tm, true);

    static const char *wdays[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
    static const char *mons[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    int wd = (tm.tm_wday >= 0 && tm.tm_wday < 7) ? tm.tm_wday : 0;
    int mo = (tm.tm_mon >= 0 && tm.tm_mon < 12) ? tm.tm_mon : 0;
    snprintf(date_buf, sizeof(date_buf), "%s, %s %d %d", wdays[wd], mons[mo], tm.tm_mday, 1900 + tm.tm_year);

    if (g_native_os.lbl_top_time) {
        lv_label_set_text(g_native_os.lbl_top_time, hm);
    }
    if (sg_lbl_hero_time) {
        lv_label_set_text(sg_lbl_hero_time, hm);
    }
    if (sg_lbl_hero_date) {
        lv_label_set_text(sg_lbl_hero_date, date_buf);
    }
    if (sg_hero_secbar) {
        lv_anim_t sa;
        lv_anim_init(&sa);
        lv_anim_set_var(&sa, sg_hero_secbar);
        lv_anim_set_exec_cb(&sa, (lv_anim_exec_xcb_t)lv_obj_set_width);
        lv_anim_set_values(&sa, 3, (int32_t)((302 * tm.tm_sec) / 60) + 4);
        lv_anim_set_time(&sa, 950);
        lv_anim_set_path_cb(&sa, lv_anim_path_linear);
        lv_anim_start(&sa);
    }
}

static void __refresh_pill(void)
{
    if (!g_native_os.lbl_pill || !g_native_os.pill_status) {
        return;
    }
    native_os_prefs_t *p = &g_native_os.prefs;
    if (g_native_os.toast_ticks > 0) {
        g_native_os.toast_ticks--;
        lv_label_set_text(g_native_os.lbl_pill, g_native_os.toast_msg);
        lv_obj_set_style_bg_color(g_native_os.pill_status, lv_color_hex(p->c_accent), 0);
        lv_obj_set_style_text_color(g_native_os.lbl_pill, lv_color_hex(0xFFFFFF), 0);
        return;
    }
    if (g_native_os.bg_timer_running && g_native_os.bg_timer_left_sec > 0) {
        int32_t s = g_native_os.bg_timer_left_sec;
        lv_label_set_text_fmt(g_native_os.lbl_pill, "%02d:%02d", (int)(s / 60), (int)(s % 60));
        lv_obj_set_style_bg_color(g_native_os.pill_status, lv_color_hex(p->c_amber), 0);
        lv_obj_set_style_text_color(g_native_os.lbl_pill, lv_color_hex(0x000000), 0);
        return;
    }
    bool ws_ok = (strstr(g_native_os.ws_state, "Connected") != NULL ||
                  strstr(g_native_os.ws_state, "Online") != NULL);
    lv_label_set_text(g_native_os.lbl_pill, ws_ok ? "Altare Sync" : "Native OS");
    lv_obj_set_style_bg_color(g_native_os.pill_status, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_text_color(g_native_os.lbl_pill,
                                lv_color_hex(ws_ok ? p->c_green : p->c_muted), 0);
}

static void __on_1s_timer(lv_timer_t *t)
{
    LV_UNUSED(t);
    if (!g_native_os.root || lv_obj_has_flag(g_native_os.root, LV_OBJ_FLAG_HIDDEN)) {
        return;
    }
    __update_clocks(false);
    native_apps_tick_1s();
    __refresh_pill();
}

static void __on_anim_timer(lv_timer_t *t)
{
    LV_UNUSED(t);
    if (!g_native_os.root || lv_obj_has_flag(g_native_os.root, LV_OBJ_FLAG_HIDDEN)) {
        return;
    }
    native_apps_tick_anim();
}

void native_rebuild_current_theme(void)
{
    native_theme_refresh_colors();
    native_os_prefs_t *p = &g_native_os.prefs;

    if (g_native_os.root) {
        lv_obj_set_style_bg_color(g_native_os.root, lv_color_hex(p->c_bg), 0);
    }
    if (g_native_os.topbar) {
        lv_obj_set_style_bg_color(g_native_os.topbar, lv_color_hex(p->c_surface), 0);
    }
    if (g_native_os.lbl_top_time) {
        lv_obj_set_style_text_color(g_native_os.lbl_top_time, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(g_native_os.lbl_top_time, native_font_sm(), 0);
    }
    if (g_native_os.app_stage) {
        lv_obj_set_style_bg_color(g_native_os.app_stage, lv_color_hex(p->c_bg), 0);
    }

    __build_home_page();
    __build_settings_page();
    __build_setup_page();
    __build_browser_launcher_page();
    native_apps_build_all();
    __update_clocks(true);
    __refresh_pill();
}

/* ==================== Public API ==================== */
lv_obj_t *tuya_os_native_ui_init(lv_obj_t *parent_screen, const tuya_os_native_cb_t *cb)
{
    memset(&g_native_os, 0, sizeof(g_native_os));
    if (cb) {
        g_native_os.cb = *cb;
    }
    g_native_os.prefs.dark_theme = true;
    g_native_os.prefs.time_24h = false;
    g_native_os.prefs.tz_sec = 19800; /* +05:30 IST default */
    g_native_os.prefs.font_scale = 0;
    g_native_os.prefs.btn_scale = 0;
    g_native_os.prefs.volume = 85;
    g_native_os.prefs.brightness = 90;
    g_native_os.prefs.sound_fx = true;
    g_native_os.prefs.auto_speak_ai = true;
    snprintf(g_native_os.wifi_ip, sizeof(g_native_os.wifi_ip), "--");
    snprintf(g_native_os.ws_state, sizeof(g_native_os.ws_state), "Offline");
    snprintf(g_native_os.ai_state, sizeof(g_native_os.ai_state), "Idle");

    /* Seed default shortcuts */
    g_native_os.shortcut_cnt = 4;
    snprintf(g_native_os.shortcuts[0].title, 24, "Google");
    snprintf(g_native_os.shortcuts[0].url, 128, "https://www.google.com");
    snprintf(g_native_os.shortcuts[1].title, 24, "Wikipedia");
    snprintf(g_native_os.shortcuts[1].url, 128, "https://en.m.wikipedia.org");
    snprintf(g_native_os.shortcuts[2].title, 24, "Hacker News");
    snprintf(g_native_os.shortcuts[2].url, 128, "https://news.ycombinator.com");
    snprintf(g_native_os.shortcuts[3].title, 24, "GitHub");
    snprintf(g_native_os.shortcuts[3].url, 128, "https://github.com/trending");

    native_theme_refresh_colors();
    native_os_prefs_t *p = &g_native_os.prefs;

    lv_obj_t *root = lv_obj_create(parent_screen);
    lv_obj_remove_style_all(root);
    lv_obj_set_size(root, 320, 480);
    lv_obj_set_pos(root, 0, 0);
    lv_obj_set_style_bg_color(root, lv_color_hex(p->c_bg), 0);
    lv_obj_set_style_bg_grad_color(root, lv_color_hex(p->dark_theme ? 0x0D1119 : 0xE9EEF6), 0);
    lv_obj_set_style_bg_grad_dir(root, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_opa(root, LV_OPA_COVER, 0);
    g_native_os.root = root;

    /* Status Bar */
    lv_obj_t *tb = lv_obj_create(root);
    lv_obj_remove_style_all(tb);
    lv_obj_set_size(tb, 320, 30);
    lv_obj_set_pos(tb, 0, 0);
    lv_obj_set_style_bg_color(tb, lv_color_hex(p->c_bg), 0);
    lv_obj_set_style_bg_opa(tb, LV_OPA_90, 0);
    g_native_os.topbar = tb;

    g_native_os.lbl_top_time = lv_label_create(tb);
    lv_label_set_text(g_native_os.lbl_top_time, "12:00");
    lv_obj_set_style_text_color(g_native_os.lbl_top_time, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(g_native_os.lbl_top_time, native_font_md(), 0);
    lv_obj_align(g_native_os.lbl_top_time, LV_ALIGN_LEFT_MID, 14, 0);

    g_native_os.pill_status = lv_obj_create(tb);
    lv_obj_remove_style_all(g_native_os.pill_status);
    lv_obj_set_size(g_native_os.pill_status, 124, 20);
    lv_obj_align(g_native_os.pill_status, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(g_native_os.pill_status, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_bg_opa(g_native_os.pill_status, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(g_native_os.pill_status, 10, 0);

    g_native_os.lbl_pill = lv_label_create(g_native_os.pill_status);
    lv_label_set_text(g_native_os.lbl_pill, "Native OS");
    lv_obj_set_style_text_color(g_native_os.lbl_pill, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(g_native_os.lbl_pill, &lv_font_montserrat_12, 0);
    lv_obj_center(g_native_os.lbl_pill);

    g_native_os.lbl_top_net = lv_label_create(tb);
    lv_label_set_text(g_native_os.lbl_top_net, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(g_native_os.lbl_top_net, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(g_native_os.lbl_top_net, &lv_font_montserrat_14, 0);
    lv_obj_align(g_native_os.lbl_top_net, LV_ALIGN_RIGHT_MID, -14, 0);

    /* App Stage */
    g_native_os.app_stage = lv_obj_create(root);
    lv_obj_remove_style_all(g_native_os.app_stage);
    lv_obj_set_size(g_native_os.app_stage, 320, 450);
    lv_obj_set_pos(g_native_os.app_stage, 0, 30);
    lv_obj_set_style_bg_color(g_native_os.app_stage, lv_color_hex(p->c_bg), 0);
    lv_obj_set_style_bg_opa(g_native_os.app_stage, LV_OPA_TRANSP, 0);

    native_rebuild_current_theme();
    tuya_os_native_ui_open_app(TUYA_OS_APP_HOME);

    sg_timer_1s = lv_timer_create(__on_1s_timer, 1000, NULL);
    sg_timer_anim = lv_timer_create(__on_anim_timer, 33, NULL);
    return root;
}

void tuya_os_native_ui_set_visible(bool visible)
{
    if (!g_native_os.root) {
        return;
    }
    if (visible) {
        lv_obj_clear_flag(g_native_os.root, LV_OBJ_FLAG_HIDDEN);
        lv_obj_invalidate(g_native_os.root);
    } else {
        lv_obj_add_flag(g_native_os.root, LV_OBJ_FLAG_HIDDEN);
    }
}

void tuya_os_native_ui_open_app(tuya_os_app_id_t app)
{
    if (app >= 12) {
        return;
    }
    g_native_os.active_app = app;
    for (int i = 0; i < 12; i++) {
        if (g_native_os.pages[i]) {
            if (i == (int)app) {
                lv_obj_clear_flag(g_native_os.pages[i], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_add_flag(g_native_os.pages[i], LV_OBJ_FLAG_HIDDEN);
            }
        }
    }
    if (g_native_os.pages[app] && app != TUYA_OS_APP_HOME) {
        __fade_in(g_native_os.pages[app], 170);
    }
    if (app == TUYA_OS_APP_BROWSER_LAUNCHER) {
        __refresh_browser_shortcuts();
    }
    native_apps_on_enter(app);
}

void tuya_os_native_ui_set_status(const char *wifi_ip, const char *bridge_url,
                                  const char *ws_state, const char *ai_state)
{
    if (wifi_ip) {
        snprintf(g_native_os.wifi_ip, sizeof(g_native_os.wifi_ip), "%s", wifi_ip);
    }
    if (bridge_url && bridge_url[0]) {
        snprintf(g_native_os.bridge_url, sizeof(g_native_os.bridge_url), "%s", bridge_url);
    }
    if (ws_state) {
        snprintf(g_native_os.ws_state, sizeof(g_native_os.ws_state), "%s", ws_state);
    }
    if (ai_state) {
        snprintf(g_native_os.ai_state, sizeof(g_native_os.ai_state), "%s", ai_state);
        native_apps_on_ai_state(ai_state);
    }

    native_os_prefs_t *p = &g_native_os.prefs;
    bool has_ip = (strcmp(g_native_os.wifi_ip, "--") != 0 && g_native_os.wifi_ip[0] != '\0');
    bool ws_ok = (strstr(g_native_os.ws_state, "Connected") != NULL);
    if (g_native_os.lbl_top_net) {
        lv_obj_set_style_text_color(g_native_os.lbl_top_net,
                                    lv_color_hex(ws_ok ? p->c_green : (has_ip ? p->c_amber : p->c_muted)), 0);
    }
    if (sg_lbl_hero_sub) {
        lv_label_set_text_fmt(sg_lbl_hero_sub, "%s • %s",
                              has_ip ? g_native_os.wifi_ip : "No Wi-Fi",
                              g_native_os.ws_state);
    }
    if (sg_lbl_setup_net) {
        lv_label_set_text_fmt(sg_lbl_setup_net, "IP: %s | WS: %s",
                              g_native_os.wifi_ip, g_native_os.ws_state);
    }
    if (sg_lbl_devinfo) {
        lv_label_set_text_fmt(sg_lbl_devinfo, "IP: %s\nWS: %s\nSRAM Heap: %d KB",
                              g_native_os.wifi_ip, g_native_os.ws_state,
                              tal_system_get_free_heap_size() / 1024);
    }
    __refresh_pill();
}

void tuya_os_native_ui_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count)
{
    uint32_t n = (count > TUYA_OS_MAX_WIFI_AP) ? TUYA_OS_MAX_WIFI_AP : count;
    g_native_os.wifi_cnt = n;
    for (uint32_t i = 0; i < n; i++) {
        snprintf(g_native_os.wifi_aps[i].ssid, sizeof(g_native_os.wifi_aps[i].ssid),
                 "%s", (ssids && ssids[i]) ? ssids[i] : "");
        g_native_os.wifi_aps[i].rssi = rssis ? rssis[i] : -80;
    }
    __refresh_setup_wifi_list();
    native_apps_on_wifi_updated();
}

void tuya_os_native_ui_set_ble_list(const tuya_os_ble_dev_t *devs, uint32_t count)
{
    uint32_t n = (count > TUYA_OS_BLE_MAX_DEVS) ? TUYA_OS_BLE_MAX_DEVS : count;
    g_native_os.ble_cnt = n;
    if (n > 0 && devs) {
        memcpy(g_native_os.ble_devs, devs, n * sizeof(tuya_os_ble_dev_t));
    }
    native_apps_on_ble_updated();
}

void tuya_os_native_ui_set_bridge_input(const char *url)
{
    if (!url) {
        return;
    }
    snprintf(g_native_os.bridge_url, sizeof(g_native_os.bridge_url), "%s", url);
    if (sg_ta_bridge) {
        lv_textarea_set_text(sg_ta_bridge, url);
    }
}

void tuya_os_native_ui_on_ai_text(bool is_user, const char *text)
{
    native_apps_on_ai_text(is_user, text);
}

void tuya_os_native_ui_on_news(const char *json_payload)
{
    native_apps_on_news(json_payload);
}

static bool __json_extract_str(const char *json, const char *key, char *out, size_t max_len)
{
    char pat[48];
    snprintf(pat, sizeof(pat), "\"%s\":\"", key);
    const char *p = strstr(json, pat);
    if (!p) {
        return false;
    }
    p += strlen(pat);
    size_t i = 0;
    while (*p && *p != '"' && i + 1 < max_len) {
        if (*p == '\\' && *(p + 1)) {
            p++;
        }
        out[i++] = *p++;
    }
    out[i] = '\0';
    return true;
}

static bool __json_extract_int(const char *json, const char *key, int64_t *out)
{
    char pat[48];
    snprintf(pat, sizeof(pat), "\"%s\":", key);
    const char *p = strstr(json, pat);
    if (!p) {
        return false;
    }
    p += strlen(pat);
    while (*p == ' ') {
        p++;
    }
    if (*p == '-' || (*p >= '0' && *p <= '9')) {
        *out = strtoll(p, NULL, 10);
        return true;
    }
    return false;
}

static void __parse_shortcuts_json(const char *json)
{
    const char *p = strstr(json, "\"shortcuts\":[");
    if (!p) {
        return;
    }
    p += 13;
    uint32_t n = 0;
    while (n < TUYA_OS_MAX_SHORTCUTS) {
        const char *close = strchr(p, ']');
        const char *obj = strstr(p, "{\"name\":\"");
        if (!obj || (close && obj > close)) {
            break;
        }
        obj += 9;
        char name[sizeof(g_native_os.shortcuts[0].title)];
        size_t i = 0;
        while (*obj && *obj != '"' && i + 1 < sizeof(name)) {
            if (*obj == '\\' && *(obj + 1)) {
                obj++;
            }
            name[i++] = *obj++;
        }
        name[i] = '\0';

        const char *up = strstr(obj, "\"url\":\"");
        if (!up) {
            break;
        }
        up += 7;
        char url[sizeof(g_native_os.shortcuts[0].url)];
        i = 0;
        while (*up && *up != '"' && i + 1 < sizeof(url)) {
            if (*up == '\\' && *(up + 1)) {
                up++;
            }
            url[i++] = *up++;
        }
        url[i] = '\0';

        snprintf(g_native_os.shortcuts[n].title, sizeof(g_native_os.shortcuts[n].title), "%s", name);
        snprintf(g_native_os.shortcuts[n].url, sizeof(g_native_os.shortcuts[n].url), "%s", url);
        n++;
        p = up;
    }
    if (n > 0) {
        g_native_os.shortcut_cnt = n;
        __refresh_shortcuts_ui();
        __refresh_browser_shortcuts();
    }
}

void tuya_os_native_ui_on_sync(const char *json_payload)
{
    if (!json_payload) {
        return;
    }
    int64_t iv = 0;
    char sv[48];
    bool need_rebuild = false;

    if (__json_extract_int(json_payload, "epoch", &iv) && iv > 1700000000ll) {
        tal_time_set_posix((TIME_T)iv, 1);
    }
    if (__json_extract_int(json_payload, "tzSec", &iv)) {
        g_native_os.prefs.tz_sec = (int32_t)iv;
        tal_time_set_time_zone_seconds((int)iv);
    }
    if (__json_extract_str(json_payload, "timeFormat", sv, sizeof(sv))) {
        g_native_os.prefs.time_24h = (strcmp(sv, "24") == 0);
    }
    if (__json_extract_int(json_payload, "fontScale", &iv)) {
        uint8_t ns = (iv >= 125) ? 2 : (iv >= 110 ? 1 : 0);
        if (ns != g_native_os.prefs.font_scale) {
            g_native_os.prefs.font_scale = ns;
            need_rebuild = true;
        }
    }
    if (__json_extract_str(json_payload, "theme", sv, sizeof(sv))) {
        bool dk = (strcmp(sv, "dark") == 0);
        if (dk != g_native_os.prefs.dark_theme) {
            g_native_os.prefs.dark_theme = dk;
            need_rebuild = true;
        }
    }
    __parse_shortcuts_json(json_payload);
    if (need_rebuild) {
        tuya_os_app_id_t cur = g_native_os.active_app;
        native_rebuild_current_theme();
        tuya_os_native_ui_open_app(cur);
    }
    __update_clocks(true);
}

void tuya_os_native_ui_show_toast(const char *msg)
{
    if (!msg) {
        return;
    }
    snprintf(g_native_os.toast_msg, sizeof(g_native_os.toast_msg), "%s", msg);
    g_native_os.toast_ticks = 3;
    __refresh_pill();
    if (g_native_os.pill_status) {
        __press_anim(g_native_os.pill_status, 200, 256, 220);
    }
}

void tuya_os_native_ui_sync_hw(int volume, bool muted, int brightness, bool led_on)
{
    g_native_os.prefs.volume = volume;
    g_native_os.prefs.muted = muted;
    g_native_os.prefs.brightness = brightness;
    g_native_os.prefs.led_on = led_on;
    if (sg_sld_vol) {
        lv_slider_set_value(sg_sld_vol, volume, LV_ANIM_OFF);
    }
    if (sg_lbl_vol) {
        lv_label_set_text_fmt(sg_lbl_vol, "%d%%", volume);
    }
    if (sg_sw_mute) {
        if (muted) {
            lv_obj_add_state(sg_sw_mute, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(sg_sw_mute, LV_STATE_CHECKED);
        }
    }
    if (sg_sld_bri) {
        lv_slider_set_value(sg_sld_bri, brightness, LV_ANIM_OFF);
    }
    if (sg_lbl_bri) {
        lv_label_set_text_fmt(sg_lbl_bri, "%d%%", brightness);
    }
    if (sg_sw_led) {
        if (led_on) {
            lv_obj_add_state(sg_sw_led, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(sg_sw_led, LV_STATE_CHECKED);
        }
    }
    if (sg_lbl_led_badge) {
        lv_label_set_text(sg_lbl_led_badge, led_on ? "LED ON" : "LED OFF");
    }
}
