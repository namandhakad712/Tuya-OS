#include "tuya_hw_bridge.h"
#include "tuya_home_os.h"
#include "tal_log.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static TDL_LED_HANDLE_T sg_led = NULL;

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

    lv_subject_add_observer(subject_led_on, __led_observer_cb, NULL);
    __led_observer_cb(NULL, subject_led_on);

    PR_NOTICE("tuya_hw_bridge: LED subject bound");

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
