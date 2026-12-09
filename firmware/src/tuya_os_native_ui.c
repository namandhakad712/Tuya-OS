/**
 * @file tuya_os_native_ui.c
 * @brief Tuya Home OS shell: chrome, home, lock, settings, setup + screen stack
 */

#include "tuya_os_native_priv.h"

static lv_obj_t *sg_home_pager;
static lv_obj_t *sg_home_dot[2];
static lv_obj_t *sg_hero_canvas;
static lv_obj_t *sg_hero_clock;
static lv_obj_t *sg_hero_date;
static lv_obj_t *sg_hero_rssi;
static lv_obj_t *sg_stats_lbl[3];
static lv_obj_t *sg_lock_canvas;
static lv_obj_t *sg_lock_clock;
static lv_obj_t *sg_lock_date;
static lv_obj_t *sg_lock_timer_pill;
static lv_obj_t *sg_setup_wifi_list;
static lv_obj_t *sg_setup_net;
static lv_obj_t *sg_ta_bridge;
static lv_obj_t *sg_sw_dark;
static lv_obj_t *sg_sw_24h;
static lv_obj_t *sg_sw_sound;
static lv_obj_t *sg_sld_bri;
static lv_obj_t *sg_lbl_bri;
static lv_obj_t *sg_mem_bar;
static lv_obj_t *sg_mem_lbl;

static lv_timer_t *sg_tick_1s;
static lv_timer_t *sg_tick_anim;
static uint32_t    sg_last_sec = 0xFFFFFFFFu;
static uint32_t    sg_anim_ms  = 0;

static void build_home(void);
static void build_lock(void);
static void build_settings(void);
static void build_setup(void);
static void rebuild_theme_async(void);
static void rebuild_lock_async(void);

/* ================= Time ================= */
static uint8_t calc_wday(int y, int m, int d)
{
    static const int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    if (m < 3) {
        y -= 1;
    }
    return (uint8_t)((y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7);
}

static void epoch_tm(int64_t sec, POSIX_TM_S *o)
{
    if (sec < 0) sec = 0;
    int64_t days = sec / 86400;
    int64_t rem  = sec % 86400;
    o->tm_hour = (int)(rem / 3600);
    rem %= 3600;
    o->tm_min = (int)(rem / 60);
    o->tm_sec = (int)(rem % 60);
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
    o->tm_year = (int)(y - 1900);
    o->tm_mon  = (int)(m - 1);
    o->tm_mday = (int)d;
    o->tm_wday = calc_wday((int)y, (int)m, (int)d);
}

void os_get_local_tm(POSIX_TM_S *out)
{
    if (!out) return;
    TIME_T now = tal_time_get_posix();
    if (now < 1700000000) {
        uint32_t up = (uint32_t)(tal_system_get_millisecond() / 1000u);
        epoch_tm(1733659200ll + (int64_t)up + g_os.th.tz_sec, out);
        return;
    }
    epoch_tm((int64_t)now + g_os.th.tz_sec, out);
}

void os_format_clock(char *buf, size_t len, const POSIX_TM_S *tm, bool secs)
{
    int h = tm->tm_hour;
    if (g_os.th.time_24h) {
        if (secs) snprintf(buf, len, "%02d:%02d:%02d", h, tm->tm_min, tm->tm_sec);
        else snprintf(buf, len, "%02d:%02d", h, tm->tm_min);
    } else {
        const char *ap = (h >= 12) ? "PM" : "AM";
        int h12 = h % 12;
        if (h12 == 0) h12 = 12;
        if (secs) snprintf(buf, len, "%d:%02d:%02d %s", h12, tm->tm_min, tm->tm_sec, ap);
        else snprintf(buf, len, "%d:%02d %s", h12, tm->tm_min, ap);
    }
}

/* ================= Toasts / chrome ================= */
void os_toast(const char *msg)
{
    if (!msg) return;
    snprintf(g_os.toast_msg, sizeof(g_os.toast_msg), "%s", msg);
    g_os.toast_ticks = 3;
    if (g_os.lbl_island) {
        lv_label_set_text(g_os.lbl_island, msg);
    }
    if (g_os.island) {
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, g_os.island);
        lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_width);
        lv_anim_set_values(&a, 120, 168);
        lv_anim_set_time(&a, 150);
        lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
        lv_anim_start(&a);
    }
}

static void refresh_island(void)
{
    if (!g_os.lbl_island) return;
    if (g_os.toast_ticks > 0) {
        g_os.toast_ticks--;
        lv_label_set_text(g_os.lbl_island, g_os.toast_msg);
        return;
    }
    if (g_os.timer_run && g_os.timer_left > 0) {
        int s = (int)g_os.timer_left;
        lv_label_set_text_fmt(g_os.lbl_island, "FOCUS %02d:%02d", s / 60, s % 60);
        return;
    }
    bool ws = strstr(g_os.ws_state, "Connected") != NULL;
    lv_label_set_text(g_os.lbl_island, ws ? "Altare Sync" : "Native OS");
}

static void on_lock_click(lv_event_t *e)
{
    (void)e;
    tuya_os_native_ui_open_app(TUYA_OS_APP_LOCK);
}

static void on_theme_tile(lv_event_t *e)
{
    (void)e;
    g_os.th.dark = !g_os.th.dark;
    os_defer(rebuild_theme_async);
}

static void on_app_click(lv_event_t *e)
{
    tuya_os_app_id_t id = (tuya_os_app_id_t)(intptr_t)lv_event_get_user_data(e);
    tuya_os_native_ui_open_app(id);
}

/* ================= Shared app shell ================= */
static void on_home_btn(lv_event_t *e)
{
    (void)e;
    tuya_os_native_ui_open_app(TUYA_OS_APP_HOME);
}

lv_obj_t *app_shell(tuya_os_app_id_t id, const char *title, const char *right_txt, lv_event_cb_t right_cb)
{
    os_theme_t *t = &g_os.th;
    if (g_os.pages[id]) {
        lv_obj_del(g_os.pages[id]);
        g_os.pages[id] = NULL;
    }
    lv_obj_t *page = lv_obj_create(g_os.stage);
    lv_obj_remove_style_all(page);
    lv_obj_set_size(page, 320, 430);
    lv_obj_set_pos(page, 0, 0);
    lv_obj_set_style_bg_color(page, lv_color_hex(t->c_bg), 0);
    lv_obj_set_style_bg_opa(page, LV_OPA_COVER, 0);
    lv_obj_add_flag(page, LV_OBJ_FLAG_HIDDEN);
    g_os.pages[id] = page;

    lv_obj_t *back = ui_bracket(page, "[ HOME ]", on_home_btn);
    lv_obj_set_pos(back, 9, 7);

    lv_obj_t *ttl = ui_label(page, title, F_body(), t->c_ink);
    lv_obj_align(ttl, LV_ALIGN_TOP_MID, 0, 8);

    if (right_txt && right_cb) {
        lv_obj_t *rb = ui_btn_jet(page, right_txt);
        lv_obj_align(rb, LV_ALIGN_TOP_RIGHT, -9, 5);
        lv_obj_add_event_cb(rb, right_cb, LV_EVENT_CLICKED, NULL);
    }

    lv_obj_t *body = lv_obj_create(page);
    lv_obj_remove_style_all(body);
    lv_obj_set_size(body, 320, 396);
    lv_obj_set_pos(body, 0, 34);
    lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_OFF);
    return body;
}

