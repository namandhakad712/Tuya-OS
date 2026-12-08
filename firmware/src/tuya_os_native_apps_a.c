/**
 * @file tuya_os_native_apps_a.c
 * @brief Tuya Home OS apps: Timer Suite, Calendar, Browser, RF Radar, Bayer Paint
 */

#include "tuya_os_native_priv.h"

/* ================= common wrappers ================= */
void app_build_all(void)
{
    apps_build_a();
    apps_build_b();
}

void app_tick_1s(void)
{
    apps_tick_a();
    apps_tick_b();
}

void app_tick_anim(void)
{
    apps_anim_a();
    apps_anim_b();
}

void app_on_enter(tuya_os_app_id_t id)
{
    apps_enter_a(id);
    apps_enter_b(id);
}

void app_on_sync(void)
{
    apps_sync_a();
    apps_sync_b();
}

void app_on_wifi(void)
{
    apps_wifi_a();
}

void app_on_ble(void)
{
    apps_ble_a();
}

static uint16_t c565(uint32_t hex)
{
    return (uint16_t)((((hex >> 19) & 0x1F) << 11) | (((hex >> 10) & 0x3F) << 5) | ((hex >> 3) & 0x1F));
}

/* ============================================================================
 * TIMER SUITE
 * ========================================================================== */
static uint8_t  s_tmode      = 0; /* 0 pomo 1 count 2 clock 3 watch */
static int32_t  s_pomo_left  = 1500;
static int32_t  s_pomo_total = 1500;
static uint8_t  s_pomo_cycle = 1;
static bool     s_pomo_run   = false;
static int32_t  s_cd_left    = 300;
static bool     s_cd_run     = false;
static int32_t  s_sw_cs      = 0;
static bool     s_sw_run     = false;
static int32_t  s_laps[6];
static uint8_t  s_lap_cnt    = 0;

static lv_obj_t *s_pomo_lbl, *s_pomo_phase, *s_pomo_btn, *s_pomo_dots;
static lv_obj_t *s_cd_lbl, *s_cd_btn;
static lv_obj_t *s_sw_lbl, *s_sw_btn, *s_lap_box;
static lv_obj_t *s_clk_cv, *s_clk_dig, *s_world[3];
static uint16_t *s_clk_buf = NULL;

static void timer_build(void);
static void timer_rebuild_async(void) { timer_build(); }
static void radar_rebuild_async(void);
static void cal_refresh_async(void);

static void on_pomo_toggle(lv_event_t *e)
{
    (void)e;
    s_pomo_run = !s_pomo_run;
    if (s_pomo_run && s_pomo_left == 0) s_pomo_left = s_pomo_total;
    if (s_pomo_btn) {
        lv_obj_t *l = lv_obj_get_child(s_pomo_btn, 0);
        if (l) lv_label_set_text(l, s_pomo_run ? "Pause" : "Start Focus");
    }
    if (s_pomo_phase) lv_label_set_text(s_pomo_phase, s_pomo_run ? "FOCUS RUNNING" : "FOCUS SESSION");
}

static void on_pomo_reset(lv_event_t *e)
{
    (void)e;
    s_pomo_run = false;
    s_pomo_left = s_pomo_total;
    os_defer(timer_rebuild_async);
}

static void on_pomo_preset(lv_event_t *e)
{
    s_pomo_total = (int32_t)(intptr_t)lv_event_get_user_data(e) * 60;
    s_pomo_left  = s_pomo_total;
    s_pomo_run   = false;
    os_defer(timer_rebuild_async);
}

static void on_cd_toggle(lv_event_t *e)
{
    (void)e;
    s_cd_run = !s_cd_run;
    if (s_cd_btn) {
        lv_obj_t *l = lv_obj_get_child(s_cd_btn, 0);
        if (l) lv_label_set_text(l, s_cd_run ? "Pause" : "Start");
    }
}

static void on_cd_adj(lv_event_t *e)
{
    int32_t d = (int32_t)(intptr_t)lv_event_get_user_data(e);
    s_cd_left += d;
    if (s_cd_left < 5) s_cd_left = 5;
    if (s_cd_lbl) lv_label_set_text_fmt(s_cd_lbl, "%02d:%02d", (int)(s_cd_left / 60), (int)(s_cd_left % 60));
}

static void on_cd_preset(lv_event_t *e)
{
    s_cd_left = (int32_t)(intptr_t)lv_event_get_user_data(e);
    s_cd_run  = false;
    os_defer(timer_rebuild_async);
}

static void on_cd_reset(lv_event_t *e)
{
    (void)e;
    s_cd_left = 300;
    s_cd_run  = false;
    os_defer(timer_rebuild_async);
}

static void on_sw_toggle(lv_event_t *e)
{
    (void)e;
    s_sw_run = !s_sw_run;
    if (s_sw_btn) {
        lv_obj_t *l = lv_obj_get_child(s_sw_btn, 0);
        if (l) lv_label_set_text(l, s_sw_run ? "Pause" : "Start");
    }
}

static void on_sw_lap(lv_event_t *e)
{
    (void)e;
    if (s_lap_cnt < 6) s_laps[s_lap_cnt++] = s_sw_cs;
    if (s_lap_box) {
        lv_obj_clean(s_lap_box);
        for (int i = 0; i < s_lap_cnt; i++) {
            lv_obj_t *r = ui_label(s_lap_box, "", F_micro(), g_os.th.c_secondary);
            lv_label_set_text_fmt(r, "L%d    %02d:%02d.%d",
                                  i + 1, (int)(s_laps[i] / 600), (int)((s_laps[i] / 10) % 60), (int)(s_laps[i] % 10));
        }
    }
}

static void on_sw_reset(lv_event_t *e)
{
    (void)e;
    s_sw_run = false;
    s_sw_cs = 0;
    s_lap_cnt = 0;
    os_defer(timer_rebuild_async);
}

static void on_timer_mode(lv_event_t *e)
{
    s_tmode = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    os_defer(timer_rebuild_async);
}

