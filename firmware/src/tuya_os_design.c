/**
 * @file tuya_os_design.c
 * @brief Tuya Home OS design tokens, tactile widgets and procedural canvas engines
 */

#include "tuya_os_native_priv.h"

os_ctx_t g_os;

/* ================= Tokens ================= */
static uint32_t mix(uint32_t a, uint32_t b, uint8_t t)
{
    uint32_t ar = (a >> 16) & 0xFF, ag = (a >> 8) & 0xFF, ab = a & 0xFF;
    uint32_t br = (b >> 16) & 0xFF, bg = (b >> 8) & 0xFF, bb = b & 0xFF;
    uint32_t r  = (ar * (255 - t) + br * t) / 255;
    uint32_t g  = (ag * (255 - t) + bg * t) / 255;
    uint32_t bl = (ab * (255 - t) + bb * t) / 255;
    return (r << 16) | (g << 8) | bl;
}

void os_theme_refresh(void)
{
    os_theme_t *t = &g_os.th;
    if (t->dark) {
        t->c_bg        = 0x050507;
        t->c_surface   = 0x0E0E12;
        t->c_subtle    = 0x16161D;
        t->c_hairline  = 0x23232C;
        t->c_ink       = 0xF5F5F7;
        t->c_secondary = 0x9898A6;
        t->c_muted     = 0x5C5C68;
        t->c_coral     = 0xFF7B47;
        t->c_emerald   = 0x22C55E;
        t->c_ochre     = 0xEAB308;
        t->c_peri      = 0xC084FC;
        t->c_accent    = 0x6E82FF;
        t->c_jet       = 0xF5F5F7;
        t->c_jet_fg    = 0x09090B;
    } else {
        t->c_bg        = 0xF7F7F4;
        t->c_surface   = 0xFFFFFF;
        t->c_subtle    = 0xF1F1EC;
        t->c_hairline  = 0xE5E5DF;
        t->c_ink       = 0x111113;
        t->c_secondary = 0x5C5C66;
        t->c_muted     = 0x91919C;
        t->c_coral     = 0xFF6B35;
        t->c_emerald   = 0x10B981;
        t->c_ochre     = 0xB47B2B;
        t->c_peri      = 0x9EA4FF;
        t->c_accent    = 0x294BFF;
        t->c_jet       = 0x111113;
        t->c_jet_fg    = 0xFFFFFF;
    }
    switch (t->accent) {
    case 1:  t->c_accent = t->c_coral;   break;
    case 2:  t->c_accent = t->c_emerald; break;
    case 3:  t->c_accent = t->c_ochre;   break;
    default: break;
    }
    t->c_accent_soft = mix(t->c_surface, t->c_accent, 26);
    t->c_pcb         = 0x0C1A14;
}

const lv_font_t *F_micro(void)
{
    switch (g_os.th.font_scale) {
    case 2:  return &lv_font_montserrat_16;
    case 1:  return &lv_font_montserrat_14;
    default: return &lv_font_montserrat_12;
    }
}

const lv_font_t *F_body(void)
{
    switch (g_os.th.font_scale) {
    case 2:  return &lv_font_montserrat_18;
    case 1:  return &lv_font_montserrat_16;
    default: return &lv_font_montserrat_14;
    }
}

const lv_font_t *F_title(void)
{
    switch (g_os.th.font_scale) {
    case 2:  return &lv_font_montserrat_24;
    case 1:  return &lv_font_montserrat_20;
    default: return &lv_font_montserrat_18;
    }
}

const lv_font_t *F_display(void)
{
    switch (g_os.th.font_scale) {
    case 2:  return &lv_font_montserrat_48;
    case 1:  return &lv_font_montserrat_44;
    default: return &lv_font_montserrat_40;
    }
}

const lv_font_t *F_hero(void)
{
    return &lv_font_montserrat_48;
}

int32_t ui_btn_h(int32_t base)
{
    return base;
}

/* Deferred screen rebuilds: never delete an event target's parent inside its handler */
static void (*sg_defer_q[4])(void);
static uint8_t sg_defer_n = 0;

