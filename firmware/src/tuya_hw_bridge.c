#include "tuya_hw_bridge.h"
#include "tuya_home_os.h"
#include "tal_log.h"
#include "lv_port_disp.h"
#include "tal_time_service.h"
#include "tuya_os_ble.h"

void os_get_local_tm(POSIX_TM_S * out);

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static TDL_LED_HANDLE_T sg_led = NULL;

static void __calc_observer_cb(lv_observer_t * observer, lv_subject_t * subject);
static void __timer_tick_cb(lv_timer_t * timer);
static void __clock_tick_cb(lv_timer_t * timer);
static void __radar_tick_cb(lv_timer_t * timer);
static lv_timer_t * heartbeat_timer = NULL;
static void __heartbeat_cb(lv_timer_t * t)
{
    LV_UNUSED(t);
    static uint32_t ms = 0;
    ms += 20;
    if (ms >= 1000) ms = 0;
    bool on = (ms < 90) || (ms >= 210 && ms < 300);
    tdl_led_set_status(sg_led, on ? TDL_LED_ON : TDL_LED_OFF);
}

static void __format_timer(int seconds)
{
    if (subject_timer_label == NULL) {
        return;
    }
    if (seconds < 0) {
        seconds = 0;
    }
    char buf[16];
    snprintf(buf, sizeof(buf), "%d:%02d", seconds / 60, seconds % 60);
    lv_subject_set_string(subject_timer_label, buf);
}

static void __timer_sync_from_total(void)
{
    if (subject_timer_total == NULL || subject_timer_remain == NULL) {
        return;
    }
    int total = lv_subject_get_int(subject_timer_total);
    lv_subject_set_int(subject_timer_remain, total);
    __format_timer(total);
}

static void __timer_tick_cb(lv_timer_t * timer)
{
    LV_UNUSED(timer);
    if (subject_pomo_running == NULL || subject_timer_remain == NULL) {
        return;
    }
    if (lv_subject_get_int(subject_pomo_running) == 0) {
        return;
    }
    int remain = lv_subject_get_int(subject_timer_remain);
    if (remain <= 0) {
        lv_subject_set_int(subject_pomo_running, 0);
        return;
    }
    remain--;
    lv_subject_set_int(subject_timer_remain, remain);
    __format_timer(remain);
    if (remain == 0) {
        lv_subject_set_int(subject_pomo_running, 0);
    }
}

static void __timer_total_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(observer);
    LV_UNUSED(subject);
    __timer_sync_from_total();
}

static void __timer_min_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(observer);
    if (subject_pomo_running != NULL && lv_subject_get_int(subject_pomo_running) == 1) {
        return;
    }
    if (subject_timer_total == NULL) {
        return;
    }
    int minutes = lv_subject_get_int(subject);
    lv_subject_set_int(subject_timer_total, minutes * 60);
}

/* ---------------- LED: real tdl_led modes ---------------- */

static void __led_apply(void)
{
    if (sg_led == NULL) {
        return;
    }
    int on = subject_led_on ? lv_subject_get_int(subject_led_on) : 0;
    if (!on) {
        tdl_led_set_status(sg_led, TDL_LED_OFF);
        return;
    }

    int mode = subject_led_mode ? lv_subject_get_int(subject_led_mode) : 0;
    int level = subject_led_level ? lv_subject_get_int(subject_led_level) : 70;

    if (mode == 1) {
        TDL_LED_BREATH_CFG_T cfg = {
            .period_ms = 3000,
            .min_level = 5,
            .max_level = (uint8_t)level,
            .cnt = TDL_BLINK_FOREVER,
        };
        tdl_led_breath(sg_led, &cfg);
    } else if (mode == 2) {
        TDL_LED_BLINK_CFG_T cfg = {
            .cnt = TDL_BLINK_FOREVER,
            .start_stat = TDL_LED_ON,
            .end_stat = TDL_LED_ON,
            .first_half_cycle_time = 400,
            .latter_half_cycle_time = 400,
        };
        tdl_led_blink(sg_led, &cfg);
    } else if (mode == 3) {
        tdl_led_set_status(sg_led, TDL_LED_OFF);
        if (heartbeat_timer == NULL) {
            heartbeat_timer = lv_timer_create(__heartbeat_cb, 20, NULL);
        }
        return;
    } else {
        tdl_led_set_status(sg_led, TDL_LED_ON);
    }
    if (heartbeat_timer != NULL) {
        lv_timer_delete(heartbeat_timer);
        heartbeat_timer = NULL;
    }
}

static void __led_mode_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(observer);
    LV_UNUSED(subject);
    __led_apply();
}

/* ---------------- backlight ---------------- */

static void __backlight_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(observer);
    lv_display_t * disp = lv_display_get_default();
    if (disp == NULL) {
        return;
    }
    int level = lv_subject_get_int(subject);
    disp_set_backlight(disp, (uint8_t)level);
}

