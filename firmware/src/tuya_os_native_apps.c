/**
 * @file tuya_os_native_apps.c
 * @brief Native LVGL v9 Built-in Apps (Timer, Calendar, RF Radar, Orb AI, Calc, Notes, Paint, News)
 */

#include "tuya_os_native_priv.h"
#include <math.h>

#define RADAR_W 296
#define RADAR_H 148
#define PAINT_W 296
#define PAINT_H 256

/* ==================== Persistent PSRAM Buffers (allocated once) ==================== */
static uint16_t *sg_radar_buf = NULL;
static uint16_t *sg_paint_buf = NULL;

/* ==================== Timer Suite State ==================== */
static uint8_t sg_timer_tab = 1; /* 0=Clock, 1=Pomodoro, 2=Timer */
static lv_obj_t *sg_t_tab_btns[3];
static lv_obj_t *sg_t_views[3];
static lv_obj_t *sg_lbl_big_clk = NULL;
static lv_obj_t *sg_lbl_big_date = NULL;

static int32_t sg_pomo_total = 25 * 60;
static int32_t sg_pomo_left = 25 * 60;
static bool sg_pomo_run = false;
static lv_obj_t *sg_arc_pomo = NULL;
static lv_obj_t *sg_lbl_pomo = NULL;
static lv_obj_t *sg_btn_pomo_toggle = NULL;

static int32_t sg_cd_total = 300;
static int32_t sg_cd_left = 300;
static bool sg_cd_run = false;
static lv_obj_t *sg_rol_h = NULL;
static lv_obj_t *sg_rol_m = NULL;
static lv_obj_t *sg_rol_s = NULL;
static lv_obj_t *sg_bar_cd = NULL;
static lv_obj_t *sg_lbl_cd = NULL;
static lv_obj_t *sg_btn_cd_toggle = NULL;

/* ==================== Calendar State ==================== */
static lv_obj_t *sg_calendar = NULL;
static lv_obj_t *sg_lbl_cal_note = NULL;
static lv_calendar_date_t sg_cal_sel = { 2026, 12, 8 };

/* ==================== RF Radar State ==================== */
static lv_obj_t *sg_radar_canvas = NULL;
static lv_obj_t *sg_radar_list = NULL;
static bool sg_radar_show_ble = false;
static uint16_t sg_radar_angle = 0;

/* ==================== Living Orb AI State ==================== */
static lv_obj_t *sg_orb_arc1 = NULL;
static lv_obj_t *sg_orb_arc2 = NULL;
static lv_obj_t *sg_orb_core = NULL;
static lv_obj_t *sg_lbl_orb_state = NULL;
static lv_obj_t *sg_ai_chat_box = NULL;
static lv_obj_t *sg_btn_ai_mode = NULL;
static bool sg_ai_use_groq = true;
static uint8_t sg_orb_phase = 0;
static int sg_orb_mode = 0; /* 0=idle, 1=listen, 2=think, 3=speak */

/* ==================== Calculator State ==================== */
static lv_obj_t *sg_lbl_calc = NULL;
static char sg_calc_disp[32] = "0";
static double sg_calc_acc = 0.0;
static char sg_calc_op = 0;
static bool sg_calc_fresh = true;

/* ==================== Notes State ==================== */
#define MAX_NOTES 6
static lv_obj_t *sg_notes_list = NULL;
static char sg_notes[MAX_NOTES][96];
static bool sg_notes_loaded = false;

/* ==================== Paint State ==================== */
static lv_obj_t *sg_paint_canvas = NULL;
static uint32_t sg_paint_color = 0x4F8CFF;
static int32_t sg_paint_brush = 5;
static int32_t sg_paint_lx = -1;
static int32_t sg_paint_ly = -1;
static bool sg_paint_inited = false;

/* ==================== News State ==================== */
typedef struct {
    char title[96];
    char meta[48];
    char url[160];
} native_news_item_t;
static native_news_item_t sg_news[TUYA_OS_MAX_NEWS];
static uint32_t sg_news_cnt = 0;
static lv_obj_t *sg_news_list = NULL;

/* ============================================================================
 * 1. TIMER SUITE (Clock | Pomodoro | Countdown)
 * ============================================================================ */
static void __sync_bg_timer(void)
{
    if (sg_pomo_run) {
        g_native_os.bg_timer_running = true;
        g_native_os.bg_timer_left_sec = sg_pomo_left;
    } else if (sg_cd_run) {
        g_native_os.bg_timer_running = true;
        g_native_os.bg_timer_left_sec = sg_cd_left;
    } else {
        g_native_os.bg_timer_running = false;
        g_native_os.bg_timer_left_sec = 0;
    }
}

static void __refresh_timer_ui(void)
{
    if (sg_arc_pomo && sg_lbl_pomo) {
        int32_t pct = (sg_pomo_total > 0) ? (sg_pomo_left * 100 / sg_pomo_total) : 0;
        lv_arc_set_value(sg_arc_pomo, pct);
        lv_label_set_text_fmt(sg_lbl_pomo, "%02d:%02d",
                              (int)(sg_pomo_left / 60), (int)(sg_pomo_left % 60));
    }
    if (sg_btn_pomo_toggle) {
        lv_obj_t *l = lv_obj_get_child(sg_btn_pomo_toggle, 0);
        if (l) {
            lv_label_set_text(l, sg_pomo_run ? "Pause" : "Start");
        }
    }
    if (sg_lbl_cd && sg_bar_cd) {
        int h = sg_cd_left / 3600;
        int m = (sg_cd_left % 3600) / 60;
        int s = sg_cd_left % 60;
        if (h > 0) {
            lv_label_set_text_fmt(sg_lbl_cd, "%02d:%02d:%02d", h, m, s);
        } else {
            lv_label_set_text_fmt(sg_lbl_cd, "%02d:%02d", m, s);
        }
        int32_t pct = (sg_cd_total > 0) ? (sg_cd_left * 100 / sg_cd_total) : 0;
        lv_bar_set_value(sg_bar_cd, pct, LV_ANIM_OFF);
    }
    if (sg_btn_cd_toggle) {
        lv_obj_t *l = lv_obj_get_child(sg_btn_cd_toggle, 0);
        if (l) {
            lv_label_set_text(l, sg_cd_run ? "Pause" : "Start");
        }
    }
}

static void __switch_timer_tab(uint8_t idx)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    sg_timer_tab = idx;
    for (int i = 0; i < 3; i++) {
        if (sg_t_views[i]) {
            if (i == idx) {
                lv_obj_clear_flag(sg_t_views[i], LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_add_flag(sg_t_views[i], LV_OBJ_FLAG_HIDDEN);
            }
        }
        if (sg_t_tab_btns[i]) {
            lv_obj_set_style_bg_color(sg_t_tab_btns[i],
                                      lv_color_hex(i == idx ? p->c_accent : p->c_surface2), 0);
            lv_obj_t *l = lv_obj_get_child(sg_t_tab_btns[i], 0);
            if (l) {
                lv_obj_set_style_text_color(l, lv_color_hex(i == idx ? 0xFFFFFF : p->c_text), 0);
            }
        }
    }
}

static void __on_t_tab_click(lv_event_t *e)
{
    __switch_timer_tab((uint8_t)(uintptr_t)lv_event_get_user_data(e));
}