static void defer_tramp(void *arg)
{
    (void)arg;
    if (sg_defer_n == 0) {
        return;
    }
    void (*fn)(void) = sg_defer_q[0];
    for (uint8_t i = 1; i < sg_defer_n; i++) {
        sg_defer_q[i - 1] = sg_defer_q[i];
    }
    sg_defer_n--;
    if (fn) {
        fn();
    }
}

void os_defer(void (*fn)(void))
{
    if (!fn || sg_defer_n >= 4) {
        return;
    }
    sg_defer_q[sg_defer_n++] = fn;
    lv_async_call(defer_tramp, NULL);
}

/* ================= Widgets ================= */
static void anim_scale(void *obj, int32_t v)
{
    lv_obj_set_style_transform_scale_x((lv_obj_t *)obj, v, 0);
    lv_obj_set_style_transform_scale_y((lv_obj_t *)obj, v, 0);
}

static void press_to(lv_obj_t *o, int32_t from, int32_t to, uint32_t ms)
{
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, o);
    lv_anim_set_exec_cb(&a, anim_scale);
    lv_anim_set_values(&a, from, to);
    lv_anim_set_time(&a, ms);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);
}

static void on_press(lv_event_t *e)
{
    press_to(lv_event_get_current_target(e), 256, 241, 110);
}

static void on_release(lv_event_t *e)
{
    press_to(lv_event_get_current_target(e), 241, 256, 200);
}