static void __led_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(observer);
    if (sg_led == NULL) {
        return;
    }
    int on = lv_subject_get_int(subject);
    tdl_led_set_status(sg_led, on ? TDL_LED_ON : TDL_LED_OFF);
}

void tuya_hw_bridge_init(TDL_LED_HANDLE_T led)
{
    sg_led = led;

    if (subject_led_on == NULL) {
        PR_ERR("tuya_hw_bridge: subject_led_on missing");
        return;
    }

    lv_subject_add_observer(subject_led_on, __led_mode_observer_cb, NULL);
    if (subject_led_mode != NULL) {
        lv_subject_add_observer(subject_led_mode, __led_mode_observer_cb, NULL);
    }
    if (subject_led_level != NULL) {
        lv_subject_add_observer(subject_led_level, __led_mode_observer_cb, NULL);
    }
    __led_apply();

    PR_NOTICE("tuya_hw_bridge: LED subjects bound");

    if (subject_backlight != NULL) {
        lv_subject_add_observer(subject_backlight, __backlight_observer_cb, NULL);
        __backlight_observer_cb(NULL, subject_backlight);
    }

    if (subject_rf_count != NULL) {
        lv_timer_create(__radar_tick_cb, 2000, NULL);
        __radar_tick_cb(NULL);
        PR_NOTICE("tuya_hw_bridge: radar bound");
    }

    if (subject_time_str != NULL) {
        lv_timer_create(__clock_tick_cb, 1000, NULL);
        __clock_tick_cb(NULL);
        PR_NOTICE("tuya_hw_bridge: clock bound");
    }

    if (subject_pomo_running != NULL && subject_timer_remain != NULL && subject_timer_label != NULL) {
        if (subject_timer_total != NULL) {
            lv_subject_add_observer(subject_timer_total, __timer_total_observer_cb, NULL);
            lv_subject_add_observer(subject_pomo_min, __timer_min_observer_cb, NULL);
        }
        lv_timer_create(__timer_tick_cb, 1000, NULL);
        __format_timer(lv_subject_get_int(subject_timer_remain));
        PR_NOTICE("tuya_hw_bridge: timer engine bound");
    }

    if (subject_calc_expr != NULL && subject_calc_display != NULL) {
        lv_subject_add_observer(subject_calc_expr, __calc_observer_cb, NULL);
        __calc_observer_cb(NULL, subject_calc_expr);
        PR_NOTICE("tuya_hw_bridge: calculator bound");
    }
}

/* ---------------- calculator: evaluate subject_calc_expr -> subject_calc_display ---------------- */

typedef struct {
    const char *p;
    int ok;
} calc_parser_t;

static double calc_expr(calc_parser_t *c);

static void calc_skip(calc_parser_t *c)
{
    while (*(c->p) == ' ') {
        c->p++;
    }
}

static double calc_factor(calc_parser_t *c)
{
    calc_skip(c);
    if (*(c->p) == '(') {
        c->p++;
        double v = calc_expr(c);
        calc_skip(c);
        if (*(c->p) == ')') {
            c->p++;
        } else {
            c->ok = 0;
        }
        return v;
    }
    char *end = NULL;
    double v = strtod(c->p, &end);
    if (end == c->p) {
        c->ok = 0;
        return 0;
    }
    c->p = end;
    return v;
}

static double calc_term(calc_parser_t *c)
{
    double v = calc_factor(c);
    for (;;) {
        calc_skip(c);
        char op = *(c->p);
        if (op != '*' && op != '/') {
            return v;
        }
        c->p++;
        double r = calc_factor(c);
        if (op == '*') {
            v *= r;
        } else if (r == 0) {
            c->ok = 0;
        } else {
            v /= r;
        }
    }
}

static double calc_expr(calc_parser_t *c)
{
    double v = calc_term(c);
    for (;;) {
        calc_skip(c);
        char op = *(c->p);
        if (op != '+' && op != '-') {
            return v;
        }
        c->p++;
        double r = calc_term(c);
        v = (op == '+') ? v + r : v - r;
    }
}

static void __calc_observer_cb(lv_observer_t *observer, lv_subject_t *subject)
{
    LV_UNUSED(observer);
    if (subject_calc_display == NULL) {
        return;
    }
    const char *expr = lv_subject_get_string(subject);
    if (expr == NULL || expr[0] == '\0') {
        lv_subject_set_string(subject_calc_display, "0");
        return;
    }

    calc_parser_t c = { .p = expr, .ok = 1 };
    double v = calc_expr(&c);
    calc_skip(&c);
    if (!c.ok || *(c.p) != '\0') {
        return; /* keep the last good result while the user is typing */
    }

    char buf[32];
    double rounded = (double)((long)(v * 100.0 + (v >= 0 ? 0.5 : -0.5))) / 100.0;
    if (rounded == (long)rounded) {
        snprintf(buf, sizeof(buf), "%ld", (long)rounded);
    } else {
        snprintf(buf, sizeof(buf), "%.2f", rounded);
    }
    lv_subject_set_string(subject_calc_display, buf);
}