static void timer_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_TIMER, "Timer Suite", "4 MODES", NULL);
    s_pomo_lbl = s_pomo_phase = s_pomo_btn = s_pomo_dots = NULL;
    s_cd_lbl = s_cd_btn = NULL;
    s_sw_lbl = s_sw_btn = s_lap_box = NULL;
    s_clk_cv = s_clk_dig = NULL;
    s_world[0] = s_world[1] = s_world[2] = NULL;

    lv_obj_t *seg = lv_obj_create(body);
    lv_obj_remove_style_all(seg);
    lv_obj_set_size(seg, 300, 30);
    lv_obj_set_pos(seg, 10, 2);
    ui_subtle(seg);
    lv_obj_set_style_radius(seg, 10, 0);
    lv_obj_set_style_pad_all(seg, 3, 0);

    const char *names[4] = { "Pomo", "Timer", "Clock", "Watch" };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *p = ui_seg_pill(seg, names[i], i == s_tmode);
        lv_obj_set_size(p, 71, 24);
        lv_obj_set_pos(p, 2 + i * 74, 3);
        lv_obj_add_event_cb(p, on_timer_mode, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 342);
    lv_obj_set_pos(card, 11, 40);
    ui_card(card);
    lv_obj_set_style_pad_all(card, 14, 0);

    if (s_tmode == 0) {
        s_pomo_phase = ui_label(card, s_pomo_run ? "FOCUS RUNNING" : "FOCUS SESSION", F_micro(), t->c_accent);
        lv_obj_set_pos(s_pomo_phase, 0, 0);
        lv_obj_t *cy = ui_label(card, "", F_micro(), t->c_secondary);
        lv_label_set_text_fmt(cy, "CYCLE %d/4", s_pomo_cycle);
        lv_obj_align(cy, LV_ALIGN_TOP_RIGHT, 0, 0);

        s_pomo_lbl = ui_label(card, "", F_display(), t->c_ink);
        lv_label_set_text_fmt(s_pomo_lbl, "%02d:%02d", (int)(s_pomo_left / 60), (int)(s_pomo_left % 60));
        lv_obj_align(s_pomo_lbl, LV_ALIGN_TOP_MID, 0, 34);

        s_pomo_dots = lv_obj_create(card);
        lv_obj_remove_style_all(s_pomo_dots);
        lv_obj_set_size(s_pomo_dots, 210, 14);
        lv_obj_align(s_pomo_dots, LV_ALIGN_TOP_MID, 0, 108);
        lv_obj_set_flex_flow(s_pomo_dots, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(s_pomo_dots, 4, 0);
        uint32_t done = (uint32_t)((s_pomo_total - s_pomo_left) * 24 / (s_pomo_total ? s_pomo_total : 1));
        for (int i = 0; i < 24; i++) {
            lv_obj_t *d = lv_obj_create(s_pomo_dots);
            lv_obj_remove_style_all(d);
            lv_obj_set_size(d, 5, 10);
            lv_obj_set_style_radius(d, 2, 0);
            lv_obj_set_style_bg_color(d, lv_color_hex((uint32_t)i < done ? t->c_accent : t->c_hairline), 0);
            lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
        }

        lv_obj_t *pres = lv_obj_create(card);
        lv_obj_remove_style_all(pres);
        lv_obj_set_size(pres, 270, 30);
        lv_obj_set_pos(pres, 0, 140);
        lv_obj_set_flex_flow(pres, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(pres, 6, 0);
        int mins[3] = { 25, 5, 15 };
        for (int i = 0; i < 3; i++) {
            lv_obj_t *b = ui_btn_ghost(pres, "");
            lv_obj_set_size(b, 84, 30);
            lv_obj_t *l = lv_obj_get_child(b, 0);
            if (l) lv_label_set_text_fmt(l, "%dm", mins[i]);
            lv_obj_add_event_cb(b, on_pomo_preset, LV_EVENT_CLICKED, (void *)(intptr_t)mins[i]);
        }

        s_pomo_btn = ui_btn_jet(card, s_pomo_run ? "Pause" : "Start Focus");
        lv_obj_set_size(s_pomo_btn, 200, 40);
        lv_obj_set_pos(s_pomo_btn, 0, 250);
        lv_obj_add_event_cb(s_pomo_btn, on_pomo_toggle, LV_EVENT_CLICKED, NULL);
        lv_obj_t *rb = ui_btn_ghost(card, "Reset");
        lv_obj_set_size(rb, 64, 40);
        lv_obj_set_pos(rb, 206, 250);
        lv_obj_add_event_cb(rb, on_pomo_reset, LV_EVENT_CLICKED, NULL);
    } else if (s_tmode == 1) {
        lv_obj_t *ph = ui_label(card, "CUSTOM COUNTDOWN", F_micro(), t->c_coral);
        lv_obj_set_pos(ph, 0, 0);

        s_cd_lbl = ui_label(card, "", F_display(), t->c_ink);
        lv_label_set_text_fmt(s_cd_lbl, "%02d:%02d", (int)(s_cd_left / 60), (int)(s_cd_left % 60));
        lv_obj_align(s_cd_lbl, LV_ALIGN_TOP_MID, 0, 34);

        lv_obj_t *adj = lv_obj_create(card);
        lv_obj_remove_style_all(adj);
        lv_obj_set_size(adj, 270, 30);
        lv_obj_align(adj, LV_ALIGN_TOP_MID, 0, 104);
        lv_obj_set_flex_flow(adj, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(adj, 8, 0);
        int deltas[3] = { -60, 60, 15 };
        const char *dl[3] = { "-1m", "+1m", "+15s" };
        for (int i = 0; i < 3; i++) {
            lv_obj_t *b = ui_btn_ghost(adj, dl[i]);
            lv_obj_set_size(b, 84, 30);
            lv_obj_add_event_cb(b, on_cd_adj, LV_EVENT_CLICKED, (void *)(intptr_t)deltas[i]);
        }

        lv_obj_t *pres = lv_obj_create(card);
        lv_obj_remove_style_all(pres);
        lv_obj_set_size(pres, 270, 30);
        lv_obj_set_pos(pres, 0, 146);
        lv_obj_set_flex_flow(pres, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(pres, 6, 0);
        int secs[3] = { 60, 300, 600 };
        for (int i = 0; i < 3; i++) {
            lv_obj_t *b = ui_btn_ghost(pres, "");
            lv_obj_set_size(b, 84, 30);
            lv_obj_t *l = lv_obj_get_child(b, 0);
            if (l) lv_label_set_text_fmt(l, "%d min", secs[i] / 60);
            lv_obj_add_event_cb(b, on_cd_preset, LV_EVENT_CLICKED, (void *)(intptr_t)secs[i]);
        }

        s_cd_btn = ui_btn_jet(card, s_cd_run ? "Pause" : "Start");
        lv_obj_set_size(s_cd_btn, 200, 40);
        lv_obj_set_pos(s_cd_btn, 0, 250);
        lv_obj_add_event_cb(s_cd_btn, on_cd_toggle, LV_EVENT_CLICKED, NULL);
        lv_obj_t *rb = ui_btn_ghost(card, "Reset");
        lv_obj_set_size(rb, 64, 40);
        lv_obj_set_pos(rb, 206, 250);
        lv_obj_add_event_cb(rb, on_cd_reset, LV_EVENT_CLICKED, NULL);
    } else if (s_tmode == 2) {
        lv_obj_t *ccv = lv_canvas_create(card);
        if (!s_clk_buf) s_clk_buf = (uint16_t *)tal_psram_malloc(170 * 170 * 2);
        if (s_clk_buf) {
            lv_canvas_set_buffer(ccv, s_clk_buf, 170, 170, LV_COLOR_FORMAT_RGB565);
            lv_obj_set_size(ccv, 170, 170);
            lv_obj_align(ccv, LV_ALIGN_TOP_MID, 0, 4);
            s_clk_cv = ccv;
        }
        s_clk_dig = ui_label(card, "20:22:00", F_title(), t->c_ink);
        lv_obj_align(s_clk_dig, LV_ALIGN_TOP_MID, 0, 186);

        lv_obj_t *wr = lv_obj_create(card);
        lv_obj_remove_style_all(wr);
        lv_obj_set_size(wr, 270, 60);
        lv_obj_align(wr, LV_ALIGN_BOTTOM_MID, 0, -8);
        lv_obj_set_flex_flow(wr, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(wr, 6, 0);
        const char *city[3] = { "LDN", "NYC", "TYO" };
        for (int i = 0; i < 3; i++) {
            lv_obj_t *c = lv_obj_create(wr);
            lv_obj_remove_style_all(c);
            lv_obj_set_size(c, 86, 54);
            ui_subtle(c);
            lv_obj_t *n = ui_label(c, city[i], F_micro(), t->c_muted);
            lv_obj_align(n, LV_ALIGN_TOP_MID, 0, 6);
            s_world[i] = ui_label(c, "--:--", F_body(), t->c_ink);
            lv_obj_align(s_world[i], LV_ALIGN_BOTTOM_MID, 0, -8);
        }
    } else {
        lv_obj_t *ph = ui_label(card, "STOPWATCH", F_micro(), t->c_accent);
        lv_obj_set_pos(ph, 0, 0);
        s_sw_lbl = ui_label(card, "00:00.0", F_display(), t->c_ink);
        lv_obj_align(s_sw_lbl, LV_ALIGN_TOP_MID, 0, 20);

        s_lap_box = lv_obj_create(card);
        lv_obj_remove_style_all(s_lap_box);
        lv_obj_set_size(s_lap_box, 270, 140);
        lv_obj_align(s_lap_box, LV_ALIGN_TOP_MID, 0, 96);
        lv_obj_set_flex_flow(s_lap_box, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(s_lap_box, 4, 0);

        s_sw_btn = ui_btn_jet(card, s_sw_run ? "Pause" : "Start");
        lv_obj_set_size(s_sw_btn, 150, 40);
        lv_obj_align(s_sw_btn, LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_obj_add_event_cb(s_sw_btn, on_sw_toggle, LV_EVENT_CLICKED, NULL);
        lv_obj_t *lb = ui_btn_ghost(card, "Lap");
        lv_obj_set_size(lb, 60, 40);
        lv_obj_align(lb, LV_ALIGN_BOTTOM_MID, 8, 0);
        lv_obj_add_event_cb(lb, on_sw_lap, LV_EVENT_CLICKED, NULL);
        lv_obj_t *rb = ui_btn_ghost(card, "Reset");
        lv_obj_set_size(rb, 66, 40);
        lv_obj_align(rb, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
        lv_obj_add_event_cb(rb, on_sw_reset, LV_EVENT_CLICKED, NULL);
    }
}

static void timer_tick(void)
{
    if (s_pomo_run && s_pomo_left > 0) {
        s_pomo_left--;
        if (s_pomo_left == 0) {
            s_pomo_run = false;
            if (g_os.cb.on_chime_req) g_os.cb.on_chime_req("pomodoro");
            os_toast("Focus complete");
            os_defer(timer_rebuild_async);
            return;
        }
        if (s_pomo_lbl) {
            lv_label_set_text_fmt(s_pomo_lbl, "%02d:%02d", (int)(s_pomo_left / 60), (int)(s_pomo_left % 60));
        }
    }
    if (s_cd_run && s_cd_left > 0) {
        s_cd_left--;
        if (s_cd_left == 0) {
            s_cd_run = false;
            if (g_os.cb.on_chime_req) g_os.cb.on_chime_req("timer");
            os_toast("Timer finished");
            os_defer(timer_rebuild_async);
            return;
        }
        if (s_cd_lbl) {
            lv_label_set_text_fmt(s_cd_lbl, "%02d:%02d", (int)(s_cd_left / 60), (int)(s_cd_left % 60));
        }
    }
    g_os.timer_run  = s_pomo_run || s_cd_run;
    g_os.timer_left = s_pomo_run ? s_pomo_left : (s_cd_run ? s_cd_left : 0);

    if (s_tmode == 2 && s_clk_cv) {
        POSIX_TM_S tm;
        os_get_local_tm(&tm);
        cv_analog(s_clk_cv, tm.tm_hour, tm.tm_min, tm.tm_sec);
        char b[24];
        os_format_clock(b, sizeof(b), &tm, true);
        if (s_clk_dig) lv_label_set_text(s_clk_dig, b);
        static const int32_t offs[3] = { -19800, -18000, 32400 }; /* relative to UTC */
        for (int i = 0; i < 3; i++) {
            if (!s_world[i]) continue;
            int64_t utc = (int64_t)tal_time_get_posix();
            if (utc < 1700000000) continue;
            POSIX_TM_S wt;
            /* reuse local converter by temporarily shifting tz */
            int32_t save = g_os.th.tz_sec;
            g_os.th.tz_sec = offs[i];
            os_get_local_tm(&wt);
            g_os.th.tz_sec = save;
            lv_label_set_text_fmt(s_world[i], "%02d:%02d", wt.tm_hour, wt.tm_min);
        }
    }
}

/* ============================================================================
 * CALENDAR
 * ========================================================================== */
#define CAL_MAX_EV 16
typedef struct {
    uint8_t day;
    char    title[32];
} cal_ev_t;

static cal_ev_t s_ev[CAL_MAX_EV];
static uint8_t  s_ev_cnt = 0;
static int32_t  s_cal_shift = 0;
static uint8_t  s_cal_sel = 1;
static bool     s_ev_loaded = false;
static lv_obj_t *s_cal_grid, *s_cal_title, *s_agenda, *s_cal_sel_lbl;

static void cal_load(void)
{
    if (s_ev_loaded) return;
    s_ev_loaded = true;
    uint8_t *buf = NULL;
    size_t   len = 0;
    if (tal_kv_get("os_cal", &buf, &len) == OPRT_OK && buf && len >= 2) {
        char *s = (char *)buf;
        s[len] = 0;
        char *line = strtok(s, "\n");
        while (line && s_ev_cnt < CAL_MAX_EV) {
            int d = 0;
            char ttl[32] = {0};
            if (sscanf(line, "%d|%31[^\n]", &d, ttl) == 2) {
                s_ev[s_ev_cnt].day = (uint8_t)d;
                snprintf(s_ev[s_ev_cnt].title, sizeof(s_ev[s_ev_cnt].title), "%s", ttl);
                s_ev_cnt++;
            }
            line = strtok(NULL, "\n");
        }
        tal_kv_free(buf);
    }
}

static void cal_save(void)
{
    char buf[512];
    size_t pos = 0;
    for (uint8_t i = 0; i < s_ev_cnt && pos + 48 < sizeof(buf); i++) {
        pos += snprintf(buf + pos, sizeof(buf) - pos, "%d|%s\n", s_ev[i].day, s_ev[i].title);
    }
    tal_kv_set("os_cal", (uint8_t *)buf, pos);
}

static int cal_days_in_month(int y, int m)
{
    static const int d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) return 29;
    return d[m - 1];
}

static void cal_refresh(void);

static void on_cal_shift(lv_event_t *e)
{
    s_cal_shift += (int32_t)(intptr_t)lv_event_get_user_data(e);
    os_defer(cal_refresh_async);
}

static void on_cal_cell(lv_event_t *e)
{
    s_cal_sel = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    os_defer(cal_refresh_async);
}

static void cal_add_done(const char *txt, void *ud)
{
    (void)ud;
    if (!txt || !txt[0]) return;
    if (s_ev_cnt < CAL_MAX_EV) {
        s_ev[s_ev_cnt].day = s_cal_sel;
        snprintf(s_ev[s_ev_cnt].title, sizeof(s_ev[s_ev_cnt].title), "%s", txt);
        s_ev_cnt++;
        cal_save();
    }
    cal_refresh();
}

static void on_cal_add(lv_event_t *e)
{
    (void)e;
    app_open_kbd("New event", "", false, cal_add_done, NULL);
}

static void cal_refresh(void)
{
    if (!s_cal_grid) return;
    os_theme_t *t = &g_os.th;
    POSIX_TM_S tm;
    os_get_local_tm(&tm);
    int y = 1900 + tm.tm_year;
    int m = tm.tm_mon + s_cal_shift;
    while (m < 0) { m += 12; y--; }
    while (m > 11) { m -= 12; y++; }
    static const char *mon[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                   "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    if (s_cal_title) lv_label_set_text_fmt(s_cal_title, "%s %d", mon[m], y);

    int days = cal_days_in_month(y, m + 1);
    int wd = 0;
    {
        int yy = y, mm = m + 1;
        static const int tb[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
        if (mm < 3) yy--;
        wd = (yy + yy / 4 - yy / 100 + yy / 400 + tb[mm - 1] + 1) % 7;
    }
    bool is_cur = (s_cal_shift == 0);
    lv_obj_clean(s_cal_grid);
    for (int i = 0; i < wd; i++) {
        lv_obj_t *sp = lv_obj_create(s_cal_grid);
        lv_obj_remove_style_all(sp);
        lv_obj_set_size(sp, 38, 28);
    }
    for (int d = 1; d <= days; d++) {
        lv_obj_t *c = lv_button_create(s_cal_grid);
        lv_obj_remove_style_all(c);
        lv_obj_set_size(c, 38, 28);
        lv_obj_set_style_radius(c, 8, 0);
        bool sel = (d == s_cal_sel);
        bool today = is_cur && d == tm.tm_mday;
        if (sel) lv_obj_set_style_bg_color(c, lv_color_hex(t->c_accent), 0);
        else if (today) lv_obj_set_style_bg_color(c, lv_color_hex(t->c_subtle), 0);
        lv_obj_set_style_bg_opa(c, (sel || today) ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
        lv_obj_add_event_cb(c, on_cal_cell, LV_EVENT_CLICKED, (void *)(intptr_t)d);
        ui_press(c);
        lv_obj_t *l = ui_label(c, "", F_micro(), sel ? 0xFFFFFF : t->c_ink);
        lv_label_set_text_fmt(l, "%d", d);
        lv_obj_center(l);
        if (!sel && today) lv_obj_set_style_text_color(l, lv_color_hex(t->c_accent), 0);
    }

    if (s_cal_sel_lbl) {
        lv_label_set_text_fmt(s_cal_sel_lbl, "AGENDA • %s %02d", mon[m], s_cal_sel);
    }
    if (s_agenda) {
        lv_obj_clean(s_agenda);
        uint8_t shown = 0;
        for (uint8_t i = 0; i < s_ev_cnt; i++) {
            if (s_ev[i].day != s_cal_sel) continue;
            lv_obj_t *r = lv_obj_create(s_agenda);
            lv_obj_remove_style_all(r);
            lv_obj_set_size(r, 270, 32);
            ui_subtle(r);
            lv_obj_t *dot = lv_obj_create(r);
            lv_obj_remove_style_all(dot);
            lv_obj_set_size(dot, 6, 6);
            lv_obj_set_style_radius(dot, 3, 0);
            lv_obj_set_style_bg_color(dot, lv_color_hex(t->c_accent), 0);
            lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
            lv_obj_align(dot, LV_ALIGN_LEFT_MID, 8, 0);
            lv_obj_t *l = ui_label(r, s_ev[i].title, F_body(), t->c_ink);
            lv_obj_align(l, LV_ALIGN_LEFT_MID, 22, 0);
            shown++;
        }
        if (!shown) {
            lv_obj_t *l = ui_label(s_agenda, "No events — tap + New", F_micro(), t->c_muted);
            lv_obj_set_pos(l, 4, 8);
        }
    }
}

static void cal_refresh_async(void) { cal_refresh(); }

static void calendar_build(void)
{
    os_theme_t *t = &g_os.th;
    cal_load();
    lv_obj_t *body = app_shell(TUYA_OS_APP_CALENDAR, "Calendar", "+ New", on_cal_add);
    s_cal_grid = s_agenda = s_cal_sel_lbl = NULL;

    lv_obj_t *hdr = lv_obj_create(body);
    lv_obj_remove_style_all(hdr);
    lv_obj_set_size(hdr, 300, 28);
    lv_obj_set_pos(hdr, 10, 0);
    lv_obj_t *pv = ui_bracket(hdr, "‹", NULL);
    lv_obj_set_pos(pv, 0, 2);
    lv_obj_add_event_cb(pv, on_cal_shift, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    s_cal_title = ui_label(hdr, "Dec 2026", F_body(), t->c_ink);
    lv_obj_align(s_cal_title, LV_ALIGN_CENTER, 0, 0);
    lv_obj_t *nx = ui_bracket(hdr, "›", NULL);
    lv_obj_align(nx, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_add_event_cb(nx, on_cal_shift, LV_EVENT_CLICKED, (void *)(intptr_t)1);

    lv_obj_t *cal = lv_obj_create(body);
    lv_obj_remove_style_all(cal);
    lv_obj_set_size(cal, 298, 224);
    lv_obj_set_pos(cal, 11, 34);
    ui_card(cal);
    lv_obj_set_style_pad_all(cal, 6, 0);

    lv_obj_t *wd = lv_obj_create(cal);
    lv_obj_remove_style_all(wd);
    lv_obj_set_size(wd, 280, 18);
    lv_obj_set_flex_flow(wd, LV_FLEX_FLOW_ROW);
    const char *wds[7] = { "S", "M", "T", "W", "T", "F", "S" };
    for (int i = 0; i < 7; i++) {
        lv_obj_t *l = ui_label(wd, wds[i], F_micro(), t->c_muted);
        lv_obj_set_size(l, 40, 18);
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    }

    s_cal_grid = lv_obj_create(cal);
    lv_obj_remove_style_all(s_cal_grid);
    lv_obj_set_size(s_cal_grid, 280, 186);
    lv_obj_set_pos(s_cal_grid, 0, 20);
    lv_obj_set_flex_flow(s_cal_grid, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_row(s_cal_grid, 2, 0);
    lv_obj_set_style_pad_column(s_cal_grid, 0, 0);

    lv_obj_t *ag = lv_obj_create(body);
    lv_obj_remove_style_all(ag);
    lv_obj_set_size(ag, 298, 126);
    lv_obj_set_pos(ag, 11, 264);
    ui_card(ag);
    lv_obj_set_style_pad_all(ag, 10, 0);
    s_cal_sel_lbl = ui_label(ag, "AGENDA", F_micro(), t->c_accent);
    lv_obj_set_pos(s_cal_sel_lbl, 0, 0);
    s_agenda = lv_obj_create(ag);
    lv_obj_remove_style_all(s_agenda);
    lv_obj_set_size(s_agenda, 274, 92);
    lv_obj_set_pos(s_agenda, 0, 20);
    lv_obj_set_flex_flow(s_agenda, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(s_agenda, 4, 0);
    lv_obj_set_scrollbar_mode(s_agenda, LV_SCROLLBAR_MODE_OFF);
    cal_refresh();
}

/* ============================================================================
 * BROWSER
 * ========================================================================== */
static lv_obj_t *s_br_status;

static void open_url(const char *u)
{
    if (u && g_os.cb.on_browser_open) g_os.cb.on_browser_open(u);
}

static void br_search_done(const char *txt, void *ud)
{
    (void)ud;
    if (!txt || !txt[0]) return;
    char url[256];
    if (strncmp(txt, "http://", 7) == 0 || strncmp(txt, "https://", 8) == 0) {
        snprintf(url, sizeof(url), "%s", txt);
    } else if (strchr(txt, '.') && !strchr(txt, ' ')) {
        snprintf(url, sizeof(url), "https://%s", txt);
    } else {
        snprintf(url, sizeof(url), "https://www.google.com/search?q=");
        size_t pos = strlen(url);
        for (size_t i = 0; txt[i] && pos + 4 < sizeof(url); i++) {
            url[pos++] = txt[i] == ' ' ? '+' : txt[i];
        }
        url[pos] = 0;
    }
    open_url(url);
}

static void on_br_search(lv_event_t *e)
{
    (void)e;
    app_open_kbd("Search Google or URL", "", false, br_search_done, NULL);
}

static void on_br_site(lv_event_t *e)
{
    open_url((const char *)lv_event_get_user_data(e));
}

static void on_br_shortcut(lv_event_t *e)
{
    uint32_t i = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    if (i < g_os.shortcut_cnt) open_url(g_os.shortcuts[i].url);
}

static void browser_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_BROWSER, "Browser", NULL, NULL);
    s_br_status = NULL;

    lv_obj_t *search = lv_button_create(body);
    lv_obj_remove_style_all(search);
    lv_obj_set_size(search, 298, 40);
    lv_obj_set_pos(search, 11, 2);
    ui_subtle(search);
    lv_obj_set_style_radius(search, 20, 0);
    ui_press(search);
    lv_obj_add_event_cb(search, on_br_search, LV_EVENT_CLICKED, NULL);
    lv_obj_t *icon = ui_label(search, LV_SYMBOL_GPS, F_body(), t->c_accent);
    lv_obj_set_pos(icon, 12, 10);
    lv_obj_t *ph = ui_label(search, "Search Google or enter URL...", F_body(), t->c_muted);
    lv_obj_set_pos(ph, 36, 11);

    /* Bookmarks */
    lv_obj_t *bm = lv_obj_create(body);
    lv_obj_remove_style_all(bm);
    lv_obj_set_size(bm, 298, 30);
    lv_obj_set_pos(bm, 11, 48);
    lv_obj_set_flex_flow(bm, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(bm, 6, 0);
    const char *sites[4] = { "Google", "Wikipedia", "Hacker News", "GitHub" };
    const char *urls[4] = { "https://www.google.com", "https://en.m.wikipedia.org",
                            "https://news.ycombinator.com", "https://github.com/trending" };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *b = ui_btn_ghost(bm, sites[i]);
        lv_obj_set_height(b, 28);
        lv_obj_add_event_cb(b, on_br_site, LV_EVENT_CLICKED, (void *)urls[i]);
    }

    /* Pinned list */
    lv_obj_t *pins = lv_obj_create(body);
    lv_obj_remove_style_all(pins);
    lv_obj_set_size(pins, 298, 268);
    lv_obj_set_pos(pins, 11, 84);
    ui_card(pins);
    lv_obj_set_style_pad_all(pins, 10, 0);
    lv_obj_t *pt = ui_card_title(pins, "PINNED PAGES (ALTARE)");
    lv_obj_set_pos(pt, 0, 0);
    lv_obj_t *list = lv_obj_create(pins);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, 274, 230);
    lv_obj_set_pos(list, 0, 22);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 6, 0);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_AUTO);

    if (g_os.shortcut_cnt == 0) {
        lv_obj_t *l = ui_label(list, "No pinned pages yet.\nSave them from /dashboard.", F_micro(), t->c_muted);
        lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        lv_obj_set_width(l, 260);
    }
    for (uint32_t i = 0; i < g_os.shortcut_cnt && i < 8; i++) {
        lv_obj_t *row = lv_button_create(list);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, 274, 44);
        ui_subtle(row);
        ui_press(row);
        lv_obj_add_event_cb(row, on_br_shortcut, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t *fav = lv_obj_create(row);
        lv_obj_remove_style_all(fav);
        lv_obj_set_size(fav, 30, 30);
        lv_obj_align(fav, LV_ALIGN_LEFT_MID, 8, 0);
        lv_obj_set_style_bg_color(fav, lv_color_hex(t->c_accent_soft), 0);
        lv_obj_set_style_bg_opa(fav, LV_OPA_COVER, 0);
        lv_obj_set_style_radius(fav, 9, 0);
        lv_obj_t *fl = ui_label(fav, "•", F_body(), t->c_accent);
        lv_obj_center(fl);
        lv_obj_t *n = ui_label(row, g_os.shortcuts[i].title, F_body(), t->c_ink);
        lv_obj_set_pos(n, 46, 6);
        lv_obj_t *u = ui_label(row, g_os.shortcuts[i].url, F_micro(), t->c_muted);
        lv_obj_set_pos(u, 46, 24);
    }

    s_br_status = ui_label(body, "Cloud Browser • Altare", F_micro(), t->c_secondary);
    lv_obj_set_pos(s_br_status, 12, 360);
}

/* ============================================================================
 * RF RADAR
 * ========================================================================== */
static uint8_t s_rf_filter = 0; /* 0 all 1 ble 2 wifi */
static uint8_t s_rf_sel = 0;
static lv_obj_t *s_rf_cv, *s_rf_name, *s_rf_meta, *s_rf_rssi, *s_rf_badge;
static uint16_t s_rf_phase = 0;
static uint16_t *s_rf_buf = NULL;

static void radar_build(void);

static void rf_draw(void)
{
    if (!s_rf_cv || !s_rf_buf) return;
    int w = 296, h = 232;
    uint16_t bg = c565(g_os.th.c_surface);
    for (int i = 0; i < w * h; i++) s_rf_buf[i] = bg;
    int cx = w / 2, cy = h / 2;
    uint16_t ring = c565(g_os.th.c_hairline);
    uint16_t sweep = c565(g_os.th.c_accent_soft);
    for (int r = 26; r < 110; r += 26) {
        for (int a = 0; a < 3600; a++) {
            float ra = (float)a * 0.0017453f;
            int x = (int)(cx + cosf(ra) * r);
            int y = (int)(cy + sinf(ra) * r);
            if (x >= 0 && y >= 0 && x < w && y < h) s_rf_buf[y * w + x] = ring;
        }
    }
    float sa = (float)(s_rf_phase % 360) * 0.0174533f;
    for (int r = 0; r < 108; r++) {
        int x = (int)(cx + cosf(sa) * r);
        int y = (int)(cy + sinf(sa) * r);
        for (int o = 0; o < 3; o++) {
            int xx = x + o, yy = y;
            if (xx >= 0 && yy >= 0 && xx < w && yy < h) s_rf_buf[yy * w + xx] = sweep;
        }
    }
    int total = (int)(g_os.ap_cnt + g_os.ble_cnt);
    for (int i = 0; i < total; i++) {
        bool is_ble = (i >= (int)g_os.ap_cnt);
        if (s_rf_filter == 1 && !is_ble) continue;
        if (s_rf_filter == 2 && is_ble) continue;
        int rssi = is_ble ? (int)g_os.ble[i - g_os.ap_cnt].rssi : (int)g_os.aps[i].rssi;
        int dist = 120 + rssi; /* -120..0 -> 0..120 */
        if (dist < 16) dist = 16;
        if (dist > 104) dist = 104;
        float ang = (float)(i * 47 + 12) * 0.0174533f;
        int x = (int)(cx + cosf(ang) * dist);
        int y = (int)(cy + sinf(ang) * dist);
        uint16_t col = c565(is_ble ? g_os.th.c_emerald : g_os.th.c_accent);
        int sz = (i == s_rf_sel) ? 4 : 3;
        for (int dy = -sz; dy <= sz; dy++) {
            for (int dx = -sz; dx <= sz; dx++) {
                if (dx * dx + dy * dy > sz * sz) continue;
                int xx = x + dx, yy = y + dy;
                if (xx >= 0 && yy >= 0 && xx < w && yy < h) s_rf_buf[yy * w + xx] = col;
            }
        }
        if (i == s_rf_sel) {
            for (int a = 0; a < 360; a += 12) {
                int xx = x + (int)(cosf(a * 0.0174533f) * 8);
                int yy = y + (int)(sinf(a * 0.0174533f) * 8);
                if (xx >= 0 && yy >= 0 && xx < w && yy < h) s_rf_buf[yy * w + xx] = c565(g_os.th.c_ink);
            }
        }
    }
    lv_obj_invalidate(s_rf_cv);
}

static void rf_refresh(void)
{
    if (!s_rf_name) return;
    int total = (int)(g_os.ap_cnt + g_os.ble_cnt);
    if (total == 0) {
        lv_label_set_text(s_rf_name, "No devices yet");
        lv_label_set_text(s_rf_meta, "Tap Scan");
        lv_label_set_text(s_rf_rssi, "-- dBm");
        if (s_rf_badge) lv_label_set_text(s_rf_badge, "--");
        return;
    }
    if (s_rf_sel >= total) s_rf_sel = 0;
    bool ble = s_rf_sel >= (int)g_os.ap_cnt;
    char mac[24] = {0};
    if (ble) {
        int idx = s_rf_sel - (int)g_os.ap_cnt;
        lv_label_set_text(s_rf_name, g_os.ble[idx].name[0] ? g_os.ble[idx].name : "BLE device");
        for (int i = 0; i < 6; i++) {
            snprintf(mac + i * 3, 4, "%02X%s", g_os.ble[idx].addr[i], i < 5 ? ":" : "");
        }
        lv_label_set_text_fmt(s_rf_rssi, "%d dBm", g_os.ble[idx].rssi);
        if (s_rf_badge) lv_label_set_text(s_rf_badge, "BLE 5.4");
        lv_label_set_text_fmt(s_rf_meta, "%s • ~%.1fm", mac, 10.0f * powf(10.0f, (float)(-50 - g_os.ble[idx].rssi) / 20.0f));
    } else {
        lv_label_set_text(s_rf_name, g_os.aps[s_rf_sel].ssid);
        lv_label_set_text_fmt(s_rf_rssi, "%d dBm", g_os.aps[s_rf_sel].rssi);
        if (s_rf_badge) lv_label_set_text(s_rf_badge, "Wi-Fi 6");
        lv_label_set_text_fmt(s_rf_meta, "CH 2.4G • ~%.1fm", 10.0f * powf(10.0f, (float)(-50 - g_os.aps[s_rf_sel].rssi) / 20.0f));
    }
    rf_draw();
}

static void on_rf_scan(lv_event_t *e)
{
    (void)e;
    if (g_os.cb.on_rf_scan) g_os.cb.on_rf_scan();
    os_toast("Scanning RF...");
}

static void on_rf_filter(lv_event_t *e)
{
    s_rf_filter = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    s_rf_sel = 0;
    os_defer(radar_rebuild_async);
}

static void on_rf_cv(lv_event_t *e)
{
    (void)e;
    lv_indev_t *indev = lv_indev_active();
    if (!indev || !s_rf_cv) return;
    lv_point_t p;
    lv_indev_get_point(indev, &p);
    lv_area_t a;
    lv_obj_get_coords(s_rf_cv, &a);
    int mx = p.x - a.x1, my = p.y - a.y1;
    int cx = 148, cy = 116;
    int best = -1, bestd = 9999;
    int total = (int)(g_os.ap_cnt + g_os.ble_cnt);
    for (int i = 0; i < total; i++) {
        bool ble = i >= (int)g_os.ap_cnt;
        int rssi = ble ? (int)g_os.ble[i - (int)g_os.ap_cnt].rssi : (int)g_os.aps[i].rssi;
        int dist = 120 + rssi;
        float ang = (float)(i * 47 + 12) * 0.0174533f;
        int x = (int)(cx + cosf(ang) * dist);
        int y = (int)(cy + sinf(ang) * dist);
        int d = (x - mx) * (x - mx) + (y - my) * (y - my);
        if (d < bestd) { bestd = d; best = i; }
    }
    if (best >= 0 && bestd < 900) {
        s_rf_sel = (uint8_t)best;
        rf_refresh();
    }
}

static void radar_rebuild_async(void) { radar_build(); }

static void radar_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_RADAR, "RF Radar", "[ Scan ]", on_rf_scan);
    s_rf_cv = NULL;
    s_rf_buf = NULL;

    lv_obj_t *filters = lv_obj_create(body);
    lv_obj_remove_style_all(filters);
    lv_obj_set_size(filters, 298, 28);
    lv_obj_set_pos(filters, 11, 0);
    lv_obj_set_flex_flow(filters, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(filters, 6, 0);
    const char *fn[3] = { "ALL", "BLE 5.4", "Wi-Fi 6" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = ui_seg_pill(filters, fn[i], i == s_rf_filter);
        lv_obj_set_size(b, 84, 26);
        lv_obj_add_event_cb(b, on_rf_filter, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 250);
    lv_obj_set_pos(card, 11, 32);
    ui_card(card);
    lv_obj_set_style_pad_all(card, 0, 0);

    lv_obj_t *cv = lv_canvas_create(card);
    s_rf_buf = (uint16_t *)tal_psram_malloc(296 * 232 * 2);
    if (s_rf_buf) {
        lv_canvas_set_buffer(cv, s_rf_buf, 296, 232, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, 296, 232);
        lv_obj_set_pos(cv, 1, 8);
        lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(cv, on_rf_cv, LV_EVENT_CLICKED, NULL);
        s_rf_cv = cv;
    }
    lv_obj_t *spec = ui_label(card, "2.4 GHz SPECTRUM", F_micro(), t->c_secondary);
    lv_obj_set_pos(spec, 8, 2);

    lv_obj_t *info = lv_obj_create(body);
    lv_obj_remove_style_all(info);
    lv_obj_set_size(info, 298, 74);
    lv_obj_set_pos(info, 11, 290);
    ui_subtle(info);
    lv_obj_set_style_pad_all(info, 10, 0);
    s_rf_badge = ui_label(info, "BLE", F_micro(), t->c_accent);
    lv_obj_set_pos(s_rf_badge, 0, 0);
    s_rf_name = ui_label(info, "--", F_body(), t->c_ink);
    lv_obj_set_pos(s_rf_name, 40, 0);
    s_rf_meta = ui_label(info, "Tap Scan", F_micro(), t->c_secondary);
    lv_obj_set_pos(s_rf_meta, 0, 22);
    s_rf_rssi = ui_label(info, "-- dBm", F_body(), t->c_emerald);
    lv_obj_align(s_rf_rssi, LV_ALIGN_TOP_RIGHT, 0, 2);
    rf_refresh();
}

/* ============================================================================
 * PAINT
 * ========================================================================== */
static lv_obj_t *s_pt_cv;
static uint16_t *s_pt_buf = NULL;
static uint16_t *s_pt_undo = NULL;
static uint8_t  s_pt_brush = 0; /* 0 dither 1 ink 2 pixel */
static uint32_t s_pt_color = 0x294BFF;
static int32_t  s_pt_size = 8;
static bool     s_pt_ready = false;

#define PT_W 296
#define PT_H 248

static void pt_init_buf(void)
{
    if (s_pt_buf) return;
    s_pt_buf = (uint16_t *)tal_psram_malloc(PT_W * PT_H * 2);
    s_pt_undo = (uint16_t *)tal_psram_malloc(PT_W * PT_H * 2);
    if (!s_pt_buf) return;
    uint16_t bg = c565(0xFFFFFF);
    if (g_os.th.dark) bg = c565(g_os.th.c_subtle);
    for (int i = 0; i < PT_W * PT_H; i++) s_pt_buf[i] = bg;
    s_pt_ready = true;
}

static void pt_dot(int x, int y)
{
    if (!s_pt_buf) return;
    int r = (int)(s_pt_size / 2);
    if (r < 1) r = 1;
    uint16_t c = c565(s_pt_color);
    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            if (dx * dx + dy * dy > r * r) continue;
            int px = x + dx, py = y + dy;
            if (px < 0 || py < 0 || px >= PT_W || py >= PT_H) continue;
            if (s_pt_brush == 0) {
                int b = ((px & 3) + (py & 3) * 4) & 15;
                if (b > 9) continue;
            } else if (s_pt_brush == 2 && ((px & 1) || (py & 1))) {
                continue;
            }
            s_pt_buf[py * PT_W + px] = c;
        }
    }
    lv_obj_invalidate(s_pt_cv);
}

static void pt_clear(void)
{
    if (!s_pt_buf) return;
    uint16_t bg = c565(0xFFFFFF);
    if (g_os.th.dark) bg = c565(g_os.th.c_subtle);
    for (int i = 0; i < PT_W * PT_H; i++) s_pt_buf[i] = bg;
    lv_obj_invalidate(s_pt_cv);
}

static void on_pt_touch(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (!s_pt_cv) return;
    lv_indev_t *indev = lv_indev_active();
    if (!indev) return;
    lv_point_t p;
    lv_indev_get_point(indev, &p);
    lv_area_t a;
    lv_obj_get_coords(s_pt_cv, &a);
    int x = p.x - a.x1, y = p.y - a.y1;
    if (code == LV_EVENT_PRESSED && s_pt_undo && s_pt_buf) {
        memcpy(s_pt_undo, s_pt_buf, PT_W * PT_H * 2);
    }
    if (code == LV_EVENT_PRESSED || code == LV_EVENT_PRESSING) {
        pt_dot(x, y);
    }
}

static void on_pt_undo(lv_event_t *e)
{
    (void)e;
    if (s_pt_undo && s_pt_buf) {
        memcpy(s_pt_buf, s_pt_undo, PT_W * PT_H * 2);
        lv_obj_invalidate(s_pt_cv);
    }
}

static void on_pt_clear(lv_event_t *e)
{
    (void)e;
    pt_clear();
}

static void on_pt_brush(lv_event_t *e)
{
    s_pt_brush = (uint8_t)(intptr_t)lv_event_get_user_data(e);
}

static void on_pt_color(lv_event_t *e)
{
    s_pt_color = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
}

static void on_pt_size(lv_event_t *e)
{
    (void)e;
    lv_obj_t *s = lv_event_get_target(e);
    s_pt_size = (int32_t)lv_slider_get_value(s);
}

static void on_pt_save(lv_event_t *e)
{
    (void)e;
    if (g_os.cb.on_paint_save && s_pt_buf) {
        g_os.cb.on_paint_save(PT_W, PT_H, s_pt_buf);
        os_toast("Saving painting...");
    }
}

static void on_pt_lockbg(lv_event_t *e)
{
    (void)e;
    if (!s_pt_buf) return;
    if (!g_os.lock_paint) {
        g_os.lock_paint = (uint16_t *)tal_psram_malloc(320 * 430 * 2);
    }
    if (!g_os.lock_paint) return;
    uint16_t bg = c565(g_os.th.c_bg);
    for (int i = 0; i < 320 * 430; i++) g_os.lock_paint[i] = bg;
    for (int y = 0; y < PT_H; y++) {
        memcpy(g_os.lock_paint + (y + 90) * 320 + 12, s_pt_buf + y * PT_W, PT_W * 2);
    }
    if (g_os.cb.on_lock_bg_share) g_os.cb.on_lock_bg_share(g_os.lock_paint, 320, 430);
    g_os.th.lock_bg = 4;
    os_toast("Set as Lock wallpaper");
}

static void paint_build(void)
{
    os_theme_t *t = &g_os.th;
    pt_init_buf();
    lv_obj_t *body = app_shell(TUYA_OS_APP_PAINT, "Bayer Paint", "Use as Lock BG", on_pt_lockbg);
    s_pt_cv = NULL;

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 258);
    lv_obj_set_pos(card, 11, 0);
    ui_card(card);
    lv_obj_set_style_pad_all(card, 0, 0);
    lv_obj_set_style_clip_corner(card, true, 0);

    lv_obj_t *cv = lv_canvas_create(card);
    if (s_pt_buf) {
        lv_canvas_set_buffer(cv, s_pt_buf, PT_W, PT_H, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, PT_W, PT_H);
        lv_obj_set_pos(cv, 1, 5);
        lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(cv, on_pt_touch, LV_EVENT_ALL, NULL);
        s_pt_cv = cv;
        lv_obj_invalidate(cv);
    }

    lv_obj_t *tools = lv_obj_create(body);
    lv_obj_remove_style_all(tools);
    lv_obj_set_size(tools, 298, 96);
    lv_obj_set_pos(tools, 11, 264);
    ui_card(tools);
    lv_obj_set_style_pad_all(tools, 8, 0);

    const char *bn[3] = { "Dither", "Ink", "Pixel" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = i == 0 ? ui_btn_jet(tools, bn[i]) : ui_btn_ghost(tools, bn[i]);
        lv_obj_set_size(b, 62, 26);
        lv_obj_set_pos(b, i * 66, 0);
        lv_obj_add_event_cb(b, on_pt_brush, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    lv_obj_t *un = ui_btn_ghost(tools, "Undo");
    lv_obj_set_size(un, 52, 26);
    lv_obj_set_pos(un, 198, 0);
    lv_obj_add_event_cb(un, on_pt_undo, LV_EVENT_CLICKED, NULL);
    lv_obj_t *cl = ui_btn_ghost(tools, "Clear");
    lv_obj_set_size(cl, 52, 26);
    lv_obj_set_pos(cl, 254, 0);
    lv_obj_add_event_cb(cl, on_pt_clear, LV_EVENT_CLICKED, NULL);

    uint32_t cols[6] = { 0x294BFF, 0xFF6B35, 0x10B981, 0xB47B2B, 0x111113, 0xFFFFFF };
    for (int i = 0; i < 6; i++) {
        lv_obj_t *sw = lv_button_create(tools);
        lv_obj_remove_style_all(sw);
        lv_obj_set_size(sw, 20, 20);
        lv_obj_set_pos(sw, i * 26, 38);
        lv_obj_set_style_radius(sw, 10, 0);
        lv_obj_set_style_bg_color(sw, lv_color_hex(cols[i]), 0);
        lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, 0);
        lv_obj_set_style_border_width(sw, 1, 0);
        lv_obj_set_style_border_color(sw, lv_color_hex(t->c_hairline), 0);
        lv_obj_add_event_cb(sw, on_pt_color, LV_EVENT_CLICKED, (void *)(uintptr_t)cols[i]);
        ui_press(sw);
    }
    lv_obj_t *sz = ui_slider(tools, 3, 18, s_pt_size);
    lv_obj_set_size(sz, 100, 14);
    lv_obj_set_pos(sz, 168, 44);
    lv_obj_add_event_cb(sz, on_pt_size, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *save = ui_btn_jet(body, "Save Painting");
    lv_obj_set_size(save, 140, 30);
    lv_obj_set_pos(save, 11, 366);
    lv_obj_add_event_cb(save, on_pt_save, LV_EVENT_CLICKED, NULL);
}

/* ============================================================================
 * app tick / enter / sync dispatch
 * ========================================================================== */
void apps_build_a(void)
{
    timer_build();
    calendar_build();
    browser_build();
    radar_build();
    paint_build();
}

void apps_tick_a(void)
{
    timer_tick();
}

void apps_anim_a(void)
{
    if (g_os.active == TUYA_OS_APP_RADAR && s_rf_cv) {
        s_rf_phase += 7;
        rf_draw();
    }
    if (g_os.active == TUYA_OS_APP_TIMER && s_tmode == 3 && s_sw_run) {
        s_sw_cs += 5;
        if (s_sw_lbl) {
            lv_label_set_text_fmt(s_sw_lbl, "%02d:%02d.%d",
                                  (int)(s_sw_cs / 600), (int)((s_sw_cs / 10) % 60), (int)(s_sw_cs % 10));
        }
    }
}

void apps_enter_a(tuya_os_app_id_t id)
{
    if (id == TUYA_OS_APP_RADAR && g_os.ap_cnt == 0 && g_os.ble_cnt == 0 && g_os.cb.on_rf_scan) {
        g_os.cb.on_rf_scan();
    }
    if (id == TUYA_OS_APP_NEWS && g_os.news_cnt == 0 && g_os.cb.on_news_req) {
        g_os.cb.on_news_req();
    }
}

void apps_sync_a(void)
{
    if (s_rf_name) rf_refresh();
}

void apps_wifi_a(void)
{
    if (s_rf_cv) rf_refresh();
}

void apps_ble_a(void)
{
    if (s_rf_cv) rf_refresh();
}