void ui_press(lv_obj_t *o)
{
    lv_obj_add_event_cb(o, on_press, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(o, on_release, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(o, on_release, LV_EVENT_PRESS_LOST, NULL);
}

void ui_card(lv_obj_t *o)
{
    lv_obj_set_style_bg_color(o, lv_color_hex(g_os.th.c_surface), 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(o, lv_color_hex(g_os.th.c_hairline), 0);
    lv_obj_set_style_border_width(o, 1, 0);
    lv_obj_set_style_radius(o, 16, 0);
    lv_obj_set_style_shadow_width(o, 0, 0);
}

void ui_subtle(lv_obj_t *o)
{
    lv_obj_set_style_bg_color(o, lv_color_hex(g_os.th.c_subtle), 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(o, lv_color_hex(g_os.th.c_hairline), 0);
    lv_obj_set_style_border_width(o, 1, 0);
    lv_obj_set_style_radius(o, 12, 0);
    lv_obj_set_style_shadow_width(o, 0, 0);
}

void ui_jet(lv_obj_t *o)
{
    lv_obj_set_style_bg_color(o, lv_color_hex(g_os.th.c_jet), 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(o, 0, 0);
    lv_obj_set_style_radius(o, 8, 0);
    lv_obj_set_style_shadow_width(o, 0, 0);
    lv_obj_set_style_pad_hor(o, 10, 0);
    lv_obj_set_style_pad_ver(o, 6, 0);
}

void ui_ghost(lv_obj_t *o)
{
    lv_obj_set_style_bg_color(o, lv_color_hex(g_os.th.c_surface), 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(o, lv_color_hex(g_os.th.c_hairline), 0);
    lv_obj_set_style_border_width(o, 1, 0);
    lv_obj_set_style_radius(o, 8, 0);
    lv_obj_set_style_shadow_width(o, 0, 0);
    lv_obj_set_style_pad_hor(o, 10, 0);
    lv_obj_set_style_pad_ver(o, 6, 0);
}

lv_obj_t *ui_label(lv_obj_t *parent, const char *txt, const lv_font_t *font, uint32_t color)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_label_set_text(l, txt ? txt : "");
    lv_obj_set_style_text_color(l, lv_color_hex(color), 0);
    lv_obj_set_style_text_font(l, font, 0);
    return l;
}

static lv_obj_t *mk_btn(lv_obj_t *parent, const char *txt, bool jet)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_remove_style_all(b);
    if (jet) {
        ui_jet(b);
    } else {
        ui_ghost(b);
    }
    ui_press(b);
    lv_obj_t *l = ui_label(b, txt, F_body(), jet ? g_os.th.c_jet_fg : g_os.th.c_ink);
    lv_obj_center(l);
    return b;
}

lv_obj_t *ui_btn_jet(lv_obj_t *parent, const char *txt)
{
    return mk_btn(parent, txt, true);
}

lv_obj_t *ui_btn_ghost(lv_obj_t *parent, const char *txt)
{
    return mk_btn(parent, txt, false);
}

lv_obj_t *ui_bracket(lv_obj_t *parent, const char *txt, lv_event_cb_t cb)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_remove_style_all(b);
    lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_all(b, 2, 0);
    lv_obj_set_style_radius(b, 6, 0);
    ui_press(b);
    if (cb) {
        lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL);
    }
    lv_obj_t *l = ui_label(b, txt, F_micro(), g_os.th.c_secondary);
    lv_obj_center(l);
    return b;
}

lv_obj_t *ui_switch(lv_obj_t *parent, bool on, lv_event_cb_t cb)
{
    lv_obj_t *sw = lv_switch_create(parent);
    lv_obj_set_size(sw, 38, 20);
    lv_obj_set_style_bg_color(sw, lv_color_hex(g_os.th.c_hairline), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(sw, 0, 0);
    lv_obj_set_style_bg_opa(sw, LV_OPA_TRANSP, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(sw, lv_color_hex(g_os.th.c_emerald), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(sw, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(sw, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_style_shadow_width(sw, 0, 0);
    if (on) {
        lv_obj_add_state(sw, LV_STATE_CHECKED);
    }
    if (cb) {
        lv_obj_add_event_cb(sw, cb, LV_EVENT_VALUE_CHANGED, NULL);
    }
    return sw;
}

lv_obj_t *ui_slider(lv_obj_t *parent, int32_t min, int32_t max, int32_t val)
{
    lv_obj_t *s = lv_slider_create(parent);
    lv_obj_set_height(s, 14);
    lv_slider_set_range(s, min, max);
    lv_slider_set_value(s, val, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(s, lv_color_hex(g_os.th.c_subtle), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s, lv_color_hex(g_os.th.c_accent), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(s, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(s, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
    lv_obj_set_style_shadow_width(s, 0, 0);
    return s;
}

lv_obj_t *ui_seg_pill(lv_obj_t *parent, const char *txt, bool active)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_remove_style_all(b);
    lv_obj_set_style_radius(b, 8, 0);
    if (active) {
        lv_obj_set_style_bg_color(b, lv_color_hex(g_os.th.c_jet), 0);
        lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    } else {
        lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    }
    lv_obj_set_style_pad_hor(b, 8, 0);
    lv_obj_set_style_pad_ver(b, 5, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    ui_press(b);
    lv_obj_t *l = ui_label(b, txt, F_micro(), active ? g_os.th.c_jet_fg : g_os.th.c_secondary);
    lv_obj_center(l);
    return b;
}

lv_obj_t *ui_card_title(lv_obj_t *parent, const char *txt)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_label_set_text(l, txt);
    lv_obj_set_style_text_color(l, lv_color_hex(g_os.th.c_accent), 0);
    lv_obj_set_style_text_font(l, F_micro(), 0);
    return l;
}

/* ================= Canvas engines ================= */
#define UI_CANVAS_MAX 8
static uint16_t *sg_cv_buf[UI_CANVAS_MAX];
static uint32_t  sg_cv_cnt = 0;

lv_obj_t *ui_canvas(lv_obj_t *parent, int32_t w, int32_t h)
{
    if (w <= 0 || h <= 0 || sg_cv_cnt >= UI_CANVAS_MAX) {
        return NULL;
    }
    uint16_t *buf = (uint16_t *)tal_psram_malloc((size_t)w * h * 2u);
    if (buf == NULL) {
        return NULL;
    }
    lv_obj_t *c = lv_canvas_create(parent);
    lv_canvas_set_buffer(c, buf, w, h, LV_COLOR_FORMAT_RGB565);
    lv_obj_set_size(c, w, h);
    lv_obj_clear_flag(c, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_pad_all(c, 0, 0);
    lv_obj_set_style_border_width(c, 0, 0);
    sg_cv_buf[sg_cv_cnt++] = buf;
    return c;
}

void ui_canvas_free_all(void)
{
    for (uint32_t i = 0; i < sg_cv_cnt; i++) {
        if (sg_cv_buf[i]) {
            tal_psram_free(sg_cv_buf[i]);
            sg_cv_buf[i] = NULL;
        }
    }
    sg_cv_cnt = 0;
}

static inline uint16_t c565(uint32_t hex)
{
    uint16_t r = (uint16_t)(((hex >> 19) & 0x1F) << 11);
    uint16_t g = (uint16_t)(((hex >> 10) & 0x3F) << 5);
    uint16_t b = (uint16_t)((hex >> 3) & 0x1F);
    return (uint16_t)(r | g | b);
}

static int cv_w(lv_obj_t *c)
{
    return (int)lv_obj_get_width(c);
}

static int cv_h(lv_obj_t *c)
{
    return (int)lv_obj_get_height(c);
}

static uint16_t *cv_buf(lv_obj_t *c)
{
    return (uint16_t *)lv_canvas_get_buf(c);
}

void cv_fill(lv_obj_t *canvas, uint32_t color)
{
    uint16_t *b = cv_buf(canvas);
    int       n = cv_w(canvas) * cv_h(canvas);
    if (!b || n <= 0) {
        return;
    }
    uint16_t v = c565(color);
    for (int i = 0; i < n; i++) {
        b[i] = v;
    }
    lv_obj_invalidate(canvas);
}

static void px(uint16_t *b, int w, int h, int x, int y, uint16_t c)
{
    if (x < 0 || y < 0 || x >= w || y >= h) {
        return;
    }
    b[y * w + x] = c;
}

static void rect(uint16_t *b, int w, int h, int x0, int y0, int rw, int rh, uint16_t c)
{
    for (int y = y0; y < y0 + rh; y++) {
        for (int x = x0; x < x0 + rw; x++) {
            px(b, w, h, x, y, c);
        }
    }
}

static void line(uint16_t *b, int w, int h, int x0, int y0, int x1, int y1, uint16_t c, int th)
{
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (1) {
        for (int oy = -th / 2; oy <= th / 2; oy++) {
            for (int ox = -th / 2; ox <= th / 2; ox++) {
                px(b, w, h, x0 + ox, y0 + oy, c);
            }
        }
        if (x0 == x1 && y0 == y1) {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static const uint8_t k_bayer[16] = { 0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5 };

/* 4x4 Bayer halftone dual-sine wave (8px tiles) */
void cv_wave(lv_obj_t *canvas, uint32_t t)
{
    uint16_t *b = cv_buf(canvas);
    int w = cv_w(canvas), h = cv_h(canvas);
    if (!b || w <= 0) {
        return;
    }
    uint16_t cb  = c565(g_os.th.c_surface);
    uint16_t ink = c565(mix(g_os.th.c_surface, g_os.th.c_accent, 60));
    uint16_t ink2 = c565(mix(g_os.th.c_surface, g_os.th.c_peri, 45));
    for (int i = 0; i < w * h; i++) {
        b[i] = cb;
    }
    int cell = 4;
    for (int y = 0; y < h; y += cell) {
        for (int x = 0; x < w; x += cell) {
            float fx = (float)x / (float)w, fy = (float)y / (float)h;
            float s = 0.52f
                    + 0.34f * sinf(fx * 6.283f * 1.2f + (float)t * 0.02f)
                    + 0.26f * sinf(fy * 6.283f * 1.9f - (float)t * 0.013f + fx * 2.4f);
            if (s < 0) s = 0;
            if (s > 1) s = 1;
            uint8_t th = k_bayer[((y / cell) & 3) * 4 + ((x / cell) & 3)];
            if ((float)th / 16.0f < s) {
                uint16_t c = (s > 0.72f) ? ink : ink2;
                rect(b, w, h, x, y, cell - 1, cell - 1, c);
            }
        }
    }
    lv_obj_invalidate(canvas);
}

/* Thermal mosaic presence (8px tiles) */
void cv_thermal(lv_obj_t *canvas, uint32_t t)
{
    uint16_t *b = cv_buf(canvas);
    int w = cv_w(canvas), h = cv_h(canvas);
    if (!b || w <= 0) {
        return;
    }
    uint32_t pal[4] = { mix(g_os.th.c_bg, g_os.th.c_accent, 70),
                        mix(g_os.th.c_bg, g_os.th.c_peri, 80),
                        g_os.th.c_coral,
                        g_os.th.c_ochre };
    for (int i = 0; i < w * h; i++) {
        b[i] = c565(g_os.th.c_bg);
    }
    float cx = 0.5f + 0.22f * sinf((float)t * 0.012f);
    float cy = 0.5f + 0.18f * cosf((float)t * 0.009f);
    int cell = 8;
    for (int y = 0; y < h; y += cell) {
        for (int x = 0; x < w; x += cell) {
            float dx = (float)x / (float)w - cx;
            float dy = (float)y / (float)h - cy;
            float d  = sqrtf(dx * dx + dy * dy);
            float heat = 1.0f - d * 1.9f;
            if (heat <= 0.06f) {
                continue;
            }
            if (heat > 1) heat = 1;
            int idx = (heat > 0.72f) ? 3 : (heat > 0.45f ? 2 : (heat > 0.22f ? 1 : 0));
            uint8_t th = k_bayer[((y / cell) & 3) * 4 + ((x / cell) & 3)];
            if ((float)th / 16.0f < heat) {
                rect(b, w, h, x, y, cell - 1, cell - 1, c565(pal[idx]));
            }
        }
    }
    lv_obj_invalidate(canvas);
}

/* Quantized micro-tile sphere */
void cv_globe(lv_obj_t *canvas, uint32_t t)
{
    uint16_t *b = cv_buf(canvas);
    int w = cv_w(canvas), h = cv_h(canvas);
    if (!b || w <= 0) {
        return;
    }
    for (int i = 0; i < w * h; i++) {
        b[i] = c565(g_os.th.c_bg);
    }
    float cx = w * 0.5f, cy = h * 0.5f;
    float rad = (w < h ? w : h) * 0.42f;
    float rot = (float)t * 0.02f;
    int cell = 6;
    for (int y = 0; y < h; y += cell) {
        for (int x = 0; x < w; x += cell) {
            float nx = (x - cx) / rad, ny = (y - cy) / rad;
            float r2 = nx * nx + ny * ny;
            if (r2 > 1.0f) {
                continue;
            }
            float nz = sqrtf(1.0f - r2);
            float px3 = nx * cosf(rot) - nz * sinf(rot);
            float lon = atan2f(px3, ny);
            float z   = cosf(lon * 2.0f + rot * 2.0f) * 0.5f + 0.5f;
            int sz = (int)(2.0f + 4.0f * (0.45f + 0.55f * nz));
            uint16_t c = c565(mix(g_os.th.c_accent, g_os.th.c_peri, (uint8_t)(z * 90)));
            if (z > 0.86f) {
                c = c565(g_os.th.c_coral);
            }
            rect(b, w, h, x, y, sz, sz, c);
        }
    }
    lv_obj_invalidate(canvas);
}

/* Split-quantize curtain dimmer */
void cv_curtain(lv_obj_t *canvas, uint8_t pct, uint8_t kelvin)
{
    uint16_t *b = cv_buf(canvas);
    int w = cv_w(canvas), h = cv_h(canvas);
    if (!b || w <= 0) {
        return;
    }
    if (pct > 100) pct = 100;
    uint32_t warm = 0xF59E0B;
    if (kelvin == 0) warm = 0xEAB308;
    else if (kelvin == 2) warm = 0x93C5FD;
    else if (kelvin == 3) warm = 0x818CF8;
    int split = (w * pct) / 100;
    uint16_t left  = c565(mix(g_os.th.c_bg, warm, 70));
    uint16_t left2 = c565(mix(g_os.th.c_bg, warm, 32));
    uint16_t right = c565(g_os.th.c_bg);
    uint16_t tile  = c565(mix(g_os.th.c_bg, warm, 45));
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (x < split) {
                uint8_t k = (uint8_t)(255 - (x * 120) / (split > 0 ? split : 1));
                b[y * w + x] = (k > 128) ? left : left2;
            } else {
                b[y * w + x] = right;
            }
        }
    }
    for (int y = 0; y < h; y += 8) {
        for (int x = split + 4; x < w; x += 8) {
            int d = x - split;
            if (d < 46 && ((x + y) % 3 != 0)) {
                rect(b, w, h, x, y, 6, 6, tile);
            }
        }
    }
    for (int y = 0; y < h; y++) {
        px(b, w, h, split, y, 0xFFFF);
        px(b, w, h, split - 1, y, 0xFFFF);
    }
    lv_obj_invalidate(canvas);
}

/* Energy tile globe: cobalt -> magenta -> coral -> gold */
void cv_energy(lv_obj_t *canvas, uint32_t t)
{
    uint16_t *b = cv_buf(canvas);
    int w = cv_w(canvas), h = cv_h(canvas);
    if (!b || w <= 0) {
        return;
    }
    for (int i = 0; i < w * h; i++) {
        b[i] = c565(g_os.th.c_bg);
    }
    float cx = w * 0.5f, cy = h * 0.5f;
    float rad = (w < h ? w : h) * 0.40f;
    int cell = 6;
    for (int y = 0; y < h; y += cell) {
        for (int x = 0; x < w; x += cell) {
            float nx = (x - cx) / rad, ny = (y - cy) / rad;
            float r2 = nx * nx + ny * ny;
            if (r2 > 1.0f) {
                continue;
            }
            float nz = sqrtf(1.0f - r2);
            float heat = (0.5f + 0.5f * sinf((float)t * 0.02f + nx * 3.0f + ny * 2.0f)) * (0.45f + 0.55f * nz);
            uint32_t col;
            if (heat > 0.78f) col = 0xF59E0B;
            else if (heat > 0.55f) col = g_os.th.c_coral;
            else if (heat > 0.32f) col = 0xC026D3;
            else col = mix(g_os.th.c_bg, g_os.th.c_accent, 80);
            rect(b, w, h, x, y, cell - 1, cell - 1, c565(col));
        }
    }
    lv_obj_invalidate(canvas);
}

/* Analog clock face */
void cv_analog(lv_obj_t *canvas, int hh, int mm, int ss)
{
    uint16_t *b = cv_buf(canvas);
    int w = cv_w(canvas), h = cv_h(canvas);
    if (!b || w <= 0) {
        return;
    }
    for (int i = 0; i < w * h; i++) {
        b[i] = c565(g_os.th.c_surface);
    }
    float cx = w * 0.5f, cy = h * 0.5f;
    float r  = (w < h ? w : h) * 0.42f;
    uint16_t ink = c565(g_os.th.c_ink);
    uint16_t sec = c565(g_os.th.c_coral);
    uint16_t mut = c565(g_os.th.c_muted);
    for (int a = 0; a < 360; a += 2) {
        float rr = (float)a * 0.0174533f;
        int x = (int)(cx + cosf(rr) * r);
        int y = (int)(cy + sinf(rr) * r);
        px(b, w, h, x, y, (a % 30 == 0) ? ink : mut);
    }
    float a1 = ((float)(hh % 12) + mm / 60.0f) * 30.0f - 90.0f;
    float a2 = ((float)mm + ss / 60.0f) * 6.0f - 90.0f;
    float a3 = (float)ss * 6.0f - 90.0f;
    line(b, w, h, (int)cx, (int)cy,
         (int)(cx + cosf(a1 * 0.0174533f) * r * 0.5f),
         (int)(cy + sinf(a1 * 0.0174533f) * r * 0.5f), ink, 3);
    line(b, w, h, (int)cx, (int)cy,
         (int)(cx + cosf(a2 * 0.0174533f) * r * 0.72f),
         (int)(cy + sinf(a2 * 0.0174533f) * r * 0.72f), ink, 2);
    line(b, w, h, (int)cx, (int)cy,
         (int)(cx + cosf(a3 * 0.0174533f) * r * 0.82f),
         (int)(cy + sinf(a3 * 0.0174533f) * r * 0.82f), sec, 1);
    rect(b, w, h, (int)cx - 2, (int)cy - 2, 4, 4, ink);
    lv_obj_invalidate(canvas);
}