static void __on_pomo_preset(lv_event_t *e)
{
    int32_t mins = (int32_t)(intptr_t)lv_event_get_user_data(e);
    sg_pomo_run = false;
    sg_pomo_total = mins * 60;
    sg_pomo_left = sg_pomo_total;
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __on_pomo_adj(lv_event_t *e)
{
    int32_t delta = (int32_t)(intptr_t)lv_event_get_user_data(e);
    int32_t nl = sg_pomo_left + delta;
    if (nl < 60) {
        nl = 60;
    }
    if (nl > 90 * 60) {
        nl = 90 * 60;
    }
    sg_pomo_left = nl;
    if (sg_pomo_left > sg_pomo_total) {
        sg_pomo_total = sg_pomo_left;
    }
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __on_pomo_toggle(lv_event_t *e)
{
    LV_UNUSED(e);
    if (sg_pomo_left <= 0) {
        sg_pomo_left = sg_pomo_total;
    }
    sg_pomo_run = !sg_pomo_run;
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __on_pomo_reset(lv_event_t *e)
{
    LV_UNUSED(e);
    sg_pomo_run = false;
    sg_pomo_left = sg_pomo_total;
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __on_cd_preset(lv_event_t *e)
{
    int32_t sec = (int32_t)(intptr_t)lv_event_get_user_data(e);
    sg_cd_run = false;
    sg_cd_total = sec;
    sg_cd_left = sec;
    if (sg_rol_h && sg_rol_m && sg_rol_s) {
        lv_roller_set_selected(sg_rol_h, (uint32_t)(sec / 3600), LV_ANIM_OFF);
        lv_roller_set_selected(sg_rol_m, (uint32_t)((sec % 3600) / 60), LV_ANIM_OFF);
        lv_roller_set_selected(sg_rol_s, (uint32_t)(sec % 60), LV_ANIM_OFF);
    }
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __on_cd_toggle(lv_event_t *e)
{
    LV_UNUSED(e);
    if (!sg_cd_run && sg_cd_left <= 0 && sg_rol_h && sg_rol_m && sg_rol_s) {
        int h = (int)lv_roller_get_selected(sg_rol_h);
        int m = (int)lv_roller_get_selected(sg_rol_m);
        int s = (int)lv_roller_get_selected(sg_rol_s);
        int32_t tot = h * 3600 + m * 60 + s;
        if (tot <= 0) {
            tot = 60;
        }
        sg_cd_total = tot;
        sg_cd_left = tot;
    } else if (!sg_cd_run && sg_rol_h && sg_rol_m && sg_rol_s) {
        int h = (int)lv_roller_get_selected(sg_rol_h);
        int m = (int)lv_roller_get_selected(sg_rol_m);
        int s = (int)lv_roller_get_selected(sg_rol_s);
        int32_t rol_tot = h * 3600 + m * 60 + s;
        if (rol_tot > 0 && sg_cd_left == sg_cd_total) {
            sg_cd_total = rol_tot;
            sg_cd_left = rol_tot;
        }
    }
    sg_cd_run = !sg_cd_run;
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __on_cd_reset(lv_event_t *e)
{
    LV_UNUSED(e);
    sg_cd_run = false;
    if (sg_rol_h && sg_rol_m && sg_rol_s) {
        int h = (int)lv_roller_get_selected(sg_rol_h);
        int m = (int)lv_roller_get_selected(sg_rol_m);
        int s = (int)lv_roller_get_selected(sg_rol_s);
        int32_t tot = h * 3600 + m * 60 + s;
        sg_cd_total = (tot > 0) ? tot : 300;
        sg_cd_left = sg_cd_total;
    }
    __sync_bg_timer();
    __refresh_timer_ui();
}

static void __build_roller_opts(char *buf, size_t max_len, int max_n)
{
    size_t pos = 0;
    for (int i = 0; i <= max_n && pos + 5 < max_len; i++) {
        pos += (size_t)snprintf(buf + pos, max_len - pos, i < max_n ? "%02d\n" : "%02d", i);
    }
}

static void __build_timer_app(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_TIMER, "Timer Suite", NULL, NULL);

    /* Top Segmented Switcher */
    lv_obj_t *seg = lv_obj_create(body);
    lv_obj_remove_style_all(seg);
    lv_obj_set_size(seg, 300, 38);
    lv_obj_set_pos(seg, 10, 8);
    lv_obj_set_flex_flow(seg, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(seg, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    const char *tnames[3] = { "Clock", "Pomodoro", "Countdown" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = lv_button_create(seg);
        lv_obj_set_size(b, 95, 34);
        lv_obj_set_style_radius(b, 10, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_add_event_cb(b, __on_t_tab_click, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, tnames[i]);
        lv_obj_set_style_text_font(l, native_font_sm(), 0);
        lv_obj_center(l);
        sg_t_tab_btns[i] = b;

        lv_obj_t *v = lv_obj_create(body);
        lv_obj_remove_style_all(v);
        lv_obj_set_size(v, 320, 356);
        lv_obj_set_pos(v, 0, 52);
        sg_t_views[i] = v;
    }

    /* View 0: Ambient Desk Clock */
    sg_lbl_big_clk = lv_label_create(sg_t_views[0]);
    lv_label_set_text(sg_lbl_big_clk, "12:00:00");
    lv_obj_set_style_text_color(sg_lbl_big_clk, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_lbl_big_clk, native_font_xl(), 0);
    lv_obj_align(sg_lbl_big_clk, LV_ALIGN_CENTER, 0, -24);

    sg_lbl_big_date = lv_label_create(sg_t_views[0]);
    lv_label_set_text(sg_lbl_big_date, "Tuya OS Clock");
    lv_obj_set_style_text_color(sg_lbl_big_date, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(sg_lbl_big_date, native_font_md(), 0);
    lv_obj_align(sg_lbl_big_date, LV_ALIGN_CENTER, 0, 20);

    /* View 1: Pomodoro Ring */
    sg_arc_pomo = lv_arc_create(sg_t_views[1]);
    lv_obj_set_size(sg_arc_pomo, 178, 178);
    lv_obj_align(sg_arc_pomo, LV_ALIGN_TOP_MID, 0, 6);
    lv_arc_set_rotation(sg_arc_pomo, 270);
    lv_arc_set_bg_angles(sg_arc_pomo, 0, 360);
    lv_arc_set_range(sg_arc_pomo, 0, 100);
    lv_obj_clear_flag(sg_arc_pomo, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(sg_arc_pomo, lv_color_hex(p->c_surface2), LV_PART_MAIN);
    lv_obj_set_style_arc_color(sg_arc_pomo, lv_color_hex(p->c_amber), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(sg_arc_pomo, 12, LV_PART_MAIN);
    lv_obj_set_style_arc_width(sg_arc_pomo, 12, LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(sg_arc_pomo, LV_OPA_TRANSP, LV_PART_KNOB);

    sg_lbl_pomo = lv_label_create(sg_arc_pomo);
    lv_obj_set_style_text_color(sg_lbl_pomo, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_lbl_pomo, native_font_xl(), 0);
    lv_obj_center(sg_lbl_pomo);

    lv_obj_t *prow = lv_obj_create(sg_t_views[1]);
    lv_obj_remove_style_all(prow);
    lv_obj_set_size(prow, 300, 38);
    lv_obj_set_pos(prow, 10, 196);
    lv_obj_set_flex_flow(prow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(prow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    const int pmins[3] = { 25, 5, 15 };
    const char *plbls[3] = { "Focus 25m", "Break 5m", "Long 15m" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = lv_button_create(prow);
        lv_obj_set_size(b, 94, 34);
        lv_obj_set_style_bg_color(b, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_radius(b, 10, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_add_event_cb(b, __on_pomo_preset, LV_EVENT_CLICKED, (void *)(intptr_t)pmins[i]);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, plbls[i]);
        lv_obj_set_style_text_color(l, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(l, native_font_sm(), 0);
        lv_obj_center(l);
    }

    lv_obj_t *arow = lv_obj_create(sg_t_views[1]);
    lv_obj_remove_style_all(arow);
    lv_obj_set_size(arow, 300, 50);
    lv_obj_set_pos(arow, 10, 246);
    lv_obj_set_flex_flow(arow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(arow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *bm = lv_button_create(arow);
    lv_obj_set_size(bm, 62, native_btn_h(42));
    lv_obj_set_style_bg_color(bm, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_radius(bm, 12, 0);
    lv_obj_set_style_shadow_width(bm, 0, 0);
    lv_obj_add_event_cb(bm, __on_pomo_adj, LV_EVENT_CLICKED, (void *)(intptr_t)-60);
    lv_obj_t *lbm = lv_label_create(bm);
    lv_label_set_text(lbm, "-1m");
    lv_obj_set_style_text_color(lbm, lv_color_hex(p->c_text), 0);
    lv_obj_center(lbm);

    sg_btn_pomo_toggle = lv_button_create(arow);
    lv_obj_set_size(sg_btn_pomo_toggle, 106, native_btn_h(42));
    lv_obj_set_style_bg_color(sg_btn_pomo_toggle, lv_color_hex(p->c_amber), 0);
    lv_obj_set_style_radius(sg_btn_pomo_toggle, 12, 0);
    lv_obj_set_style_shadow_width(sg_btn_pomo_toggle, 0, 0);
    lv_obj_add_event_cb(sg_btn_pomo_toggle, __on_pomo_toggle, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lpt = lv_label_create(sg_btn_pomo_toggle);
    lv_label_set_text(lpt, "Start");
    lv_obj_set_style_text_color(lpt, lv_color_hex(0x000000), 0);
    lv_obj_center(lpt);

    lv_obj_t *bp = lv_button_create(arow);
    lv_obj_set_size(bp, 62, native_btn_h(42));
    lv_obj_set_style_bg_color(bp, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_radius(bp, 12, 0);
    lv_obj_set_style_shadow_width(bp, 0, 0);
    lv_obj_add_event_cb(bp, __on_pomo_adj, LV_EVENT_CLICKED, (void *)(intptr_t)60);
    lv_obj_t *lbp = lv_label_create(bp);
    lv_label_set_text(lbp, "+1m");
    lv_obj_set_style_text_color(lbp, lv_color_hex(p->c_text), 0);
    lv_obj_center(lbp);

    lv_obj_t *brs = lv_button_create(arow);
    lv_obj_set_size(brs, 54, native_btn_h(42));
    lv_obj_set_style_bg_color(brs, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_radius(brs, 12, 0);
    lv_obj_set_style_shadow_width(brs, 0, 0);
    lv_obj_add_event_cb(brs, __on_pomo_reset, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lrs = lv_label_create(brs);
    lv_label_set_text(lrs, LV_SYMBOL_REFRESH);
    lv_obj_set_style_text_color(lrs, lv_color_hex(p->c_text), 0);
    lv_obj_center(lrs);

    /* View 2: Countdown Rollers (HH : MM : SS) */
    char opts23[96], opts59[220];
    __build_roller_opts(opts23, sizeof(opts23), 23);
    __build_roller_opts(opts59, sizeof(opts59), 59);

    lv_obj_t *rwrap = lv_obj_create(sg_t_views[2]);
    lv_obj_remove_style_all(rwrap);
    lv_obj_set_size(rwrap, 286, 130);
    lv_obj_set_pos(rwrap, 17, 6);
    lv_obj_set_flex_flow(rwrap, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(rwrap, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    sg_rol_h = lv_roller_create(rwrap);
    lv_roller_set_options(sg_rol_h, opts23, LV_ROLLER_MODE_INFINITE);
    lv_roller_set_visible_row_count(sg_rol_h, 3);
    lv_obj_set_width(sg_rol_h, 80);

    sg_rol_m = lv_roller_create(rwrap);
    lv_roller_set_options(sg_rol_m, opts59, LV_ROLLER_MODE_INFINITE);
    lv_roller_set_visible_row_count(sg_rol_m, 3);
    lv_roller_set_selected(sg_rol_m, 5, LV_ANIM_OFF);
    lv_obj_set_width(sg_rol_m, 80);

    sg_rol_s = lv_roller_create(rwrap);
    lv_roller_set_options(sg_rol_s, opts59, LV_ROLLER_MODE_INFINITE);
    lv_roller_set_visible_row_count(sg_rol_s, 3);
    lv_obj_set_width(sg_rol_s, 80);

    sg_lbl_cd = lv_label_create(sg_t_views[2]);
    lv_obj_set_style_text_color(sg_lbl_cd, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_lbl_cd, native_font_lg(), 0);
    lv_obj_set_pos(sg_lbl_cd, 118, 144);

    sg_bar_cd = lv_bar_create(sg_t_views[2]);
    lv_obj_set_size(sg_bar_cd, 286, 10);
    lv_obj_set_pos(sg_bar_cd, 17, 176);
    lv_bar_set_range(sg_bar_cd, 0, 100);

    lv_obj_t *cpre = lv_obj_create(sg_t_views[2]);
    lv_obj_remove_style_all(cpre);
    lv_obj_set_size(cpre, 296, 36);
    lv_obj_set_pos(cpre, 12, 198);
    lv_obj_set_flex_flow(cpre, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cpre, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    const int csecs[4] = { 60, 300, 600, 1800 };
    const char *clbls[4] = { "1m", "5m", "10m", "30m" };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *b = lv_button_create(cpre);
        lv_obj_set_size(b, 68, 32);
        lv_obj_set_style_bg_color(b, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_radius(b, 10, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_add_event_cb(b, __on_cd_preset, LV_EVENT_CLICKED, (void *)(intptr_t)csecs[i]);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, clbls[i]);
        lv_obj_set_style_text_color(l, lv_color_hex(p->c_text), 0);
        lv_obj_center(l);
    }

    lv_obj_t *cact = lv_obj_create(sg_t_views[2]);
    lv_obj_remove_style_all(cact);
    lv_obj_set_size(cact, 296, 50);
    lv_obj_set_pos(cact, 12, 246);
    lv_obj_set_flex_flow(cact, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cact, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    sg_btn_cd_toggle = lv_button_create(cact);
    lv_obj_set_size(sg_btn_cd_toggle, 190, native_btn_h(44));
    lv_obj_set_style_bg_color(sg_btn_cd_toggle, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_radius(sg_btn_cd_toggle, 12, 0);
    lv_obj_set_style_shadow_width(sg_btn_cd_toggle, 0, 0);
    lv_obj_add_event_cb(sg_btn_cd_toggle, __on_cd_toggle, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lcdt = lv_label_create(sg_btn_cd_toggle);
    lv_label_set_text(lcdt, "Start");
    lv_obj_set_style_text_color(lcdt, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(lcdt);

    lv_obj_t *bcdr = lv_button_create(cact);
    lv_obj_set_size(bcdr, 94, native_btn_h(44));
    lv_obj_set_style_bg_color(bcdr, lv_color_hex(p->c_surface2), 0);
    lv_obj_set_style_radius(bcdr, 12, 0);
    lv_obj_set_style_shadow_width(bcdr, 0, 0);
    lv_obj_add_event_cb(bcdr, __on_cd_reset, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lcdr = lv_label_create(bcdr);
    lv_label_set_text(lcdr, "Reset");
    lv_obj_set_style_text_color(lcdr, lv_color_hex(p->c_text), 0);
    lv_obj_center(lcdr);

    __switch_timer_tab(sg_timer_tab);
    __refresh_timer_ui();
}

/* ============================================================================
 * 2. CALENDAR & REMINDERS (tal_kv persistent)
 * ============================================================================ */
static void __cal_load_note(const lv_calendar_date_t *d)
{
    if (!sg_lbl_cal_note || !d) {
        return;
    }
    char key[28];
    snprintf(key, sizeof(key), "cal_%04u%02u%02u",
             (unsigned)d->year, (unsigned)d->month, (unsigned)d->day);
    uint8_t *val = NULL;
    size_t len = 0;
    if (tal_kv_get(key, &val, &len) == OPRT_OK && val && len > 0) {
        char buf[96];
        size_t cpy = (len < sizeof(buf) - 1) ? len : (sizeof(buf) - 1);
        memcpy(buf, val, cpy);
        buf[cpy] = '\0';
        tal_kv_free(val);
        lv_label_set_text_fmt(sg_lbl_cal_note, "%04u-%02u-%02u:\n%s",
                              (unsigned)d->year, (unsigned)d->month, (unsigned)d->day, buf);
    } else {
        lv_label_set_text_fmt(sg_lbl_cal_note, "%04u-%02u-%02u:\nTap Edit Note to add reminder.",
                              (unsigned)d->year, (unsigned)d->month, (unsigned)d->day);
    }
}

static void __on_cal_note_kb_done(const char *txt, void *ud)
{
    LV_UNUSED(ud);
    char key[28];
    snprintf(key, sizeof(key), "cal_%04u%02u%02u",
             (unsigned)sg_cal_sel.year, (unsigned)sg_cal_sel.month, (unsigned)sg_cal_sel.day);
    tal_kv_set(key, (const uint8_t *)(txt ? txt : ""), txt ? strlen(txt) : 0);
    __cal_load_note(&sg_cal_sel);
    tuya_os_native_ui_show_toast("Reminder saved");
}

static void __on_cal_edit_btn(lv_event_t *e)
{
    LV_UNUSED(e);
    char ttl[36];
    snprintf(ttl, sizeof(ttl), "Note %04u-%02u-%02u",
             (unsigned)sg_cal_sel.year, (unsigned)sg_cal_sel.month, (unsigned)sg_cal_sel.day);
    native_open_kbd(ttl, "", false, __on_cal_note_kb_done, NULL);
}

static void __on_cal_date_click(lv_event_t *e)
{
    LV_UNUSED(e);
    lv_calendar_date_t d;
    if (sg_calendar && lv_calendar_get_pressed_date(sg_calendar, &d) == LV_RESULT_OK) {
        sg_cal_sel = d;
        __cal_load_note(&sg_cal_sel);
    }
}

static void __build_calendar_app(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_CALENDAR, "Calendar", "Note+", __on_cal_edit_btn);

    POSIX_TM_S tm;
    native_get_local_tm(&tm);
    sg_cal_sel.year = (uint16_t)(1900 + tm.tm_year);
    sg_cal_sel.month = (int8_t)(1 + tm.tm_mon);
    sg_cal_sel.day = (int8_t)tm.tm_mday;

    sg_calendar = lv_calendar_create(body);
    lv_obj_set_size(sg_calendar, 300, 260);
    lv_obj_set_pos(sg_calendar, 10, 8);
    lv_calendar_header_arrow_create(sg_calendar);
    lv_calendar_set_today_date(sg_calendar, sg_cal_sel.year, sg_cal_sel.month, sg_cal_sel.day);
    lv_calendar_set_showed_date(sg_calendar, sg_cal_sel.year, sg_cal_sel.month);
    lv_obj_set_style_bg_color(sg_calendar, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_border_color(sg_calendar, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_radius(sg_calendar, 14, 0);
    lv_obj_add_event_cb(sg_calendar, __on_cal_date_click, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *ncard = lv_obj_create(body);
    lv_obj_set_size(ncard, 300, 120);
    lv_obj_set_pos(ncard, 10, 276);
    lv_obj_set_style_bg_color(ncard, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_border_color(ncard, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(ncard, 1, 0);
    lv_obj_set_style_radius(ncard, 14, 0);
    lv_obj_set_style_pad_all(ncard, 10, 0);

    sg_lbl_cal_note = lv_label_create(ncard);
    lv_obj_set_width(sg_lbl_cal_note, 276);
    lv_label_set_long_mode(sg_lbl_cal_note, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_color(sg_lbl_cal_note, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_lbl_cal_note, native_font_sm(), 0);
    __cal_load_note(&sg_cal_sel);
}

/* ============================================================================
 * 3. RF RADAR (PSRAM Canvas + Live Wi-Fi & BLE List)
 * ============================================================================ */
static uint32_t __hash_str(const char *s)
{
    uint32_t h = 2166136261u;
    while (s && *s) {
        h ^= (uint8_t)(*s++);
        h *= 16777619u;
    }
    return h;
}

static void __redraw_radar(void)
{
    if (!sg_radar_canvas || !sg_radar_buf) {
        return;
    }
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_canvas_fill_bg(sg_radar_canvas, lv_color_hex(0x070B10), LV_OPA_COVER);

    lv_layer_t layer;
    lv_canvas_init_layer(sg_radar_canvas, &layer);

    int32_t cx = RADAR_W / 2;
    int32_t cy = RADAR_H / 2;

    lv_draw_arc_dsc_t adsc;
    lv_draw_arc_dsc_init(&adsc);
    adsc.color = lv_color_hex(0x163A2E);
    adsc.width = 1;
    adsc.center.x = cx;
    adsc.center.y = cy;
    adsc.start_angle = 0;
    adsc.end_angle = 360;
    for (int r = 24; r <= 68; r += 22) {
        adsc.radius = (uint16_t)r;
        lv_draw_arc(&layer, &adsc);
    }

    /* Sweep beam line */
    float rad = (float)sg_radar_angle * 3.1415926f / 180.0f;
    lv_draw_line_dsc_t ldsc;
    lv_draw_line_dsc_init(&ldsc);
    ldsc.color = lv_color_hex(p->c_green);
    ldsc.width = 2;
    ldsc.p1.x = (lv_value_precise_t)cx;
    ldsc.p1.y = (lv_value_precise_t)cy;
    ldsc.p2.x = (lv_value_precise_t)(cx + (int32_t)(cosf(rad) * 68.0f));
    ldsc.p2.y = (lv_value_precise_t)(cy + (int32_t)(sinf(rad) * 68.0f));
    lv_draw_line(&layer, &ldsc);

    lv_draw_rect_dsc_t rdsc;
    lv_draw_rect_dsc_init(&rdsc);
    rdsc.radius = LV_RADIUS_CIRCLE;

    /* Plot Wi-Fi APs (Blue) */
    for (uint32_t i = 0; i < g_native_os.wifi_cnt; i++) {
        int rssi = g_native_os.wifi_aps[i].rssi;
        int dist = (-rssi - 25) * 65 / 70;
        if (dist < 10) dist = 10;
        if (dist > 64) dist = 64;
        float ang = (float)(__hash_str(g_native_os.wifi_aps[i].ssid) % 360u) * 3.1415926f / 180.0f;
        int px = cx + (int)(cosf(ang) * dist);
        int py = cy + (int)(sinf(ang) * dist);
        rdsc.bg_color = lv_color_hex(p->c_accent);
        lv_area_t a = { px - 4, py - 4, px + 4, py + 4 };
        lv_draw_rect(&layer, &rdsc, &a);
    }

    /* Plot BLE Devices (Emerald) */
    for (uint32_t i = 0; i < g_native_os.ble_cnt; i++) {
        int rssi = g_native_os.ble_devs[i].rssi;
        int dist = (-rssi - 25) * 65 / 70;
        if (dist < 10) dist = 10;
        if (dist > 64) dist = 64;
        float ang = (float)((g_native_os.ble_devs[i].addr[0] * 37u + i * 53u) % 360u) * 3.1415926f / 180.0f;
        int px = cx + (int)(cosf(ang) * dist);
        int py = cy + (int)(sinf(ang) * dist);
        rdsc.bg_color = lv_color_hex(p->c_green);
        lv_area_t a = { px - 3, py - 3, px + 3, py + 3 };
        lv_draw_rect(&layer, &rdsc, &a);
    }

    lv_canvas_finish_layer(sg_radar_canvas, &layer);
}

static void __refresh_radar_list(void)
{
    if (!sg_radar_list) {
        return;
    }
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_clean(sg_radar_list);

    if (!sg_radar_show_ble) {
        if (g_native_os.wifi_cnt == 0) {
            lv_obj_t *l = lv_label_create(sg_radar_list);
            lv_label_set_text(l, "Tap Sweep to scan nearby Wi-Fi & BLE...");
            lv_obj_set_style_text_color(l, lv_color_hex(p->c_muted), 0);
        }
        for (uint32_t i = 0; i < g_native_os.wifi_cnt; i++) {
            lv_obj_t *row = lv_obj_create(sg_radar_list);
            lv_obj_set_size(row, 294, 34);
            lv_obj_set_style_bg_color(row, lv_color_hex(p->c_surface), 0);
            lv_obj_set_style_border_color(row, lv_color_hex(p->c_border), 0);
            lv_obj_set_style_border_width(row, 1, 0);
            lv_obj_set_style_radius(row, 8, 0);
            lv_obj_set_style_pad_all(row, 6, 0);
            lv_obj_t *l = lv_label_create(row);
            lv_label_set_text_fmt(l, "[WiFi] %s (%d dBm)",
                                  g_native_os.wifi_aps[i].ssid, (int)g_native_os.wifi_aps[i].rssi);
            lv_obj_set_style_text_color(l, lv_color_hex(p->c_text), 0);
            lv_obj_set_style_text_font(l, native_font_sm(), 0);
        }
    } else {
        if (g_native_os.ble_cnt == 0) {
            lv_obj_t *l = lv_label_create(sg_radar_list);
            lv_label_set_text(l, "No BLE beacons yet. Tap Sweep.");
            lv_obj_set_style_text_color(l, lv_color_hex(p->c_muted), 0);
        }
        for (uint32_t i = 0; i < g_native_os.ble_cnt; i++) {
            const tuya_os_ble_dev_t *d = &g_native_os.ble_devs[i];
            lv_obj_t *row = lv_obj_create(sg_radar_list);
            lv_obj_set_size(row, 294, 34);
            lv_obj_set_style_bg_color(row, lv_color_hex(p->c_surface), 0);
            lv_obj_set_style_border_color(row, lv_color_hex(p->c_border), 0);
            lv_obj_set_style_border_width(row, 1, 0);
            lv_obj_set_style_radius(row, 8, 0);
            lv_obj_set_style_pad_all(row, 6, 0);
            lv_obj_t *l = lv_label_create(row);
            lv_label_set_text_fmt(l, "[BLE] %s (%s) %d dBm",
                                  d->name[0] ? d->name : "Unnamed",
                                  d->vendor[0] ? d->vendor : "--", (int)d->rssi);
            lv_obj_set_style_text_color(l, lv_color_hex(p->c_green), 0);
            lv_obj_set_style_text_font(l, native_font_sm(), 0);
        }
    }
}

static void __on_radar_sweep(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_rf_scan) {
        g_native_os.cb.on_rf_scan();
    }
    tuya_os_native_ui_show_toast("RF Sweep started...");
}

static void __on_radar_tab(lv_event_t *e)
{
    sg_radar_show_ble = ((uintptr_t)lv_event_get_user_data(e) != 0);
    __refresh_radar_list();
}

static void __build_rf_radar_app(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_RF_RADAR, "RF Radar", "Sweep", __on_radar_sweep);

    if (!sg_radar_buf) {
        sg_radar_buf = (uint16_t *)tal_psram_malloc(RADAR_W * RADAR_H * sizeof(uint16_t));
    }
    sg_radar_canvas = lv_canvas_create(body);
    lv_obj_set_pos(sg_radar_canvas, 12, 8);
    if (sg_radar_buf) {
        lv_canvas_set_buffer(sg_radar_canvas, sg_radar_buf, RADAR_W, RADAR_H, LV_COLOR_FORMAT_RGB565);
    }
    lv_obj_set_style_radius(sg_radar_canvas, 12, 0);
    lv_obj_set_style_clip_corner(sg_radar_canvas, true, 0);

    lv_obj_t *trow = lv_obj_create(body);
    lv_obj_remove_style_all(trow);
    lv_obj_set_size(trow, 296, 36);
    lv_obj_set_pos(trow, 12, 162);
    lv_obj_set_flex_flow(trow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(trow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *bw = lv_button_create(trow);
    lv_obj_set_size(bw, 144, 32);
    lv_obj_set_style_bg_color(bw, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_radius(bw, 8, 0);
    lv_obj_add_event_cb(bw, __on_radar_tab, LV_EVENT_CLICKED, (void *)0);
    lv_obj_t *lw = lv_label_create(bw);
    lv_label_set_text_fmt(lw, "Wi-Fi (%u)", (unsigned)g_native_os.wifi_cnt);
    lv_obj_set_style_text_color(lw, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(lw);

    lv_obj_t *bb = lv_button_create(trow);
    lv_obj_set_size(bb, 144, 32);
    lv_obj_set_style_bg_color(bb, lv_color_hex(p->c_green), 0);
    lv_obj_set_style_radius(bb, 8, 0);
    lv_obj_add_event_cb(bb, __on_radar_tab, LV_EVENT_CLICKED, (void *)1);
    lv_obj_t *lb = lv_label_create(bb);
    lv_label_set_text_fmt(lb, "BLE (%u)", (unsigned)g_native_os.ble_cnt);
    lv_obj_set_style_text_color(lb, lv_color_hex(0x000000), 0);
    lv_obj_center(lb);

    sg_radar_list = lv_obj_create(body);
    lv_obj_remove_style_all(sg_radar_list);
    lv_obj_set_size(sg_radar_list, 296, 198);
    lv_obj_set_pos(sg_radar_list, 12, 204);
    lv_obj_set_flex_flow(sg_radar_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(sg_radar_list, 6, 0);
    lv_obj_set_scrollbar_mode(sg_radar_list, LV_SCROLLBAR_MODE_AUTO);

    __redraw_radar();
    __refresh_radar_list();
}

/* ============================================================================
 * 4. LIVING ORB AI (Animated Orb + Mic Wake + Type Keyboard + Groq/Tuya Switch)
 * ============================================================================ */
static void __on_orb_mode_toggle(lv_event_t *e)
{
    LV_UNUSED(e);
    sg_ai_use_groq = !sg_ai_use_groq;
    if (sg_btn_ai_mode) {
        lv_obj_t *l = lv_obj_get_child(sg_btn_ai_mode, 0);
        if (l) {
            lv_label_set_text(l, sg_ai_use_groq ? "Groq AI" : "Tuya AI");
        }
    }
}

static void __on_orb_mic(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_ai_wake) {
        g_native_os.cb.on_ai_wake();
    }
    tuya_os_native_ui_on_ai_text(false, "Listening... speak into board mic.");
}

static void __on_orb_stop(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_ai_stop) {
        g_native_os.cb.on_ai_stop();
    }
}

static void __on_orb_kb_done(const char *txt, void *ud)
{
    LV_UNUSED(ud);
    if (!txt || !txt[0]) {
        return;
    }
    tuya_os_native_ui_on_ai_text(true, txt);
    sg_orb_mode = 2; /* THINKING */
    if (sg_lbl_orb_state) {
        lv_label_set_text(sg_lbl_orb_state, "THINKING");
    }
    if (g_native_os.cb.on_ai_text) {
        g_native_os.cb.on_ai_text(txt, sg_ai_use_groq);
    }
}

static void __on_orb_type(lv_event_t *e)
{
    LV_UNUSED(e);
    native_open_kbd(sg_ai_use_groq ? "Ask Groq Cloud AI" : "Ask Tuya AI", "", false, __on_orb_kb_done, NULL);
}

static void __build_orb_ai_app(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_ORB_AI, "Living Orb AI",
                                             sg_ai_use_groq ? "Groq AI" : "Tuya AI",
                                             __on_orb_mode_toggle);
    lv_obj_t *hdr = lv_obj_get_child(g_native_os.pages[TUYA_OS_APP_ORB_AI], 0);
    if (hdr && lv_obj_get_child_count(hdr) >= 3) {
        sg_btn_ai_mode = lv_obj_get_child(hdr, 2);
    }

    /* Animated Orb Stage */
    lv_obj_t *orb_box = lv_obj_create(body);
    lv_obj_remove_style_all(orb_box);
    lv_obj_set_size(orb_box, 126, 126);
    lv_obj_set_pos(orb_box, 97, 8);

    sg_orb_arc1 = lv_arc_create(orb_box);
    lv_obj_set_size(sg_orb_arc1, 122, 122);
    lv_obj_center(sg_orb_arc1);
    lv_arc_set_bg_angles(sg_orb_arc1, 0, 360);
    lv_arc_set_value(sg_orb_arc1, 70);
    lv_obj_clear_flag(sg_orb_arc1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(sg_orb_arc1, lv_color_hex(p->c_surface2), LV_PART_MAIN);
    lv_obj_set_style_arc_color(sg_orb_arc1, lv_color_hex(p->c_purple), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(sg_orb_arc1, 6, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(sg_orb_arc1, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sg_orb_arc1, LV_OPA_TRANSP, LV_PART_KNOB);

    sg_orb_arc2 = lv_arc_create(orb_box);
    lv_obj_set_size(sg_orb_arc2, 96, 96);
    lv_obj_center(sg_orb_arc2);
    lv_arc_set_bg_angles(sg_orb_arc2, 0, 360);
    lv_arc_set_value(sg_orb_arc2, 55);
    lv_obj_clear_flag(sg_orb_arc2, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(sg_orb_arc2, lv_color_hex(p->c_surface2), LV_PART_MAIN);
    lv_obj_set_style_arc_color(sg_orb_arc2, lv_color_hex(p->c_accent), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(sg_orb_arc2, 5, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(sg_orb_arc2, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sg_orb_arc2, LV_OPA_TRANSP, LV_PART_KNOB);

    sg_orb_core = lv_obj_create(orb_box);
    lv_obj_remove_style_all(sg_orb_core);
    lv_obj_set_size(sg_orb_core, 56, 56);
    lv_obj_center(sg_orb_core);
    lv_obj_set_style_radius(sg_orb_core, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(sg_orb_core, lv_color_hex(p->c_purple), 0);
    lv_obj_set_style_bg_opa(sg_orb_core, LV_OPA_COVER, 0);

    sg_lbl_orb_state = lv_label_create(body);
    lv_label_set_text(sg_lbl_orb_state, "IDLE");
    lv_obj_set_style_text_color(sg_lbl_orb_state, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(sg_lbl_orb_state, native_font_sm(), 0);
    lv_obj_align(sg_lbl_orb_state, LV_ALIGN_TOP_MID, 0, 136);

    /* Scrollable Chat Log */
    sg_ai_chat_box = lv_obj_create(body);
    lv_obj_set_size(sg_ai_chat_box, 296, 182);
    lv_obj_set_pos(sg_ai_chat_box, 12, 158);
    lv_obj_set_style_bg_color(sg_ai_chat_box, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_border_color(sg_ai_chat_box, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_border_width(sg_ai_chat_box, 1, 0);
    lv_obj_set_style_radius(sg_ai_chat_box, 14, 0);
    lv_obj_set_style_pad_all(sg_ai_chat_box, 10, 0);
    lv_obj_set_flex_flow(sg_ai_chat_box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(sg_ai_chat_box, 6, 0);
    lv_obj_set_scrollbar_mode(sg_ai_chat_box, LV_SCROLLBAR_MODE_AUTO);

    lv_obj_t *welcome = lv_label_create(sg_ai_chat_box);
    lv_obj_set_width(welcome, 270);
    lv_label_set_long_mode(welcome, LV_LABEL_LONG_WRAP);
    lv_label_set_text(welcome, "AI: Ready. Tap Mic to speak or Type to ask anything.");
    lv_obj_set_style_text_color(welcome, lv_color_hex(p->c_muted), 0);
    lv_obj_set_style_text_font(welcome, native_font_sm(), 0);

    /* Bottom Action Controls */
    lv_obj_t *arow = lv_obj_create(body);
    lv_obj_remove_style_all(arow);
    lv_obj_set_size(arow, 296, 52);
    lv_obj_set_pos(arow, 12, 348);
    lv_obj_set_flex_flow(arow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(arow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *bmic = lv_button_create(arow);
    lv_obj_set_size(bmic, 108, native_btn_h(44));
    lv_obj_set_style_bg_color(bmic, lv_color_hex(p->c_purple), 0);
    lv_obj_set_style_radius(bmic, 12, 0);
    lv_obj_add_event_cb(bmic, __on_orb_mic, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lm = lv_label_create(bmic);
    lv_label_set_text(lm, LV_SYMBOL_AUDIO " Mic");
    lv_obj_set_style_text_color(lm, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(lm);

    lv_obj_t *btyp = lv_button_create(arow);
    lv_obj_set_size(btyp, 108, native_btn_h(44));
    lv_obj_set_style_bg_color(btyp, lv_color_hex(p->c_accent), 0);
    lv_obj_set_style_radius(btyp, 12, 0);
    lv_obj_add_event_cb(btyp, __on_orb_type, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lt = lv_label_create(btyp);
    lv_label_set_text(lt, LV_SYMBOL_EDIT " Type");
    lv_obj_set_style_text_color(lt, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(lt);

    lv_obj_t *bstp = lv_button_create(arow);
    lv_obj_set_size(bstp, 68, native_btn_h(44));
    lv_obj_set_style_bg_color(bstp, lv_color_hex(p->c_red), 0);
    lv_obj_set_style_radius(bstp, 12, 0);
    lv_obj_add_event_cb(bstp, __on_orb_stop, LV_EVENT_CLICKED, NULL);
    lv_obj_t *ls = lv_label_create(bstp);
    lv_label_set_text(ls, LV_SYMBOL_STOP);
    lv_obj_set_style_text_color(ls, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(ls);
}

/* ============================================================================
 * 5. CALCULATOR
 * ============================================================================ */
static void __calc_eval(void)
{
    double cur = strtod(sg_calc_disp, NULL);
    if (sg_calc_op == '+') sg_calc_acc += cur;
    else if (sg_calc_op == '-') sg_calc_acc -= cur;
    else if (sg_calc_op == '*') sg_calc_acc *= cur;
    else if (sg_calc_op == '/') sg_calc_acc = (cur != 0.0) ? (sg_calc_acc / cur) : 0.0;
    else sg_calc_acc = cur;
    snprintf(sg_calc_disp, sizeof(sg_calc_disp), "%.6g", sg_calc_acc);
}

static void __on_calc_matrix(lv_event_t *e)
{
    lv_obj_t *m = lv_event_get_target(e);
    uint32_t id = lv_buttonmatrix_get_selected_button(m);
    const char *t = lv_buttonmatrix_get_button_text(m, id);
    if (!t) return;

    if (strcmp(t, "AC") == 0) {
        snprintf(sg_calc_disp, sizeof(sg_calc_disp), "0");
        sg_calc_acc = 0.0;
        sg_calc_op = 0;
        sg_calc_fresh = true;
    } else if (strcmp(t, "<-") == 0) {
        size_t l = strlen(sg_calc_disp);
        if (l > 1) sg_calc_disp[l - 1] = '\0';
        else snprintf(sg_calc_disp, sizeof(sg_calc_disp), "0");
    } else if (strcmp(t, "=") == 0) {
        __calc_eval();
        sg_calc_op = 0;
        sg_calc_fresh = true;
    } else if (strcmp(t, "+") == 0 || strcmp(t, "-") == 0 ||
               strcmp(t, "*") == 0 || strcmp(t, "/") == 0) {
        if (sg_calc_op && !sg_calc_fresh) {
            __calc_eval();
        } else {
            sg_calc_acc = strtod(sg_calc_disp, NULL);
        }
        sg_calc_op = t[0];
        sg_calc_fresh = true;
    } else if (strcmp(t, "%") == 0) {
        double v = strtod(sg_calc_disp, NULL) / 100.0;
        snprintf(sg_calc_disp, sizeof(sg_calc_disp), "%.6g", v);
        sg_calc_fresh = true;
    } else {
        if (sg_calc_fresh) {
            snprintf(sg_calc_disp, sizeof(sg_calc_disp), "%s", strcmp(t, ".") == 0 ? "0." : t);
            sg_calc_fresh = false;
        } else if (strlen(sg_calc_disp) < 14) {
            if (!(strcmp(t, ".") == 0 && strchr(sg_calc_disp, '.'))) {
                strcat(sg_calc_disp, t);
            }
        }
    }
    if (sg_lbl_calc) {
        lv_label_set_text(sg_lbl_calc, sg_calc_disp);
    }
}

static void __build_calc_app(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_CALC, "Calculator", NULL, NULL);

    lv_obj_t *disp = lv_obj_create(body);
    lv_obj_set_size(disp, 296, 84);
    lv_obj_set_pos(disp, 12, 10);
    lv_obj_set_style_bg_color(disp, lv_color_hex(p->c_surface), 0);
    lv_obj_set_style_border_color(disp, lv_color_hex(p->c_border), 0);
    lv_obj_set_style_radius(disp, 14, 0);

    sg_lbl_calc = lv_label_create(disp);
    lv_label_set_text(sg_lbl_calc, sg_calc_disp);
    lv_obj_set_style_text_color(sg_lbl_calc, lv_color_hex(p->c_text), 0);
    lv_obj_set_style_text_font(sg_lbl_calc, native_font_xl(), 0);
    lv_obj_align(sg_lbl_calc, LV_ALIGN_RIGHT_MID, -10, 0);

    static const char *map[] = {
        "AC", "<-", "%", "/", "\n",
        "7",  "8",  "9", "*", "\n",
        "4",  "5",  "6", "-", "\n",
        "1",  "2",  "3", "+", "\n",
        "0",  ".",  "=", ""
    };
    lv_obj_t *bm = lv_buttonmatrix_create(body);
    lv_buttonmatrix_set_map(bm, map);
    lv_buttonmatrix_set_button_width(bm, 16, 2);
    lv_obj_set_size(bm, 296, 296);
    lv_obj_set_pos(bm, 12, 104);
    lv_obj_set_style_bg_color(bm, lv_color_hex(p->c_bg), 0);
    lv_obj_set_style_border_width(bm, 0, 0);
    lv_obj_set_style_bg_color(bm, lv_color_hex(p->c_surface), LV_PART_ITEMS);
    lv_obj_set_style_text_color(bm, lv_color_hex(p->c_text), LV_PART_ITEMS);
    lv_obj_set_style_radius(bm, 12, LV_PART_ITEMS);
    lv_obj_add_event_cb(bm, __on_calc_matrix, LV_EVENT_VALUE_CHANGED, NULL);
}

/* ============================================================================
 * 6. QUICK NOTES (tal_kv persistent)
 * ============================================================================ */
static void __refresh_notes_ui(void);

static void __notes_ensure_loaded(void)
{
    if (sg_notes_loaded) return;
    sg_notes_loaded = true;
    for (int i = 0; i < MAX_NOTES; i++) {
        char key[16];
        snprintf(key, sizeof(key), "note_%d", i);
        uint8_t *v = NULL;
        size_t len = 0;
        if (tal_kv_get(key, &v, &len) == OPRT_OK && v && len > 0) {
            size_t cpy = (len < sizeof(sg_notes[i]) - 1) ? len : (sizeof(sg_notes[i]) - 1);
            memcpy(sg_notes[i], v, cpy);
            sg_notes[i][cpy] = '\0';
            tal_kv_free(v);
        } else {
            sg_notes[i][0] = '\0';
        }
    }
}

static void __on_note_kb_done(const char *txt, void *ud)
{
    int idx = (int)(intptr_t)ud;
    if (idx < 0 || idx >= MAX_NOTES) return;
    snprintf(sg_notes[idx], sizeof(sg_notes[idx]), "%s", txt ? txt : "");
    char key[16];
    snprintf(key, sizeof(key), "note_%d", idx);
    tal_kv_set(key, (const uint8_t *)sg_notes[idx], strlen(sg_notes[idx]));
    __refresh_notes_ui();
    tuya_os_native_ui_show_toast("Note saved");
}

static void __on_note_card_click(lv_event_t *e)
{
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    if (idx < 0 || idx >= MAX_NOTES) return;
    native_open_kbd("Edit Note", sg_notes[idx], false, __on_note_kb_done, (void *)(intptr_t)idx);
}

static void __on_note_new_click(lv_event_t *e)
{
    LV_UNUSED(e);
    int slot = 0;
    for (int i = 0; i < MAX_NOTES; i++) {
        if (sg_notes[i][0] == '\0') {
            slot = i;
            break;
        }
    }
    native_open_kbd("New Note", sg_notes[slot], false, __on_note_kb_done, (void *)(intptr_t)slot);
}

static void __refresh_notes_ui(void)
{
    if (!sg_notes_list) return;
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_clean(sg_notes_list);
    for (int i = 0; i < MAX_NOTES; i++) {
        lv_obj_t *btn = lv_button_create(sg_notes_list);
        lv_obj_set_size(btn, 296, native_btn_h(54));
        lv_obj_set_style_bg_color(btn, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_border_color(btn, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(btn, 1, 0);
        lv_obj_set_style_radius(btn, 12, 0);
        lv_obj_set_style_shadow_width(btn, 0, 0);
        lv_obj_add_event_cb(btn, __on_note_card_click, LV_EVENT_CLICKED, (void *)(intptr_t)i);

        lv_obj_t *l = lv_label_create(btn);
        lv_label_set_text_fmt(l, "#%d  %s", i + 1,
                              sg_notes[i][0] ? sg_notes[i] : "(empty - tap to write)");
        lv_obj_set_style_text_color(l, lv_color_hex(sg_notes[i][0] ? p->c_text : p->c_muted), 0);
        lv_obj_set_style_text_font(l, native_font_sm(), 0);
        lv_obj_set_width(l, 274);
        lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
        lv_obj_align(l, LV_ALIGN_LEFT_MID, 0, 0);
    }
}

static void __build_notes_app(void)
{
    __notes_ensure_loaded();
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_NOTES, "Notes", "+ New", __on_note_new_click);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 12, 0);
    lv_obj_set_style_pad_row(body, 8, 0);
    sg_notes_list = body;
    __refresh_notes_ui();
}

/* ============================================================================
 * 7. PAINT STUDIO (PSRAM Canvas + Brush + Color Swatches + Clear + Save)
 * ============================================================================ */
static void __paint_clear_canvas(void)
{
    if (!sg_paint_canvas || !sg_paint_buf) return;
    lv_canvas_fill_bg(sg_paint_canvas, lv_color_hex(0x0D1117), LV_OPA_COVER);
}

static void __on_paint_clear(lv_event_t *e)
{
    LV_UNUSED(e);
    __paint_clear_canvas();
}

static void __on_paint_save(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_paint_save && sg_paint_buf) {
        g_native_os.cb.on_paint_save(PAINT_W, PAINT_H, sg_paint_buf);
    }
    tuya_os_native_ui_show_toast("Drawing saved!");
}

static void __on_paint_color(lv_event_t *e)
{
    sg_paint_color = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
}

static void __on_paint_brush(lv_event_t *e)
{
    sg_paint_brush = (int32_t)(intptr_t)lv_event_get_user_data(e);
}

static void __on_paint_touch(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
        sg_paint_lx = -1;
        sg_paint_ly = -1;
        return;
    }
    if (code != LV_EVENT_PRESSING || !sg_paint_canvas || !sg_paint_buf) {
        return;
    }
    lv_indev_t *ind = lv_indev_active();
    if (!ind) return;
    lv_point_t pt;
    lv_indev_get_point(ind, &pt);

    lv_area_t coords;
    lv_obj_get_coords(sg_paint_canvas, &coords);
    int32_t x = pt.x - coords.x1;
    int32_t y = pt.y - coords.y1;
    if (x < 0 || x >= PAINT_W || y < 0 || y >= PAINT_H) {
        return;
    }

    lv_layer_t layer;
    lv_canvas_init_layer(sg_paint_canvas, &layer);
    lv_draw_line_dsc_t ld;
    lv_draw_line_dsc_init(&ld);
    ld.color = lv_color_hex(sg_paint_color);
    ld.width = sg_paint_brush;
    ld.round_start = 1;
    ld.round_end = 1;
    ld.p1.x = (lv_value_precise_t)(sg_paint_lx >= 0 ? sg_paint_lx : x);
    ld.p1.y = (lv_value_precise_t)(sg_paint_ly >= 0 ? sg_paint_ly : y);
    ld.p2.x = (lv_value_precise_t)x;
    ld.p2.y = (lv_value_precise_t)y;
    lv_draw_line(&layer, &ld);
    lv_canvas_finish_layer(sg_paint_canvas, &layer);

    sg_paint_lx = x;
    sg_paint_ly = y;
}

static void __build_paint_app(void)
{
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_PAINT, "Paint Studio", "Save", __on_paint_save);

    if (!sg_paint_buf) {
        sg_paint_buf = (uint16_t *)tal_psram_malloc(PAINT_W * PAINT_H * sizeof(uint16_t));
    }
    sg_paint_canvas = lv_canvas_create(body);
    lv_obj_set_pos(sg_paint_canvas, 12, 8);
    if (sg_paint_buf) {
        lv_canvas_set_buffer(sg_paint_canvas, sg_paint_buf, PAINT_W, PAINT_H, LV_COLOR_FORMAT_RGB565);
    }
    lv_obj_set_style_radius(sg_paint_canvas, 12, 0);
    lv_obj_set_style_clip_corner(sg_paint_canvas, true, 0);
    lv_obj_add_flag(sg_paint_canvas, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(sg_paint_canvas, __on_paint_touch, LV_EVENT_ALL, NULL);
    if (!sg_paint_inited) {
        __paint_clear_canvas();
        sg_paint_inited = true;
    }

    /* Palette Swatches */
    static const uint32_t pal[6] = { 0xFFFFFF, 0x4F8CFF, 0x10B981, 0xF59E0B, 0xF43F5E, 0x0D1117 };
    lv_obj_t *prow = lv_obj_create(body);
    lv_obj_remove_style_all(prow);
    lv_obj_set_size(prow, 296, 40);
    lv_obj_set_pos(prow, 12, 272);
    lv_obj_set_flex_flow(prow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(prow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    for (int i = 0; i < 6; i++) {
        lv_obj_t *sw = lv_button_create(prow);
        lv_obj_set_size(sw, 38, 34);
        lv_obj_set_style_bg_color(sw, lv_color_hex(pal[i]), 0);
        lv_obj_set_style_border_color(sw, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(sw, 2, 0);
        lv_obj_set_style_radius(sw, 10, 0);
        lv_obj_add_event_cb(sw, __on_paint_color, LV_EVENT_CLICKED, (void *)(uintptr_t)pal[i]);
    }

    /* Brush Sizes + Clear */
    lv_obj_t *brow = lv_obj_create(body);
    lv_obj_remove_style_all(brow);
    lv_obj_set_size(brow, 296, 42);
    lv_obj_set_pos(brow, 12, 318);
    lv_obj_set_flex_flow(brow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(brow, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    const int bsizes[3] = { 3, 6, 12 };
    const char *blbls[3] = { "Fine", "Med", "Bold" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = lv_button_create(brow);
        lv_obj_set_size(b, 66, 34);
        lv_obj_set_style_bg_color(b, lv_color_hex(p->c_surface2), 0);
        lv_obj_set_style_radius(b, 10, 0);
        lv_obj_add_event_cb(b, __on_paint_brush, LV_EVENT_CLICKED, (void *)(intptr_t)bsizes[i]);
        lv_obj_t *l = lv_label_create(b);
        lv_label_set_text(l, blbls[i]);
        lv_obj_set_style_text_color(l, lv_color_hex(p->c_text), 0);
        lv_obj_center(l);
    }
    lv_obj_t *bclr = lv_button_create(brow);
    lv_obj_set_size(bclr, 76, 34);
    lv_obj_set_style_bg_color(bclr, lv_color_hex(p->c_red), 0);
    lv_obj_set_style_radius(bclr, 10, 0);
    lv_obj_add_event_cb(bclr, __on_paint_clear, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lcl = lv_label_create(bclr);
    lv_label_set_text(lcl, "Clear");
    lv_obj_set_style_text_color(lcl, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(lcl);
}

/* ============================================================================
 * 8. NEWS READER (WS Headline Cards -> Click opens Cloud Browser)
 * ============================================================================ */
static void __on_news_refresh(lv_event_t *e)
{
    LV_UNUSED(e);
    if (g_native_os.cb.on_news_req) {
        g_native_os.cb.on_news_req();
    }
    tuya_os_native_ui_show_toast("Fetching headlines...");
}

static void __on_news_card_click(lv_event_t *e)
{
    uint32_t idx = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    if (idx < sg_news_cnt && sg_news[idx].url[0] && g_native_os.cb.on_browser_open) {
        g_native_os.cb.on_browser_open(sg_news[idx].url);
    }
}

static void __refresh_news_ui(void)
{
    if (!sg_news_list) return;
    native_os_prefs_t *p = &g_native_os.prefs;
    lv_obj_clean(sg_news_list);
    if (sg_news_cnt == 0) {
        lv_obj_t *l = lv_label_create(sg_news_list);
        lv_label_set_text(l, "Tap Sync to load live Hacker News headlines.\nTap any headline to open in Cloud Browser.");
        lv_obj_set_style_text_color(l, lv_color_hex(p->c_muted), 0);
        lv_obj_set_width(l, 290);
        lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        return;
    }
    for (uint32_t i = 0; i < sg_news_cnt; i++) {
        lv_obj_t *card = lv_button_create(sg_news_list);
        lv_obj_set_size(card, 296, LV_SIZE_CONTENT);
        lv_obj_set_style_bg_color(card, lv_color_hex(p->c_surface), 0);
        lv_obj_set_style_border_color(card, lv_color_hex(p->c_border), 0);
        lv_obj_set_style_border_width(card, 1, 0);
        lv_obj_set_style_radius(card, 12, 0);
        lv_obj_set_style_shadow_width(card, 0, 0);
        lv_obj_set_style_pad_all(card, 10, 0);
        lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(card, 4, 0);
        lv_obj_add_event_cb(card, __on_news_card_click, LV_EVENT_CLICKED, (void *)(uintptr_t)i);

        lv_obj_t *lt = lv_label_create(card);
        lv_label_set_text(lt, sg_news[i].title);
        lv_obj_set_width(lt, 274);
        lv_label_set_long_mode(lt, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_color(lt, lv_color_hex(p->c_text), 0);
        lv_obj_set_style_text_font(lt, native_font_sm(), 0);

        lv_obj_t *lm = lv_label_create(card);
        lv_label_set_text(lm, sg_news[i].meta);
        lv_obj_set_style_text_color(lm, lv_color_hex(p->c_accent), 0);
        lv_obj_set_style_text_font(lm, &lv_font_montserrat_12, 0);
    }
}

static void __build_news_app(void)
{
    lv_obj_t *body = native_create_app_shell(TUYA_OS_APP_NEWS, "Tech News", "Sync", __on_news_refresh);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(body, 12, 0);
    lv_obj_set_style_pad_row(body, 8, 0);
    sg_news_list = body;
    __refresh_news_ui();
}

/* ============================================================================
 * Public Hooks Called by tuya_os_native_ui.c
 * ============================================================================ */
void native_apps_build_all(void)
{
    __build_timer_app();
    __build_calendar_app();
    __build_rf_radar_app();
    __build_orb_ai_app();
    __build_calc_app();
    __build_notes_app();
    __build_paint_app();
    __build_news_app();
}

void native_apps_tick_1s(void)
{
    if (sg_pomo_run && sg_pomo_left > 0) {
        sg_pomo_left--;
        if (sg_pomo_left == 0) {
            sg_pomo_run = false;
            tuya_os_native_ui_show_toast("Pomodoro Done!");
            if (g_native_os.cb.on_chime_req) {
                g_native_os.cb.on_chime_req("pomodoro");
            }
        }
    }
    if (sg_cd_run && sg_cd_left > 0) {
        sg_cd_left--;
        if (sg_cd_left == 0) {
            sg_cd_run = false;
            tuya_os_native_ui_show_toast("Timer Finished!");
            if (g_native_os.cb.on_chime_req) {
                g_native_os.cb.on_chime_req("timer");
            }
        }
    }
    __sync_bg_timer();
    __refresh_timer_ui();

    if (sg_lbl_big_clk && sg_lbl_big_date) {
        POSIX_TM_S tm;
        native_get_local_tm(&tm);
        char clk[24];
        native_format_clock(clk, sizeof(clk), &tm, true);
        lv_label_set_text(sg_lbl_big_clk, clk);
        lv_label_set_text_fmt(sg_lbl_big_date, "%04d-%02d-%02d",
                              1900 + tm.tm_year, 1 + tm.tm_mon, tm.tm_mday);
    }
}

void native_apps_tick_anim(void)
{
    static uint8_t sg_anim_div = 0;
    sg_orb_phase++;
    sg_anim_div ^= 1;
    if (g_native_os.active_app == TUYA_OS_APP_RF_RADAR) {
        if (sg_anim_div) {
            sg_radar_angle = (uint16_t)((sg_radar_angle + 6) % 360);
            __redraw_radar();
        }
    } else if (g_native_os.active_app == TUYA_OS_APP_ORB_AI && sg_orb_arc1 && sg_orb_arc2) {
        uint16_t spd1 = (sg_orb_mode == 2) ? 16 : (sg_orb_mode == 1 ? 10 : 4);
        uint16_t a1 = (uint16_t)((sg_orb_phase * spd1) % 360);
        uint16_t a2 = (uint16_t)(360 - ((sg_orb_phase * (spd1 + 3)) % 360));
        lv_arc_set_rotation(sg_orb_arc1, a1);
        lv_arc_set_rotation(sg_orb_arc2, a2);
        if (sg_orb_core) {
            int pulse = (sg_orb_phase % 12 < 6) ? (sg_orb_phase % 6) : (6 - (sg_orb_phase % 6));
            int sz = (sg_orb_mode > 0) ? (54 + pulse * 3) : (52 + pulse);
            lv_obj_set_size(sg_orb_core, sz, sz);
            lv_obj_center(sg_orb_core);
        }
    }
}

void native_apps_on_enter(tuya_os_app_id_t id)
{
    if (id == TUYA_OS_APP_RF_RADAR && g_native_os.cb.on_rf_scan &&
        g_native_os.wifi_cnt == 0 && g_native_os.ble_cnt == 0) {
        g_native_os.cb.on_rf_scan();
    } else if (id == TUYA_OS_APP_NEWS && sg_news_cnt == 0 && g_native_os.cb.on_news_req) {
        g_native_os.cb.on_news_req();
    } else if (id == TUYA_OS_APP_CALENDAR && sg_calendar) {
        __cal_load_note(&sg_cal_sel);
    }
}

void native_apps_on_wifi_updated(void)
{
    if (g_native_os.active_app == TUYA_OS_APP_RF_RADAR) {
        __refresh_radar_list();
        __redraw_radar();
    }
}

void native_apps_on_ble_updated(void)
{
    if (g_native_os.active_app == TUYA_OS_APP_RF_RADAR) {
        __refresh_radar_list();
        __redraw_radar();
    }
}

void native_apps_on_ai_text(bool is_user, const char *text)
{
    if (!sg_ai_chat_box || !text || !text[0]) return;
    native_os_prefs_t *p = &g_native_os.prefs;
    if (!is_user) {
        sg_orb_mode = 0;
        if (sg_lbl_orb_state) {
            lv_label_set_text(sg_lbl_orb_state, "READY");
        }
    }
    while (lv_obj_get_child_count(sg_ai_chat_box) > 10) {
        lv_obj_del(lv_obj_get_child(sg_ai_chat_box, 0));
    }
    lv_obj_t *lbl = lv_label_create(sg_ai_chat_box);
    lv_obj_set_width(lbl, 270);
    lv_label_set_long_mode(lbl, LV_LABEL_LONG_WRAP);
    lv_label_set_text_fmt(lbl, "%s: %s", is_user ? "You" : "AI", text);
    lv_obj_set_style_text_color(lbl, lv_color_hex(is_user ? p->c_accent : p->c_text), 0);
    lv_obj_set_style_text_font(lbl, native_font_sm(), 0);
    lv_obj_scroll_to_view(lbl, LV_ANIM_ON);
}

void native_apps_on_ai_state(const char *ai_state)
{
    if (!ai_state) return;
    native_os_prefs_t *p = &g_native_os.prefs;
    if (strstr(ai_state, "Listen") != NULL) sg_orb_mode = 1;
    else if (strstr(ai_state, "Think") != NULL) sg_orb_mode = 2;
    else if (strstr(ai_state, "Speak") != NULL) sg_orb_mode = 3;
    else sg_orb_mode = 0;

    if (sg_lbl_orb_state) {
        lv_label_set_text(sg_lbl_orb_state, ai_state);
    }
    if (sg_orb_core) {
        uint32_t col = p->c_purple;
        if (sg_orb_mode == 1) col = p->c_green;
        else if (sg_orb_mode == 2) col = p->c_amber;
        else if (sg_orb_mode == 3) col = p->c_accent;
        lv_obj_set_style_bg_color(sg_orb_core, lv_color_hex(col), 0);
    }
}

void native_apps_on_news(const char *json_payload)
{
    if (!json_payload) return;
    /* Lightweight line/item parser expecting pipe or JSON "title":"...","meta":"...","url":"..." */
    sg_news_cnt = 0;
    const char *cursor = json_payload;
    while (sg_news_cnt < TUYA_OS_MAX_NEWS) {
        const char *tp = strstr(cursor, "\"title\":\"");
        if (!tp) break;
        tp += 9;
        native_news_item_t *it = &sg_news[sg_news_cnt];
        memset(it, 0, sizeof(*it));
        size_t i = 0;
        while (*tp && *tp != '"' && i + 1 < sizeof(it->title)) {
            if (*tp == '\\' && *(tp + 1)) tp++;
            it->title[i++] = *tp++;
        }
        const char *mp = strstr(tp, "\"meta\":\"");
        const char *up = strstr(tp, "\"url\":\"");
        if (mp && (!up || mp < up)) {
            mp += 8;
            i = 0;
            while (*mp && *mp != '"' && i + 1 < sizeof(it->meta)) {
                if (*mp == '\\' && *(mp + 1)) mp++;
                it->meta[i++] = *mp++;
            }
        }
        if (up) {
            up += 7;
            i = 0;
            while (*up && *up != '"' && i + 1 < sizeof(it->url)) {
                if (*up == '\\' && *(up + 1)) up++;
                it->url[i++] = *up++;
            }
            cursor = up;
        } else {
            cursor = tp;
        }
        sg_news_cnt++;
    }
    __refresh_news_ui();
}