/* ---------------- wall clock ---------------- */

static const char *const k_wday[] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};
static const char *const k_mon[]  = {"JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC"};

static void __clock_tick_cb(lv_timer_t * timer)
{
    LV_UNUSED(timer);
    POSIX_TM_S tm;
    os_get_local_tm(&tm);

    char hh[4], mm[4], ampm[4], time_str[8], date_str[24];
    int hour = tm.tm_hour;
    int use24 = subject_time_24h ? lv_subject_get_int(subject_time_24h) : 1;
    if (use24) {
        snprintf(hh, sizeof(hh), "%02d", hour);
        snprintf(ampm, sizeof(ampm), "HRS");
    } else {
        int h12 = hour % 12;
        if (h12 == 0) h12 = 12;
        snprintf(hh, sizeof(hh), "%d", h12);
        snprintf(ampm, sizeof(ampm), "%s", hour < 12 ? "AM" : "PM");
    }
    snprintf(mm, sizeof(mm), "%02d", tm.tm_min);
    snprintf(time_str, sizeof(time_str), "%s:%s", hh, mm);
    snprintf(date_str, sizeof(date_str), "%s • %02d %s", k_wday[tm.tm_wday % 7], tm.tm_mday, k_mon[tm.tm_mon % 12]);

    if (subject_hh) lv_subject_set_string(subject_hh, hh);
    if (subject_mm) lv_subject_set_string(subject_mm, mm);
    if (subject_ampm) lv_subject_set_string(subject_ampm, ampm);
    if (subject_time_str) lv_subject_set_string(subject_time_str, time_str);
    if (subject_date_str) lv_subject_set_string(subject_date_str, date_str);
}

/* ---------------- calculator keys ---------------- */

void tuya_calc_del(lv_event_t * event)
{
    LV_UNUSED(event);
    const char * expr = lv_subject_get_string(subject_calc_expr);
    if (expr == NULL) {
        return;
    }
    char buf[256];
    strncpy(buf, expr, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    size_t len = strlen(buf);
    if (len > 0) {
        buf[len - 1] = '\0';
    }
    if (buf[0] == '\0') {
        strcpy(buf, "0");
    }
    lv_subject_set_string(subject_calc_expr, buf);
}

/* ---------------- radar: real BLE results into subjects ---------------- */

static void __set_rf_row(int row, const char * name, int8_t rssi)
{
    lv_subject_t * n = (row == 1) ? subject_rf_1_name : (row == 2) ? subject_rf_2_name : subject_rf_3_name;
    lv_subject_t * r = (row == 1) ? subject_rf_1_rssi : (row == 2) ? subject_rf_2_rssi : subject_rf_3_rssi;
    if (n == NULL || r == NULL) {
        return;
    }
    char buf[48];
    if (name == NULL || name[0] == '\0') {
        snprintf(buf, sizeof(buf), "Unnamed device");
    } else {
        snprintf(buf, sizeof(buf), "%s", name);
    }
    lv_subject_set_string(n, buf);
    snprintf(buf, sizeof(buf), "%d dBm", rssi);
    lv_subject_set_string(r, buf);
}

static void __radar_tick_cb(lv_timer_t * timer)
{
    LV_UNUSED(timer);
    if (subject_rf_count == NULL) {
        return;
    }

    int filter = subject_rf_filter ? lv_subject_get_int(subject_rf_filter) : 0;
    if (filter == 2) {
        /* The SDK exposes BLE advertising capture only; Wi-Fi AP scan is not surfaced. */
        lv_subject_set_int(subject_rf_count, 0);
        return;
    }

    tuya_os_ble_dev_t devs[24];
    uint32_t n = tuya_os_ble_get_results(devs, 24);

    /* keep the three strongest */
    int best_idx[3] = {-1, -1, -1};
    for (uint32_t i = 0; i < n; i++) {
        for (int slot = 0; slot < 3; slot++) {
            if (best_idx[slot] < 0 || devs[i].rssi > devs[best_idx[slot]].rssi) {
                for (int move = 2; move > slot; move--) {
                    best_idx[move] = best_idx[move - 1];
                }
                best_idx[slot] = (int)i;
                break;
            }
        }
    }

    int shown = (n > 3) ? 3 : (int)n;
    lv_subject_set_int(subject_rf_count, shown);
    for (int slot = 0; slot < 3; slot++) {
        if (slot < shown && best_idx[slot] >= 0) {
            __set_rf_row(slot + 1, devs[best_idx[slot]].name, devs[best_idx[slot]].rssi);
        } else {
            __set_rf_row(slot + 1, "", 0);
        }
    }
}