/* ================= Keyboard overlay ================= */
static void kb_event(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY) {
        const char *txt = lv_textarea_get_text(g_os.kb_ta);
        char copy[192];
        snprintf(copy, sizeof(copy), "%s", txt ? txt : "");
        void (*cb)(const char *, void *) = g_os.kb_cb;
        void *ud = g_os.kb_ud;
        lv_obj_add_flag(g_os.kb_wrap, LV_OBJ_FLAG_HIDDEN);
        g_os.kb_cb = NULL;
        if (cb) cb(copy, ud);
    } else if (code == LV_EVENT_CANCEL) {
        lv_obj_add_flag(g_os.kb_wrap, LV_OBJ_FLAG_HIDDEN);
        g_os.kb_cb = NULL;
    }
}

void app_open_kbd(const char *title, const char *initial, bool password,
                  void (*cb)(const char *text, void *ud), void *ud)
{
    os_theme_t *t = &g_os.th;
    if (!g_os.kb_wrap) {
        lv_obj_t *wrap = lv_obj_create(g_os.root);
        lv_obj_remove_style_all(wrap);
        lv_obj_set_size(wrap, 320, 480);
        lv_obj_set_pos(wrap, 0, 0);
        lv_obj_set_style_bg_color(wrap, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(wrap, LV_OPA_70, 0);

        lv_obj_t *card = lv_obj_create(wrap);
        lv_obj_remove_style_all(card);
        lv_obj_set_size(card, 300, 132);
        lv_obj_align(card, LV_ALIGN_TOP_MID, 0, 56);
        ui_card(card);
        lv_obj_set_style_pad_all(card, 12, 0);

        lv_obj_t *l = ui_label(card, "Input", F_body(), t->c_ink);
        lv_obj_set_pos(l, 0, 0);
        g_os.kb_title = l;

        lv_obj_t *ta = lv_textarea_create(card);
        lv_obj_set_size(ta, 276, 44);
        lv_obj_set_pos(ta, 0, 30);
        lv_textarea_set_one_line(ta, true);
        lv_obj_set_style_bg_color(ta, lv_color_hex(t->c_subtle), 0);
        lv_obj_set_style_text_color(ta, lv_color_hex(t->c_ink), 0);
        lv_obj_set_style_border_color(ta, lv_color_hex(t->c_accent), 0);
        lv_obj_set_style_border_width(ta, 1, 0);
        lv_obj_set_style_radius(ta, 8, 0);
        lv_obj_set_style_text_font(ta, F_body(), 0);
        g_os.kb_ta = ta;

        lv_obj_t *hint = ui_label(card, "OK to submit · X to cancel", F_micro(), t->c_muted);
        lv_obj_align(hint, LV_ALIGN_BOTTOM_LEFT, 0, 0);

        lv_obj_t *kb = lv_keyboard_create(wrap);
        lv_obj_set_size(kb, 320, 240);
        lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_add_event_cb(kb, kb_event, LV_EVENT_ALL, NULL);
        g_os.kb = kb;
        g_os.kb_wrap = wrap;
    }
    lv_label_set_text(g_os.kb_title, title ? title : "Input");
    lv_textarea_set_password_mode(g_os.kb_ta, password);
    lv_textarea_set_text(g_os.kb_ta, initial ? initial : "");
    g_os.kb_cb = cb;
    g_os.kb_ud = ud;
    lv_obj_clear_flag(g_os.kb_wrap, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(g_os.kb_wrap);
}

/* ================= Home ================= */
static void on_home_page(lv_event_t *e)
{
    if (g_os.pages[TUYA_OS_APP_HOME] && sg_home_pager) {
        int idx = (int)(intptr_t)lv_event_get_user_data(e);
        lv_obj_set_tile_id(sg_home_pager, (uint32_t)idx, 0, LV_ANIM_ON);
    }
}

static lv_obj_t *home_icon(lv_obj_t *parent, const char *glyph, const char *name,
                           uint32_t color, tuya_os_app_id_t id, int32_t x, int32_t y)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *tile = lv_obj_create(parent);
    lv_obj_remove_style_all(tile);
    lv_obj_set_size(tile, 68, 78);
    lv_obj_set_pos(tile, x, y);
    lv_obj_set_style_bg_opa(tile, LV_OPA_TRANSP, 0);
    lv_obj_add_flag(tile, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(tile, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)id);
    ui_press(tile);

    lv_obj_t *sq = lv_obj_create(tile);
    lv_obj_remove_style_all(sq);
    lv_obj_set_size(sq, 54, 54);
    lv_obj_align(sq, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(sq, lv_color_hex(t->c_subtle), 0);
    lv_obj_set_style_bg_opa(sq, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(sq, lv_color_hex(t->c_hairline), 0);
    lv_obj_set_style_border_width(sq, 1, 0);
    lv_obj_set_style_radius(sq, 15, 0);
    lv_obj_clear_flag(sq, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *gl = ui_label(sq, glyph, &lv_font_montserrat_20, color);
    lv_obj_center(gl);

    lv_obj_t *nl = ui_label(tile, name, F_micro(), t->c_ink);
    lv_obj_align(nl, LV_ALIGN_BOTTOM_MID, 0, 0);
    return tile;
}

static void build_home(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *home = lv_obj_create(g_os.stage);
    lv_obj_remove_style_all(home);
    lv_obj_set_size(home, 320, 430);
    lv_obj_set_pos(home, 0, 0);
    lv_obj_set_style_bg_color(home, lv_color_hex(t->c_bg), 0);
    lv_obj_set_style_bg_opa(home, LV_OPA_COVER, 0);
    g_os.pages[TUYA_OS_APP_HOME] = home;

    sg_home_pager = lv_tileview_create(home);
    lv_obj_set_size(sg_home_pager, 320, 340);
    lv_obj_set_pos(sg_home_pager, 0, 0);
    lv_obj_set_style_bg_opa(sg_home_pager, LV_OPA_TRANSP, 0);
    lv_obj_set_scrollbar_mode(sg_home_pager, LV_SCROLLBAR_MODE_OFF);

    lv_obj_t *p0 = lv_tileview_add_tile(sg_home_pager, 0, 0, LV_DIR_RIGHT);
    lv_obj_t *p1 = lv_tileview_add_tile(sg_home_pager, 1, 0, LV_DIR_LEFT);
    lv_obj_set_style_pad_all(p0, 0, 0);
    lv_obj_set_style_pad_all(p1, 0, 0);
    lv_obj_set_scrollbar_mode(p0, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollbar_mode(p1, LV_SCROLLBAR_MODE_OFF);

    /* Hero card with procedural halftone wave */
    lv_obj_t *hero = lv_obj_create(p0);
    lv_obj_remove_style_all(hero);
    lv_obj_set_size(hero, 298, 128);
    lv_obj_set_pos(hero, 11, 4);
    ui_card(hero);
    lv_obj_set_style_clip_corner(hero, true, 0);
    lv_obj_set_style_pad_all(hero, 0, 0);

    sg_hero_canvas = ui_canvas(hero, 296, 126);
    if (sg_hero_canvas) {
        lv_obj_set_pos(sg_hero_canvas, 1, 1);
        cv_wave(sg_hero_canvas, 0);
    }

    sg_hero_date = ui_label(hero, "TUE 08 DEC", F_micro(), t->c_accent);
    lv_obj_set_pos(sg_hero_date, 10, 8);

    sg_hero_rssi = ui_label(hero, "T5 • ONLINE", F_micro(), t->c_secondary);
    lv_obj_align(sg_hero_rssi, LV_ALIGN_TOP_RIGHT, -10, 8);

    sg_hero_clock = ui_label(hero, "20:22", F_display(), t->c_ink);
    lv_obj_set_pos(sg_hero_clock, 10, 70);

    lv_obj_t *swipe = ui_label(hero, "SWIPE " LV_SYMBOL_RIGHT, F_micro(), t->c_secondary);
    lv_obj_align(swipe, LV_ALIGN_BOTTOM_RIGHT, -10, -10);

    /* Page 1 icons */
    home_icon(p0, LV_SYMBOL_BELL,     "Timer",    t->c_accent,  TUYA_OS_APP_TIMER,    11,  138);
    home_icon(p0, LV_SYMBOL_LIST,     "Calendar", t->c_coral,   TUYA_OS_APP_CALENDAR, 85,  138);
    home_icon(p0, LV_SYMBOL_WIFI,     "RF Radar", t->c_accent,  TUYA_OS_APP_RADAR,    159, 138);
    home_icon(p0, LV_SYMBOL_POWER,    "PCB LED",  t->c_emerald, TUYA_OS_APP_PCB,      233, 138);
    home_icon(p0, LV_SYMBOL_GPS,      "Browser",  t->c_accent,  TUYA_OS_APP_BROWSER,  11,  218);
    home_icon(p0, LV_SYMBOL_EDIT,     "Paint",    t->c_coral,   TUYA_OS_APP_PAINT,    85,  218);
    home_icon(p0, LV_SYMBOL_FILE,     "Notes",    t->c_ochre,   TUYA_OS_APP_NOTES,    159, 218);
    home_icon(p0, LV_SYMBOL_PLUS,     "Calc",     t->c_ink,     TUYA_OS_APP_CALC,     233, 218);

    /* Page 2: news hero + utilities */
    lv_obj_t *news = lv_obj_create(p1);
    lv_obj_remove_style_all(news);
    lv_obj_set_size(news, 298, 128);
    lv_obj_set_pos(news, 11, 4);
    ui_card(news);
    lv_obj_add_flag(news, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(news, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)TUYA_OS_APP_NEWS);
    ui_press(news);

    lv_obj_t *nt = ui_label(news, "MORNING BRIEFING", F_micro(), t->c_accent);
    lv_obj_set_pos(nt, 10, 8);
    lv_obj_t *head = ui_label(news,
                              (g_os.news_cnt > 0) ? g_os.news[0].title : "Tap to sync live headlines",
                              F_title(), t->c_ink);
    lv_obj_set_width(head, 264);
    lv_label_set_long_mode(head, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(head, 10, 30);

    home_icon(p1, LV_SYMBOL_IMAGE,    "News",     t->c_ink,     TUYA_OS_APP_NEWS,     11,  138);
    home_icon(p1, LV_SYMBOL_HOME,     "Dimmer",   t->c_ochre,   TUYA_OS_APP_ROOM,     85,  138);
    home_icon(p1, LV_SYMBOL_TINT,     "Climate",  t->c_coral,   TUYA_OS_APP_CLIMATE,  159, 138);
    home_icon(p1, LV_SYMBOL_CHARGE,   "Energy",   t->c_emerald, TUYA_OS_APP_ENERGY,   233, 138);
    home_icon(p1, LV_SYMBOL_EYE_OPEN, "Lock BG",  t->c_accent,  TUYA_OS_APP_LOCK,     11,  218);
    home_icon(p1, LV_SYMBOL_SETTINGS, "Settings", t->c_secondary, TUYA_OS_APP_SETTINGS, 85, 218);
    home_icon(p1, LV_SYMBOL_AUDIO,    "Rabbit AI", t->c_accent, TUYA_OS_APP_AI,       159, 218);
    lv_obj_t *thm = home_icon(p1, LV_SYMBOL_REFRESH, "Theme", t->c_muted, (tuya_os_app_id_t)99, 233, 218);
    lv_obj_clear_flag(thm, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(thm, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(thm, on_theme_tile, LV_EVENT_CLICKED, NULL);

    /* Dots */
    for (int i = 0; i < 2; i++) {
        sg_home_dot[i] = lv_obj_create(home);
        lv_obj_remove_style_all(sg_home_dot[i]);
        lv_obj_set_size(sg_home_dot[i], i == 0 ? 16 : 6, 6);
        lv_obj_set_pos(sg_home_dot[i], i == 0 ? 142 : 166, 304);
        lv_obj_set_style_radius(sg_home_dot[i], 3, 0);
        lv_obj_set_style_bg_color(sg_home_dot[i], lv_color_hex(i == 0 ? t->c_accent : t->c_hairline), 0);
        lv_obj_set_style_bg_opa(sg_home_dot[i], LV_OPA_COVER, 0);
    }

    /* Stats strip */
    lv_obj_t *stats = lv_obj_create(home);
    lv_obj_remove_style_all(stats);
    lv_obj_set_size(stats, 298, 42);
    lv_obj_set_pos(stats, 11, 314);
    ui_subtle(stats);
    for (int i = 0; i < 3; i++) {
        sg_stats_lbl[i] = ui_label(stats, "--", F_micro(), t->c_secondary);
        lv_obj_set_pos(sg_stats_lbl[i], 10 + i * 96, 14);
    }

    /* Dock */
    lv_obj_t *dock = lv_obj_create(home);
    lv_obj_remove_style_all(dock);
    lv_obj_set_size(dock, 298, 40);
    lv_obj_set_pos(dock, 11, 364);
    ui_card(dock);
    lv_obj_set_style_radius(dock, 12, 0);
    lv_obj_set_style_pad_all(dock, 5, 0);

    lv_obj_t *ai = ui_btn_jet(dock, "Rabbit AI");
    lv_obj_set_size(ai, 100, 30);
    lv_obj_set_pos(ai, 6, 5);
    lv_obj_add_event_cb(ai, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)TUYA_OS_APP_AI);

    lv_obj_t *pcb = ui_btn_ghost(dock, "PCB");
    lv_obj_set_size(pcb, 56, 30);
    lv_obj_set_pos(pcb, 112, 5);
    lv_obj_add_event_cb(pcb, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)TUYA_OS_APP_PCB);

    lv_obj_t *rad = ui_btn_ghost(dock, "Radar");
    lv_obj_set_size(rad, 62, 30);
    lv_obj_set_pos(rad, 174, 5);
    lv_obj_add_event_cb(rad, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)TUYA_OS_APP_RADAR);

    lv_obj_t *set = ui_btn_ghost(dock, LV_SYMBOL_SETTINGS);
    lv_obj_set_size(set, 44, 30);
    lv_obj_set_pos(set, 242, 5);
    lv_obj_add_event_cb(set, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)TUYA_OS_APP_SETTINGS);

    for (int i = 0; i < 2; i++) {
        lv_obj_t *dot = sg_home_dot[i];
        lv_obj_add_flag(dot, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(dot, on_home_page, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
}

/* ================= Lock ================= */
static void on_lock_style(lv_event_t *e)
{
    (void)e;
    g_os.th.lock_bg = (uint8_t)((g_os.th.lock_bg + 1) % 5);
    os_defer(rebuild_lock_async);
}

static void on_unlock(lv_event_t *e)
{
    (void)e;
    tuya_os_native_ui_open_app(TUYA_OS_APP_HOME);
}

static void build_lock(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *page = lv_obj_create(g_os.stage);
    lv_obj_remove_style_all(page);
    lv_obj_set_size(page, 320, 430);
    lv_obj_set_pos(page, 0, -30);
    lv_obj_set_style_bg_color(page, lv_color_hex(t->c_bg), 0);
    lv_obj_set_style_bg_opa(page, LV_OPA_COVER, 0);
    lv_obj_add_flag(page, LV_OBJ_FLAG_HIDDEN);
    g_os.pages[TUYA_OS_APP_LOCK] = page;

    sg_lock_canvas = ui_canvas(page, 320, 460);
    lv_obj_set_pos(sg_lock_canvas, 0, 0);
    if (t->lock_bg == 1) {
        cv_thermal(sg_lock_canvas, 0);
    } else if (t->lock_bg == 2) {
        cv_globe(sg_lock_canvas, 0);
    } else if (t->lock_bg == 4 && g_os.lock_paint) {
        uint16_t *dst = (uint16_t *)lv_canvas_get_buf(sg_lock_canvas);
        if (dst) memcpy(dst, g_os.lock_paint, 320 * 430 * 2);
        lv_obj_invalidate(sg_lock_canvas);
    } else {
        cv_wave(sg_lock_canvas, 0);
    }

    lv_obj_t *style = ui_bracket(page, "[ Style ]", on_lock_style);
    lv_obj_align(style, LV_ALIGN_TOP_RIGHT, -10, 8);

    lv_obj_t *tk = ui_label(page, "T5-AI • HOME OS", F_micro(), 0xEDEDF2);
    lv_obj_set_pos(tk, 12, 10);

    lv_obj_t *date = ui_label(page, "TUESDAY • DEC 08", F_micro(), 0xE7E7EE);
    lv_obj_align(date, LV_ALIGN_TOP_MID, 0, 150);
    sg_lock_date = date;

    sg_lock_clock = ui_label(page, "20:22", F_hero(), 0xFFFFFF);
    lv_obj_align(sg_lock_clock, LV_ALIGN_TOP_MID, 0, 164);

    sg_lock_timer_pill = ui_label(page, "FOCUS 25:00", F_micro(), 0xFFFFFF);
    lv_obj_align(sg_lock_timer_pill, LV_ALIGN_TOP_MID, 0, 228);

    lv_obj_t *unlock = lv_button_create(page);
    lv_obj_remove_style_all(unlock);
    lv_obj_set_size(unlock, 292, 34);
    lv_obj_align(unlock, LV_ALIGN_BOTTOM_MID, 0, -18);
    lv_obj_set_style_bg_color(unlock, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(unlock, LV_OPA_40, 0);
    lv_obj_set_style_border_color(unlock, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_border_width(unlock, 1, 0);
    lv_obj_set_style_radius(unlock, 17, 0);
    ui_press(unlock);
    lv_obj_add_event_cb(unlock, on_unlock, LV_EVENT_CLICKED, NULL);
    lv_obj_t *ul = ui_label(unlock, "TAP TO UNLOCK", F_micro(), 0xFFFFFF);
    lv_obj_center(ul);
}

/* ================= Settings ================= */
static void on_dark_sw(lv_event_t *e)
{
    (void)e;
    g_os.th.dark = lv_obj_has_state(sg_sw_dark, LV_STATE_CHECKED);
    if (g_os.cb.on_setting_sync) g_os.cb.on_setting_sync("theme", g_os.th.dark ? "dark" : "light");
    os_defer(rebuild_theme_async);
}

static void on_24h_sw(lv_event_t *e)
{
    (void)e;
    g_os.th.time_24h = lv_obj_has_state(sg_sw_24h, LV_STATE_CHECKED);
    if (g_os.cb.on_setting_sync) g_os.cb.on_setting_sync("timeFormat", g_os.th.time_24h ? "24" : "12");
    sg_last_sec = 0xFFFFFFFFu;
}

static void on_sound_sw(lv_event_t *e)
{
    (void)e;
    g_os.th.sound = lv_obj_has_state(sg_sw_sound, LV_STATE_CHECKED);
}

static void on_bri_sl(lv_event_t *e)
{
    (void)e;
    int v = (int)lv_slider_get_value(sg_sld_bri);
    g_os.th.brightness = v;
    if (sg_lbl_bri) lv_label_set_text_fmt(sg_lbl_bri, "%d%%", v);
    if (g_os.cb.on_set_brightness) g_os.cb.on_set_brightness(v);
}

static void on_accent(lv_event_t *e)
{
    g_os.th.accent = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    if (g_os.cb.on_setting_sync) {
        const char *names[4] = { "cobalt", "coral", "emerald", "ochre" };
        g_os.cb.on_setting_sync("accent", names[g_os.th.accent]);
    }
    os_defer(rebuild_theme_async);
}

static void on_lock_edit(lv_event_t *e)
{
    (void)e;
    tuya_os_native_ui_open_app(TUYA_OS_APP_LOCK);
}

static void on_setup_open(lv_event_t *e)
{
    (void)e;
    tuya_os_native_ui_open_app(TUYA_OS_APP_SETUP);
}

static lv_obj_t *settings_card(lv_obj_t *body, const char *title, int32_t h)
{
    lv_obj_t *c = lv_obj_create(body);
    lv_obj_remove_style_all(c);
    lv_obj_set_size(c, 298, h);
    ui_card(c);
    lv_obj_set_style_pad_all(c, 10, 0);
    lv_obj_t *l = ui_card_title(c, title);
    lv_obj_set_pos(l, 0, 0);
    return c;
}

static void build_settings(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_SETTINGS, "Settings", "v3.0", NULL);
    lv_obj_set_scrollbar_mode(body, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 10, 0);
    lv_obj_set_style_pad_row(body, 8, 0);

    /* Appearance */
    lv_obj_t *c1 = settings_card(body, "APPEARANCE", 96);
    lv_obj_t *l1 = ui_label(c1, "Obsidian Dark Mode", F_body(), t->c_ink);
    lv_obj_set_pos(l1, 0, 24);
    sg_sw_dark = ui_switch(c1, t->dark, on_dark_sw);
    lv_obj_align(sg_sw_dark, LV_ALIGN_TOP_RIGHT, 0, 24);

    lv_obj_t *l2 = ui_label(c1, "Accent Ink", F_body(), t->c_ink);
    lv_obj_set_pos(l2, 0, 58);
    uint32_t acc[4] = { 0x6E82FF, 0xFF7B47, 0x22C55E, 0xEAB308 };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *sw = lv_button_create(c1);
        lv_obj_remove_style_all(sw);
        lv_obj_set_size(sw, 18, 18);
        lv_obj_align(sw, LV_ALIGN_TOP_RIGHT, -i * 24, 60);
        lv_obj_set_style_radius(sw, 9, 0);
        lv_obj_set_style_bg_color(sw, lv_color_hex(acc[i]), 0);
        lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, 0);
        lv_obj_set_style_border_width(sw, i == g_os.th.accent ? 2 : 0, 0);
        lv_obj_set_style_border_color(sw, lv_color_hex(t->c_ink), 0);
        lv_obj_add_event_cb(sw, on_accent, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        ui_press(sw);
    }

    /* Display & audio */
    lv_obj_t *c2 = settings_card(body, "DISPLAY & AUDIO", 128);
    lv_obj_t *bl = ui_label(c2, "ILI9488 Backlight", F_body(), t->c_ink);
    lv_obj_set_pos(bl, 0, 24);
    sg_lbl_bri = ui_label(c2, "90%", F_micro(), t->c_accent);
    lv_obj_align(sg_lbl_bri, LV_ALIGN_TOP_RIGHT, 0, 26);
    sg_sld_bri = ui_slider(c2, 35, 100, t->brightness);
    lv_obj_set_size(sg_sld_bri, 274, 14);
    lv_obj_set_pos(sg_sld_bri, 0, 50);
    lv_obj_add_event_cb(sg_sld_bri, on_bri_sl, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *s1 = ui_label(c2, "Touch Click Haptics", F_body(), t->c_ink);
    lv_obj_set_pos(s1, 0, 74);
    sg_sw_sound = ui_switch(c2, t->sound, on_sound_sw);
    lv_obj_align(sg_sw_sound, LV_ALIGN_TOP_RIGHT, 0, 74);

    lv_obj_t *s2 = ui_label(c2, "Lock Wallpaper", F_body(), t->c_ink);
    lv_obj_set_pos(s2, 0, 104);
    lv_obj_t *lb = ui_bracket(c2, "[ Edit ]", on_lock_edit);
    lv_obj_align(lb, LV_ALIGN_TOP_RIGHT, 0, 104);

    /* Connectivity */
    lv_obj_t *c3 = settings_card(body, "CONNECTIVITY", 108);
    lv_obj_t *w1 = ui_label(c3, "Wi-Fi 6 (2.4 GHz)", F_body(), t->c_ink);
    lv_obj_set_pos(w1, 0, 24);
    sg_setup_net = ui_label(c3, "Offline", F_micro(), t->c_accent);
    lv_obj_align(sg_setup_net, LV_ALIGN_TOP_RIGHT, 0, 27);

    lv_obj_t *br = ui_label(c3, "Altare Bridge", F_body(), t->c_ink);
    lv_obj_set_pos(br, 0, 54);
    lv_obj_t *bb = ui_bracket(c3, "[ Edit ]", on_setup_open);
    lv_obj_align(bb, LV_ALIGN_TOP_RIGHT, 0, 54);

    lv_obj_t *w2 = ui_label(c3, "24-Hour Clock", F_body(), t->c_ink);
    lv_obj_set_pos(w2, 0, 82);
    sg_sw_24h = ui_switch(c3, t->time_24h, on_24h_sw);
    lv_obj_align(sg_sw_24h, LV_ALIGN_TOP_RIGHT, 0, 82);

    /* Memory */
    lv_obj_t *c4 = settings_card(body, "HARDWARE", 86);
    sg_mem_lbl = ui_label(c4, "PSRAM -- / 16.0 MB", F_micro(), t->c_secondary);
    lv_obj_set_pos(sg_mem_lbl, 0, 24);
    sg_mem_bar = lv_obj_create(c4);
    lv_obj_remove_style_all(sg_mem_bar);
    lv_obj_set_size(sg_mem_bar, 60, 6);
    lv_obj_set_pos(sg_mem_bar, 0, 46);
    lv_obj_set_style_radius(sg_mem_bar, 3, 0);
    lv_obj_set_style_bg_color(sg_mem_bar, lv_color_hex(t->c_accent), 0);
    lv_obj_set_style_bg_opa(sg_mem_bar, LV_OPA_COVER, 0);
    lv_obj_t *c4b = ui_label(c4, "Tuya T5-E1 • Cortex-M33 @ 480MHz", F_micro(), t->c_muted);
    lv_obj_set_pos(c4b, 0, 58);

    /* Setup entry */
    lv_obj_t *c5 = settings_card(body, "PROVISIONING", 56);
    lv_obj_t *pb = ui_btn_jet(c5, "Wi-Fi & Bridge Setup");
    lv_obj_set_size(pb, 180, 28);
    lv_obj_set_pos(pb, 0, 22);
    lv_obj_add_event_cb(pb, on_app_click, LV_EVENT_CLICKED, (void *)(intptr_t)TUYA_OS_APP_SETUP);
}

/* ================= Setup (Wi-Fi + bridge) ================= */
static void on_setup_scan(lv_event_t *e)
{
    (void)e;
    if (g_os.cb.on_wifi_scan) g_os.cb.on_wifi_scan();
    os_toast("Scanning Wi-Fi...");
}

static void on_setup_bridge_save(lv_event_t *e)
{
    (void)e;
    const char *u = lv_textarea_get_text(sg_ta_bridge);
    if (u && u[0] && g_os.cb.on_bridge_set) {
        g_os.cb.on_bridge_set(u);
        os_toast("Bridge URL saved");
    }
}

static char sg_join_ssid[36];

static void on_join_pass(const char *pass, void *ud)
{
    (void)ud;
    if (g_os.cb.on_wifi_connect) {
        g_os.cb.on_wifi_connect(sg_join_ssid, pass ? pass : "");
        os_toast("Joining Wi-Fi...");
    }
}

static void on_ap_click(lv_event_t *e)
{
    const char *ssid = (const char *)lv_event_get_user_data(e);
    if (!ssid) return;
    snprintf(sg_join_ssid, sizeof(sg_join_ssid), "%s", ssid);
    app_open_kbd("Wi-Fi Password", "", true, on_join_pass, NULL);
}

static void build_setup(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_SETUP, "Wi-Fi & Bridge", NULL, NULL);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 10, 0);
    lv_obj_set_style_pad_row(body, 8, 0);

    lv_obj_t *c1 = settings_card(body, "WI-FI NETWORKS", 250);
    lv_obj_t *sc = ui_btn_jet(c1, "Scan");
    lv_obj_set_size(sc, 64, 26);
    lv_obj_align(sc, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_add_event_cb(sc, on_setup_scan, LV_EVENT_CLICKED, NULL);

    sg_setup_wifi_list = lv_obj_create(c1);
    lv_obj_remove_style_all(sg_setup_wifi_list);
    lv_obj_set_size(sg_setup_wifi_list, 274, 190);
    lv_obj_set_pos(sg_setup_wifi_list, 0, 34);
    lv_obj_set_flex_flow(sg_setup_wifi_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(sg_setup_wifi_list, 4, 0);
    lv_obj_set_scrollbar_mode(sg_setup_wifi_list, LV_SCROLLBAR_MODE_OFF);

    for (uint32_t i = 0; i < g_os.ap_cnt && i < 10; i++) {
        lv_obj_t *row = lv_button_create(sg_setup_wifi_list);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, 274, 30);
        ui_subtle(row);
        lv_obj_set_style_radius(row, 8, 0);
        ui_press(row);
        lv_obj_add_event_cb(row, on_ap_click, LV_EVENT_CLICKED, (void *)g_os.aps[i].ssid);
        lv_obj_t *n = ui_label(row, g_os.aps[i].ssid, F_body(), t->c_ink);
        lv_obj_set_pos(n, 8, 6);
        lv_obj_t *r = ui_label(row, "-- dBm", F_micro(), t->c_secondary);
        lv_obj_align(r, LV_ALIGN_RIGHT_MID, -8, 0);
        char rb[16];
        snprintf(rb, sizeof(rb), "%d dBm", g_os.aps[i].rssi);
        lv_label_set_text(r, rb);
    }

    lv_obj_t *c2 = settings_card(body, "ALTARE BRIDGE", 112);
    sg_ta_bridge = lv_textarea_create(c2);
    lv_obj_set_size(sg_ta_bridge, 274, 38);
    lv_obj_set_pos(sg_ta_bridge, 0, 24);
    lv_textarea_set_one_line(sg_ta_bridge, true);
    lv_obj_set_style_bg_color(sg_ta_bridge, lv_color_hex(t->c_subtle), 0);
    lv_obj_set_style_text_color(sg_ta_bridge, lv_color_hex(t->c_ink), 0);
    lv_obj_set_style_border_color(sg_ta_bridge, lv_color_hex(t->c_hairline), 0);
    lv_obj_set_style_border_width(sg_ta_bridge, 1, 0);
    lv_obj_set_style_radius(sg_ta_bridge, 8, 0);
    lv_obj_set_style_text_font(sg_ta_bridge, F_micro(), 0);
    lv_textarea_set_text(sg_ta_bridge, g_os.bridge_url);

    lv_obj_t *save = ui_btn_jet(c2, "Save Bridge");
    lv_obj_set_size(save, 110, 28);
    lv_obj_set_pos(save, 0, 76);
    lv_obj_add_event_cb(save, on_setup_bridge_save, LV_EVENT_CLICKED, NULL);
}

static void rebuild_theme_async(void)
{
    os_theme_refresh();
    os_rebuild();
    tuya_os_native_ui_open_app(g_os.active);
}

static void rebuild_lock_async(void)
{
    os_theme_refresh();
    os_rebuild();
    tuya_os_native_ui_open_app(TUYA_OS_APP_LOCK);
}

/* ================= Screen stack ================= */
void tuya_os_native_ui_open_app(tuya_os_app_id_t app)
{
    if (app >= TUYA_OS_APP_COUNT) return;
    g_os.last_app = g_os.active;
    g_os.active   = app;
    for (int i = 0; i < TUYA_OS_APP_COUNT; i++) {
        if (g_os.pages[i]) {
            if (i == (int)app) lv_obj_clear_flag(g_os.pages[i], LV_OBJ_FLAG_HIDDEN);
            else lv_obj_add_flag(g_os.pages[i], LV_OBJ_FLAG_HIDDEN);
        }
    }
    if (app != TUYA_OS_APP_HOME && app != TUYA_OS_APP_LOCK && g_os.pages[app]) {
        lv_obj_set_style_opa(g_os.pages[app], LV_OPA_TRANSP, 0);
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, g_os.pages[app]);
        lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_style_opa);
        lv_anim_set_values(&a, 0, 255);
        lv_anim_set_time(&a, 200);
        lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
        lv_anim_start(&a);
    }
    app_on_enter(app);
}


void os_rebuild(void)
{
    for (int i = 0; i < TUYA_OS_APP_COUNT; i++) {
        if (g_os.pages[i]) {
            lv_obj_del(g_os.pages[i]);
            g_os.pages[i] = NULL;
        }
    }
    ui_canvas_free_all();
    build_home();
    build_lock();
    build_settings();
    build_setup();
    app_build_all();
    sg_last_sec = 0xFFFFFFFFu;
}

/* ================= Ticks ================= */
static void shell_tick_1s(lv_timer_t *t)
{
    (void)t;
    POSIX_TM_S tm;
    os_get_local_tm(&tm);
    uint32_t sec = (uint32_t)(tm.tm_hour * 3600 + tm.tm_min * 60 + tm.tm_sec);
    if (sec != sg_last_sec) {
        sg_last_sec = sec;
        char b[24];
        os_format_clock(b, sizeof(b), &tm, false);
        if (g_os.lbl_clock) lv_label_set_text(g_os.lbl_clock, b);
        if (sg_hero_clock) lv_label_set_text(sg_hero_clock, b);
        if (sg_lock_clock) lv_label_set_text(sg_lock_clock, b);

        static const char *wd[7]  = { "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT" };
        static const char *mo[12] = { "JAN", "FEB", "MAR", "APR", "MAY", "JUN",
                                      "JUL", "AUG", "SEP", "OCT", "NOV", "DEC" };
        int wi = (tm.tm_wday >= 0 && tm.tm_wday < 7) ? tm.tm_wday : 0;
        int mi = (tm.tm_mon >= 0 && tm.tm_mon < 12) ? tm.tm_mon : 0;
        if (sg_hero_date) {
            lv_label_set_text_fmt(sg_hero_date, "%s %02d %s", wd[wi], tm.tm_mday, mo[mi]);
        }
        if (sg_lock_date) {
            lv_label_set_text_fmt(sg_lock_date, "%sDAY • %s %02d",
                                  (wi == 2) ? "TUES" : wd[wi], mo[mi], tm.tm_mday);
        }
        if (sg_lock_timer_pill) {
            if (g_os.timer_run && g_os.timer_left > 0) {
                lv_label_set_text_fmt(sg_lock_timer_pill, "FOCUS %02d:%02d",
                                      (int)(g_os.timer_left / 60), (int)(g_os.timer_left % 60));
            } else {
                lv_label_set_text(sg_lock_timer_pill, "2 EVENTS TODAY");
            }
        }
        if (sg_stats_lbl[0]) {
            lv_label_set_text_fmt(sg_stats_lbl[0], "SRAM %uK",
                                  (unsigned)(tal_system_get_free_heap_size() / 1024));
        }
        if (sg_stats_lbl[1]) {
            lv_label_set_text_fmt(sg_stats_lbl[1], "PSRAM %uM",
                                  (unsigned)(tal_psram_get_free_heap_size() / 1048576));
        }
        if (sg_stats_lbl[2]) {
            lv_label_set_text_fmt(sg_stats_lbl[2], "%s", strstr(g_os.ws_state, "Connected") ? "LINKED" : "LOCAL");
        }
        if (sg_mem_lbl) {
            uint32_t used = 16u * 1048576u - (uint32_t)tal_psram_get_free_heap_size();
            lv_label_set_text_fmt(sg_mem_lbl, "PSRAM %.1f / 16.0 MB", (double)used / 1048576.0);
            if (sg_mem_bar) lv_obj_set_width(sg_mem_bar, (int32_t)((used * 274ull) / (16ull * 1048576ull)) + 6);
        }
        refresh_island();
    }
    app_tick_1s();
}

static void shell_tick_anim(lv_timer_t *t)
{
    (void)t;
    sg_anim_ms += 50;
    app_tick_anim();
    if (sg_anim_ms % 400 == 0) {
        if (sg_hero_canvas && g_os.pages[TUYA_OS_APP_HOME] &&
            !lv_obj_has_flag(g_os.pages[TUYA_OS_APP_HOME], LV_OBJ_FLAG_HIDDEN)) {
            cv_wave(sg_hero_canvas, sg_anim_ms / 50);
        }
        if (sg_lock_canvas && g_os.pages[TUYA_OS_APP_LOCK] &&
            !lv_obj_has_flag(g_os.pages[TUYA_OS_APP_LOCK], LV_OBJ_FLAG_HIDDEN)) {
            if (g_os.th.lock_bg == 1) cv_thermal(sg_lock_canvas, sg_anim_ms / 50);
            else if (g_os.th.lock_bg == 2) cv_globe(sg_lock_canvas, sg_anim_ms / 50);
            else if (g_os.th.lock_bg == 0) cv_wave(sg_lock_canvas, sg_anim_ms / 50);
        }
    }
}

/* ================= Init ================= */
lv_obj_t *tuya_os_native_ui_init(lv_obj_t *screen, const tuya_os_native_cb_t *cb)
{
    memset(&g_os, 0, sizeof(g_os));
    if (cb) g_os.cb = *cb;
    g_os.th.dark      = true;
    g_os.th.time_24h  = false;
    g_os.th.tz_sec    = 19800;
    g_os.th.volume    = 85;
    g_os.th.brightness = 90;
    g_os.th.sound     = true;
    g_os.th.pcb_pwm   = 85;
    g_os.th.room_pct  = 68;
    g_os.th.room_kelvin = 1;
    snprintf(g_os.wifi_ip, sizeof(g_os.wifi_ip), "--");
    snprintf(g_os.ws_state, sizeof(g_os.ws_state), "Offline");
    snprintf(g_os.ai_state, sizeof(g_os.ai_state), "STANDBY");
    os_theme_refresh();

    g_os.root = lv_obj_create(screen);
    lv_obj_remove_style_all(g_os.root);
    lv_obj_set_size(g_os.root, 320, 480);
    lv_obj_set_pos(g_os.root, 0, 0);
    lv_obj_set_style_bg_color(g_os.root, lv_color_hex(g_os.th.c_bg), 0);
    lv_obj_set_style_bg_opa(g_os.root, LV_OPA_COVER, 0);

    /* Top chrome */
    g_os.chrome = lv_obj_create(g_os.root);
    lv_obj_remove_style_all(g_os.chrome);
    lv_obj_set_size(g_os.chrome, 320, 30);
    lv_obj_set_pos(g_os.chrome, 0, 0);
    lv_obj_set_style_bg_color(g_os.chrome, lv_color_hex(g_os.th.c_bg), 0);
    lv_obj_set_style_bg_opa(g_os.chrome, LV_OPA_COVER, 0);

    g_os.lbl_clock = ui_label(g_os.chrome, "20:22", F_body(), g_os.th.c_ink);
    lv_obj_set_pos(g_os.lbl_clock, 12, 6);

    g_os.island = lv_obj_create(g_os.chrome);
    lv_obj_remove_style_all(g_os.island);
    lv_obj_set_size(g_os.island, 120, 22);
    lv_obj_align(g_os.island, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(g_os.island, lv_color_hex(0x0A0A0D), 0);
    lv_obj_set_style_bg_opa(g_os.island, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(g_os.island, lv_color_hex(0x2A2A32), 0);
    lv_obj_set_style_border_width(g_os.island, 1, 0);
    lv_obj_set_style_radius(g_os.island, 11, 0);
    lv_obj_clear_flag(g_os.island, LV_OBJ_FLAG_CLICKABLE);
    g_os.lbl_island = ui_label(g_os.island, "Native OS", F_micro(), 0xF5F5F7);
    lv_obj_center(g_os.lbl_island);

    lv_obj_t *lock = ui_bracket(g_os.chrome, "[ LOCK ]", on_lock_click);
    lv_obj_align(lock, LV_ALIGN_RIGHT_MID, -8, 0);

    /* Stage */
    g_os.stage = lv_obj_create(g_os.root);
    lv_obj_remove_style_all(g_os.stage);
    lv_obj_set_size(g_os.stage, 320, 430);
    lv_obj_set_pos(g_os.stage, 0, 30);
    lv_obj_set_style_bg_color(g_os.stage, lv_color_hex(g_os.th.c_bg), 0);
    lv_obj_set_style_bg_opa(g_os.stage, g_os.th.dark ? LV_OPA_TRANSP : LV_OPA_COVER, 0);

    /* Gesture bar */
    g_os.gesture = lv_obj_create(g_os.root);
    lv_obj_remove_style_all(g_os.gesture);
    lv_obj_set_size(g_os.gesture, 96, 4);
    lv_obj_align(g_os.gesture, LV_ALIGN_BOTTOM_MID, 0, -8);
    lv_obj_set_style_radius(g_os.gesture, 2, 0);
    lv_obj_set_style_bg_color(g_os.gesture, lv_color_hex(g_os.th.c_ink), 0);
    lv_obj_set_style_bg_opa(g_os.gesture, LV_OPA_30, 0);

    build_home();
    build_lock();
    build_settings();
    build_setup();
    app_build_all();
    tuya_os_native_ui_open_app(TUYA_OS_APP_HOME);

    sg_tick_1s   = lv_timer_create(shell_tick_1s, 1000, NULL);
    sg_tick_anim = lv_timer_create(shell_tick_anim, 50, NULL);
    shell_tick_1s(NULL);
    return g_os.root;
}

/* ================= Ticks & sync ================= */
void tuya_os_native_ui_set_visible(bool visible)
{
    if (!g_os.root) return;
    if (visible) lv_obj_clear_flag(g_os.root, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(g_os.root, LV_OBJ_FLAG_HIDDEN);
}

void tuya_os_native_ui_set_status(const char *ip, const char *bridge,
                                  const char *ws, const char *ai)
{
    if (ip) snprintf(g_os.wifi_ip, sizeof(g_os.wifi_ip), "%s", ip);
    if (bridge && bridge[0]) snprintf(g_os.bridge_url, sizeof(g_os.bridge_url), "%s", bridge);
    if (ws) snprintf(g_os.ws_state, sizeof(g_os.ws_state), "%s", ws);
    if (ai) {
        snprintf(g_os.ai_state, sizeof(g_os.ai_state), "%s", ai);
        app_on_sync();
    }
    if (sg_hero_rssi) {
        lv_label_set_text(sg_hero_rssi, strstr(g_os.ws_state, "Connected") ? "T5 • LINKED" : "T5 • LOCAL");
    }
    if (sg_setup_net) {
        lv_label_set_text_fmt(sg_setup_net, "%s", g_os.wifi_ip);
    }
    refresh_island();
}

void tuya_os_native_ui_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count)
{
    uint32_t n = count > OS_MAX_WIFI_AP ? OS_MAX_WIFI_AP : count;
    g_os.ap_cnt = n;
    for (uint32_t i = 0; i < n; i++) {
        snprintf(g_os.aps[i].ssid, sizeof(g_os.aps[i].ssid), "%s", ssids && ssids[i] ? ssids[i] : "");
        g_os.aps[i].rssi = rssis ? rssis[i] : -80;
    }
    app_on_wifi();
}

void tuya_os_native_ui_set_ble_list(const tuya_os_ble_dev_t *devs, uint32_t count)
{
    uint32_t n = count > TUYA_OS_BLE_MAX_DEVS ? TUYA_OS_BLE_MAX_DEVS : count;
    g_os.ble_cnt = n;
    if (n && devs) memcpy(g_os.ble, devs, n * sizeof(tuya_os_ble_dev_t));
    app_on_ble();
}

void tuya_os_native_ui_set_bridge_input(const char *url)
{
    if (!url) return;
    snprintf(g_os.bridge_url, sizeof(g_os.bridge_url), "%s", url);
    if (sg_ta_bridge) lv_textarea_set_text(sg_ta_bridge, url);
}

void tuya_os_native_ui_on_ai_text(bool user, const char *text)
{
    (void)user;
    if (text) {
        apps_ai_reply(text);
    }
}

void tuya_os_native_ui_on_news(const char *json)
{
    if (!json) return;
    const char *p = strstr(json, "\"items\":[");
    if (!p) p = json;
    uint32_t n = 0;
    while (n < OS_MAX_NEWS) {
        const char *tp = strstr(p, "\"title\":\"");
        if (!tp) break;
        os_news_t tmp;
        memset(&tmp, 0, sizeof(tmp));
        tp += 9;
        size_t i = 0;
        while (*tp && *tp != '"' && i + 1 < sizeof(tmp.title)) {
            if (*tp == '\\' && *(tp + 1)) tp++;
            tmp.title[i++] = *tp++;
        }
        const char *up = strstr(tp, "\"url\":\"");
        if (up) {
            up += 7;
            i = 0;
            while (*up && *up != '"' && i + 1 < sizeof(tmp.url)) {
                if (*up == '\\' && *(up + 1)) up++;
                tmp.url[i++] = *up++;
            }
        }
        const char *mp = strstr(tp, "\"meta\":\"");
        if (mp) {
            mp += 8;
            i = 0;
            while (*mp && *mp != '"' && i + 1 < sizeof(tmp.meta)) {
                if (*mp == '\\' && *(mp + 1)) mp++;
                tmp.meta[i++] = *mp++;
            }
        }
        g_os.news[n++] = tmp;
        p = up ? up : tp;
    }
    if (n > 0) {
        g_os.news_cnt = n;
        apps_news_refresh();
    }
}

void tuya_os_native_ui_show_toast(const char *msg)
{
    os_toast(msg);
}

void tuya_os_native_ui_sync_hw(int volume, bool muted, int brightness, bool led_on)
{
    g_os.th.volume = volume;
    g_os.th.muted = muted;
    g_os.th.brightness = brightness;
    g_os.th.led_on = led_on;
    app_on_sync();
}

/* Sync JSON (epoch / tz / 12-24 / accent / theme / shortcuts) */
static bool js_str(const char *json, const char *key, char *out, size_t max)
{
    char pat[40];
    snprintf(pat, sizeof(pat), "\"%s\":\"", key);
    const char *p = strstr(json, pat);
    if (!p) return false;
    p += strlen(pat);
    size_t i = 0;
    while (*p && *p != '"' && i + 1 < max) {
        if (*p == '\\' && *(p + 1)) p++;
        out[i++] = *p++;
    }
    out[i] = 0;
    return true;
}

static bool js_int(const char *json, const char *key, int64_t *out)
{
    char pat[40];
    snprintf(pat, sizeof(pat), "\"%s\":", key);
    const char *p = strstr(json, pat);
    if (!p) return false;
    p += strlen(pat);
    while (*p == ' ') p++;
    if (*p == '-' || (*p >= '0' && *p <= '9')) {
        *out = strtoll(p, NULL, 10);
        return true;
    }
    return false;
}

void tuya_os_native_ui_on_sync(const char *json)
{
    if (!json) return;
    int64_t iv = 0;
    char sv[48];
    bool rebuild = false;

    if (js_int(json, "epoch", &iv) && iv > 1700000000ll) {
        tal_time_set_posix((TIME_T)iv, 1);
    }
    if (js_int(json, "tzSec", &iv)) {
        g_os.th.tz_sec = (int32_t)iv;
        tal_time_set_time_zone_seconds((int)iv);
    }
    if (js_str(json, "timeFormat", sv, sizeof(sv))) {
        g_os.th.time_24h = (strcmp(sv, "24") == 0);
    }
    if (js_str(json, "theme", sv, sizeof(sv))) {
        bool dark = strcmp(sv, "dark") == 0;
        if (dark != g_os.th.dark) { g_os.th.dark = dark; rebuild = true; }
    }
    if (js_int(json, "fontScale", &iv)) {
        uint8_t fs = (iv >= 125) ? 2 : (iv >= 110 ? 1 : 0);
        if (fs != g_os.th.font_scale) { g_os.th.font_scale = fs; rebuild = true; }
    }
    if (js_str(json, "accent", sv, sizeof(sv))) {
        const char *names[4] = { "cobalt", "coral", "emerald", "ochre" };
        for (int i = 0; i < 4; i++) {
            if (strcmp(sv, names[i]) == 0 && g_os.th.accent != i) {
                g_os.th.accent = (uint8_t)i;
                rebuild = true;
            }
        }
    }
    if (rebuild) {
        os_theme_refresh();
        os_rebuild();
        tuya_os_native_ui_open_app(g_os.active);
    }
    sg_last_sec = 0xFFFFFFFFu;
}
