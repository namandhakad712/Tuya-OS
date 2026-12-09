/**
 * @file tuya_os_native_apps_b.c
 * @brief Tuya Home OS apps: Rabbit AI, Calculator, Notes, News, PCB LEDs,
 *        Living Room dimmer, Climate, Energy
 */

#include "tuya_os_native_priv.h"
#include "tkl_adc.h"

static uint16_t c565b(uint32_t hex)
{
    return (uint16_t)((((hex >> 19) & 0x1F) << 11) | (((hex >> 10) & 0x3F) << 5) | ((hex >> 3) & 0x1F));
}

static uint32_t mix_color(uint32_t a, uint32_t b, uint8_t t)
{
    uint32_t ar = (a >> 16) & 0xFF, ag = (a >> 8) & 0xFF, ab = a & 0xFF;
    uint32_t br = (b >> 16) & 0xFF, bg = (b >> 8) & 0xFF, bb = b & 0xFF;
    uint32_t r  = (ar * (255 - t) + br * t) / 255;
    uint32_t g  = (ag * (255 - t) + bg * t) / 255;
    uint32_t bl = (ab * (255 - t) + bb * t) / 255;
    return (r << 16) | (g << 8) | bl;
}

/* ============================================================================
 * RABBIT AI
 * ========================================================================== */
static lv_obj_t *s_ai_cv, *s_ai_reply, *s_ai_badge, *s_ai_state;
static uint16_t  s_ai_phase = 0;
static uint16_t *s_ai_buf = NULL;
static char      s_ai_text_buf[200] = "Namaste! Tap the orb to speak, or ask me to start a focus timer, scan RF, or open a site.";

static void ai_draw(void)
{
    if (!s_ai_cv || !s_ai_buf) return;
    int w = 294, h = 112;
    uint16_t bg = c565b(g_os.th.c_surface);
    for (int i = 0; i < w * h; i++) s_ai_buf[i] = bg;
    int cx = w / 2, cy = h / 2;
    for (int ring = 0; ring < 3; ring++) {
        int rad = 22 + ring * 12;
        float rot = (float)(s_ai_phase * (2 + ring)) * 0.02f;
        uint16_t col = c565b(ring == 0 ? g_os.th.c_accent : (ring == 1 ? g_os.th.c_peri : g_os.th.c_coral));
        for (int a = 0; a < 360; a += 2) {
            float ra = (float)a * 0.0174533f + rot;
            int x = (int)(cx + cosf(ra) * rad);
            int y = (int)(cy + sinf(ra) * rad * 0.62f);
            if (x >= 0 && y >= 0 && x < w && y < h) s_ai_buf[y * w + x] = col;
        }
    }
    for (int i = 0; i < 260; i++) {
        float ra = (float)i * 0.024f + (float)s_ai_phase * 0.03f;
        int rad = 10 + (i % 26);
        int x = (int)(cx + cosf(ra) * rad);
        int y = (int)(cy + sinf(ra * 1.7f) * rad * 0.5f);
        if (x >= 0 && y >= 0 && x < w && y < h) s_ai_buf[y * w + x] = c565b(g_os.th.c_ink);
    }
    lv_obj_invalidate(s_ai_cv);
}

static void ai_set_reply(const char *txt)
{
    if (!txt) return;
    snprintf(s_ai_text_buf, sizeof(s_ai_text_buf), "%s", txt);
    if (s_ai_reply) lv_label_set_text(s_ai_reply, s_ai_text_buf);
}

static void on_ai_send(const char *txt, void *ud)
{
    (void)ud;
    if (!txt || !txt[0]) return;
    ai_set_reply(txt);
    if (g_os.cb.on_ai_text) g_os.cb.on_ai_text(txt, true);
}

static void on_ai_input(lv_event_t *e)
{
    (void)e;
    app_open_kbd("Ask Rabbit", "", false, on_ai_send, NULL);
}

static void on_ai_mic(lv_event_t *e)
{
    (void)e;
    if (g_os.cb.on_ai_wake) g_os.cb.on_ai_wake();
    os_toast("Listening...");
}

static void on_ai_chip(lv_event_t *e)
{
    const char *q = (const char *)lv_event_get_user_data(e);
    ai_set_reply(q);
    if (g_os.cb.on_ai_text) g_os.cb.on_ai_text(q, true);
}

static void ai_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_AI, "Rabbit AI", NULL, NULL);
    s_ai_cv = NULL;
    s_ai_reply = NULL;

    lv_obj_t *stage = lv_obj_create(body);
    lv_obj_remove_style_all(stage);
    lv_obj_set_size(stage, 298, 158);
    lv_obj_set_pos(stage, 11, 0);
    ui_card(stage);
    lv_obj_set_style_pad_all(stage, 0, 0);
    lv_obj_set_style_clip_corner(stage, true, 0);

    lv_obj_t *cv = lv_canvas_create(stage);
    if (!s_ai_buf) s_ai_buf = (uint16_t *)tal_psram_malloc(294 * 112 * 2);
    if (s_ai_buf) {
        lv_canvas_set_buffer(cv, s_ai_buf, 294, 112, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, 294, 112);
        lv_obj_set_pos(cv, 1, 32);
        lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(cv, on_ai_mic, LV_EVENT_CLICKED, NULL);
        s_ai_cv = cv;
        ai_draw();
    }

    s_ai_badge = ui_label(stage, "STANDBY", F_micro(), t->c_accent);
    lv_obj_set_pos(s_ai_badge, 10, 8);
    s_ai_state = ui_label(stage, "HINGLISH", F_micro(), t->c_secondary);
    lv_obj_align(s_ai_state, LV_ALIGN_TOP_RIGHT, -10, 8);
    lv_obj_t *hint = ui_label(stage, "TAP VISUALIZER TO SPEAK", F_micro(), t->c_muted);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -6);

    lv_obj_t *reply = lv_obj_create(body);
    lv_obj_remove_style_all(reply);
    lv_obj_set_size(reply, 298, 148);
    lv_obj_set_pos(reply, 11, 164);
    ui_card(reply);
    lv_obj_set_style_pad_all(reply, 10, 0);
    s_ai_reply = ui_label(reply, s_ai_text_buf, F_body(), t->c_ink);
    lv_obj_set_width(s_ai_reply, 274);
    lv_label_set_long_mode(s_ai_reply, LV_LABEL_LONG_WRAP);

    lv_obj_t *chips = lv_obj_create(body);
    lv_obj_remove_style_all(chips);
    lv_obj_set_size(chips, 298, 28);
    lv_obj_set_pos(chips, 11, 318);
    lv_obj_set_flex_flow(chips, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(chips, 6, 0);
    const char *qs[3] = { "Blink PCB", "25m focus", "Scan RF" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = ui_btn_ghost(chips, qs[i]);
        lv_obj_set_size(b, 84, 26);
        lv_obj_add_event_cb(b, on_ai_chip, LV_EVENT_CLICKED, (void *)qs[i]);
    }

    lv_obj_t *mic = ui_btn_jet(body, "Speak");
    lv_obj_set_size(mic, 96, 32);
    lv_obj_set_pos(mic, 11, 352);
    lv_obj_add_event_cb(mic, on_ai_mic, LV_EVENT_CLICKED, NULL);
    lv_obj_t *ask = ui_btn_ghost(body, "Ask by text...");
    lv_obj_set_size(ask, 186, 32);
    lv_obj_set_pos(ask, 113, 352);
    lv_obj_add_event_cb(ask, on_ai_input, LV_EVENT_CLICKED, NULL);
}

/* ============================================================================
 * CALCULATOR
 * ========================================================================== */
static char    s_calc_expr[64] = "";
static char    s_calc_out[32] = "0";
static lv_obj_t *s_calc_expr_lbl, *s_calc_val_lbl;

static const char *ce;
static double cexpr(void);

static double cnum(void)
{
    while (*ce == ' ') ce++;
    double v = 0;
    bool   dot = false;
    double frac = 0.1;
    while ((*ce >= '0' && *ce <= '9') || *ce == '.') {
        if (*ce == '.') dot = true;
        else if (!dot) v = v * 10 + (*ce - '0');
        else { v += (*ce - '0') * frac; frac /= 10; }
        ce++;
    }
    return v;
}

static double cfactor(void)
{
    while (*ce == ' ') ce++;
    if (*ce == '-') { ce++; return -cfactor(); }
    if (*ce == '+') { ce++; return cfactor(); }
    if (*ce == '(') {
        ce++;
        double v = cexpr();
        if (*ce == ')') ce++;
        return v;
    }
    return cnum();
}

static double cterm(void)
{
    double v = cfactor();
    for (;;) {
        while (*ce == ' ') ce++;
        if (*ce == '*') { ce++; v *= cfactor(); }
        else if (*ce == '/') { ce++; double d = cfactor(); v = d != 0 ? v / d : 0; }
        else if (*ce == '%') { ce++; double d = cfactor(); v = d != 0 ? fmod(v, d) : 0; }
        else break;
    }
    return v;
}

static double cexpr(void)
{
    double v = cterm();
    for (;;) {
        while (*ce == ' ') ce++;
        if (*ce == '+') { ce++; v += cterm(); }
        else if (*ce == '-') { ce++; v -= cterm(); }
        else break;
    }
    return v;
}

static void calc_show(void)
{
    if (s_calc_expr_lbl) lv_label_set_text(s_calc_expr_lbl, s_calc_expr[0] ? s_calc_expr : "0");
    if (s_calc_val_lbl) lv_label_set_text(s_calc_val_lbl, s_calc_out);
}

static void calc_press(const char *k)
{
    if (strcmp(k, "C") == 0) {
        s_calc_expr[0] = 0;
        snprintf(s_calc_out, sizeof(s_calc_out), "0");
    } else if (strcmp(k, "=") == 0) {
        ce = s_calc_expr;
        double v = cexpr();
        if (fabs(v - (double)(long long)v) < 0.000001) {
            snprintf(s_calc_out, sizeof(s_calc_out), "%lld", (long long)v);
        } else {
            snprintf(s_calc_out, sizeof(s_calc_out), "%.4f", v);
        }
        strcpy(s_calc_expr, s_calc_out);
    } else if (strcmp(k, "+/-") == 0) {
        size_t l = strlen(s_calc_expr);
        if (l + 2 < sizeof(s_calc_expr)) {
            memmove(s_calc_expr + 1, s_calc_expr, l + 1);
            s_calc_expr[0] = '-';
        }
    } else {
        size_t l = strlen(s_calc_expr);
        if (l + 2 < sizeof(s_calc_expr)) {
            s_calc_expr[l] = k[0];
            s_calc_expr[l + 1] = 0;
        }
    }
    calc_show();
}

static void on_calc_key(lv_event_t *e)
{
    calc_press((const char *)lv_event_get_user_data(e));
}

static void on_calc_clear(lv_event_t *e)
{
    (void)e;
    calc_press("C");
}

static const char *s_keys[20] = {
    "C", "+/-", "%", "/",
    "7", "8", "9", "*",
    "4", "5", "6", "-",
    "1", "2", "3", "+",
    "0", ".", "=", "EMPTY"
};

static void calc_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_CALC, "Calculator", "[ Clear ]", on_calc_clear);
    s_calc_expr_lbl = s_calc_val_lbl = NULL;

    lv_obj_t *tape = lv_obj_create(body);
    lv_obj_remove_style_all(tape);
    lv_obj_set_size(tape, 298, 96);
    lv_obj_set_pos(tape, 11, 0);
    ui_card(tape);
    lv_obj_set_style_pad_all(tape, 12, 0);
    s_calc_expr_lbl = ui_label(tape, "0", F_micro(), t->c_muted);
    lv_obj_align(s_calc_expr_lbl, LV_ALIGN_TOP_RIGHT, 0, 0);
    s_calc_val_lbl = ui_label(tape, "0", F_display(), t->c_ink);
    lv_obj_align(s_calc_val_lbl, LV_ALIGN_BOTTOM_RIGHT, 0, 0);

    lv_obj_t *grid = lv_obj_create(body);
    lv_obj_remove_style_all(grid);
    lv_obj_set_size(grid, 298, 260);
    lv_obj_set_pos(grid, 11, 104);
    lv_obj_set_flex_flow(grid, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_row(grid, 6, 0);
    lv_obj_set_style_pad_column(grid, 6, 0);

    for (int i = 0; i < 19; i++) {
        bool is_op = (i % 4 == 3) || i < 4;
        bool is_eq = (i == 18);
        lv_obj_t *b = lv_button_create(grid);
        lv_obj_remove_style_all(b);
        lv_obj_set_size(b, is_eq ? 138 : 70, 44);
        lv_obj_set_style_radius(b, 12, 0);
        lv_obj_set_style_bg_color(b, lv_color_hex(is_eq ? t->c_jet : (is_op ? t->c_accent_soft : t->c_surface)), 0);
        lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(b, lv_color_hex(t->c_hairline), 0);
        lv_obj_set_style_border_width(b, is_eq ? 0 : 1, 0);
        ui_press(b);
        lv_obj_add_event_cb(b, on_calc_key, LV_EVENT_CLICKED, (void *)s_keys[i]);
        const char *disp = s_keys[i];
        if (strcmp(disp, "/") == 0) disp = "/";
        else if (strcmp(disp, "*") == 0) disp = "x";
        else if (strcmp(disp, "-") == 0) disp = "-";
        lv_obj_t *l = ui_label(b, disp, F_body(), is_eq ? t->c_jet_fg : (is_op ? t->c_accent : t->c_ink));
        lv_obj_center(l);
    }
    calc_show();
}

/* ============================================================================
 * NOTES
 * ========================================================================== */
static lv_obj_t *s_notes_body;
static int32_t   s_note_edit = -1;
static bool      s_notes_loaded = false;

static void notes_load(void)
{
    if (s_notes_loaded) return;
    s_notes_loaded = true;
    uint8_t *buf = NULL;
    size_t   len = 0;
    if (tal_kv_get("os_notes", &buf, &len) == OPRT_OK && buf && len > 1) {
        char *s = (char *)buf;
        s[len] = 0;
        char *line = strtok(s, "\n");
        while (line && g_os.note_cnt < OS_MAX_NOTES) {
            char t[32] = {0}, b[160] = {0};
            if (sscanf(line, "%31[^|]|%159[^\n]", t, b) >= 1) {
                snprintf(g_os.notes[g_os.note_cnt].title, sizeof(g_os.notes[0].title), "%s", t);
                snprintf(g_os.notes[g_os.note_cnt].body, sizeof(g_os.notes[0].body), "%s", b);
                g_os.note_cnt++;
            }
            line = strtok(NULL, "\n");
        }
        tal_kv_free(buf);
    }
}

static void notes_save(void)
{
    char buf[1024];
    size_t pos = 0;
    for (uint32_t i = 0; i < g_os.note_cnt && pos + 200 < sizeof(buf); i++) {
        pos += snprintf(buf + pos, sizeof(buf) - pos, "%s|%s\n", g_os.notes[i].title, g_os.notes[i].body);
    }
    tal_kv_set("os_notes", (uint8_t *)buf, pos);
}

static void notes_build(void);
static void notes_rebuild_async(void) { notes_build(); }

static void note_edit_done(const char *txt, void *ud)
{
    int32_t idx = (int32_t)(intptr_t)ud;
    if (idx >= 0 && idx < (int32_t)g_os.note_cnt && txt) {
        snprintf(g_os.notes[idx].body, sizeof(g_os.notes[0].body), "%s", txt);
        notes_save();
    }
    s_note_edit = -1;
    os_defer(notes_rebuild_async);
}

static void on_note_open(lv_event_t *e)
{
    int32_t idx = (int32_t)(intptr_t)lv_event_get_user_data(e);
    if (idx < 0 || idx >= (int32_t)g_os.note_cnt) return;
    s_note_edit = idx;
    os_defer(notes_rebuild_async);
}

static void on_note_edit_body(lv_event_t *e)
{
    (void)e;
    if (s_note_edit < 0) return;
    app_open_kbd("Note body", g_os.notes[s_note_edit].body, false, note_edit_done, (void *)(intptr_t)s_note_edit);
}

static void note_title_done(const char *txt, void *ud)
{
    (void)ud;
    if (s_note_edit >= 0 && txt) {
        snprintf(g_os.notes[s_note_edit].title, sizeof(g_os.notes[0].title), "%s", txt);
        notes_save();
    }
    os_defer(notes_rebuild_async);
}

static void on_note_edit_title(lv_event_t *e)
{
    (void)e;
    if (s_note_edit < 0) return;
    app_open_kbd("Note title", g_os.notes[s_note_edit].title, false, note_title_done, NULL);
}

static void on_note_delete(lv_event_t *e)
{
    (void)e;
    if (s_note_edit < 0) return;
    for (uint32_t i = (uint32_t)s_note_edit; i + 1 < g_os.note_cnt; i++) {
        g_os.notes[i] = g_os.notes[i + 1];
    }
    if (g_os.note_cnt) g_os.note_cnt--;
    notes_save();
    s_note_edit = -1;
    os_defer(notes_rebuild_async);
}

static void on_note_new(lv_event_t *e)
{
    (void)e;
    if (g_os.note_cnt >= OS_MAX_NOTES) {
        os_toast("Notes full");
        return;
    }
    snprintf(g_os.notes[g_os.note_cnt].title, sizeof(g_os.notes[0].title), "Untitled note");
    snprintf(g_os.notes[g_os.note_cnt].body, sizeof(g_os.notes[0].body), "");
    s_note_edit = (int32_t)g_os.note_cnt;
    g_os.note_cnt++;
    notes_save();
    os_defer(notes_rebuild_async);
}

static void notes_build(void)
{
    os_theme_t *t = &g_os.th;
    notes_load();
    lv_obj_t *body = app_shell(TUYA_OS_APP_NOTES, "Notes", "+ Note", on_note_new);
    s_notes_body = body;

    if (s_note_edit >= 0 && s_note_edit < (int32_t)g_os.note_cnt) {
        lv_obj_t *card = lv_obj_create(body);
        lv_obj_remove_style_all(card);
        lv_obj_set_size(card, 298, 330);
        lv_obj_set_pos(card, 11, 0);
        ui_card(card);
        lv_obj_set_style_pad_all(card, 12, 0);

        lv_obj_t *title = ui_btn_ghost(card, g_os.notes[s_note_edit].title);
        lv_obj_set_size(title, 274, 40);
        lv_obj_set_pos(title, 0, 0);
        lv_obj_t *tl = lv_obj_get_child(title, 0);
        if (tl) lv_obj_set_style_text_font(tl, F_title(), 0);
        lv_obj_add_event_cb(title, on_note_edit_title, LV_EVENT_CLICKED, NULL);

        lv_obj_t *b = ui_label(card, g_os.notes[s_note_edit].body[0] ? g_os.notes[s_note_edit].body : "Tap to write...",
                               F_body(), g_os.notes[s_note_edit].body[0] ? t->c_ink : t->c_muted);
        lv_obj_set_width(b, 274);
        lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
        lv_obj_set_pos(b, 0, 52);

        lv_obj_t *eb = ui_btn_jet(card, "Edit Body");
        lv_obj_set_size(eb, 120, 32);
        lv_obj_align(eb, LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_obj_add_event_cb(eb, on_note_edit_body, LV_EVENT_CLICKED, NULL);

        lv_obj_t *del = ui_btn_ghost(card, "Delete");
        lv_obj_set_size(del, 90, 32);
        lv_obj_align(del, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
        lv_obj_add_event_cb(del, on_note_delete, LV_EVENT_CLICKED, NULL);
        return;
    }

    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, 298, 364);
    lv_obj_set_pos(list, 11, 0);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 6, 0);

    if (g_os.note_cnt == 0) {
        lv_obj_t *l = ui_label(list, "No notes yet. Tap + Note.", F_micro(), t->c_muted);
        lv_obj_set_pos(l, 4, 8);
    }
    for (uint32_t i = 0; i < g_os.note_cnt; i++) {
        lv_obj_t *row = lv_button_create(list);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, 298, 74);
        ui_card(row);
        lv_obj_set_style_pad_all(row, 10, 0);
        ui_press(row);
        lv_obj_add_event_cb(row, on_note_open, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        lv_obj_t *ti = ui_label(row, g_os.notes[i].title, F_body(), t->c_ink);
        lv_obj_set_pos(ti, 0, 0);
        lv_obj_t *bo = ui_label(row, g_os.notes[i].body[0] ? g_os.notes[i].body : "(empty)",
                                F_micro(), t->c_secondary);
        lv_obj_set_width(bo, 276);
        lv_label_set_long_mode(bo, LV_LABEL_LONG_DOT);
        lv_obj_set_pos(bo, 0, 24);
    }
}

/* ============================================================================
 * NEWS
 * ========================================================================== */
static int32_t s_news_open = -1;

static void news_build(void);
static void news_rebuild_async(void) { news_build(); }

static void on_news_open(lv_event_t *e)
{
    s_news_open = (int32_t)(intptr_t)lv_event_get_user_data(e);
    os_defer(news_rebuild_async);
}

static void on_news_sync(lv_event_t *e)
{
    (void)e;
    if (g_os.cb.on_news_req) g_os.cb.on_news_req();
    os_toast("Syncing headlines...");
}

static void on_news_read(lv_event_t *e)
{
    (void)e;
    if (s_news_open < 0) return;
    if (!g_os.cb.on_browser_open) return;
    if (g_os.news[s_news_open].url[0]) {
        g_os.cb.on_browser_open(g_os.news[s_news_open].url);
        return;
    }
    char url[200];
    snprintf(url, sizeof(url), "https://www.google.com/search?q=");
    size_t pos = strlen(url);
    const char *q = g_os.news[s_news_open].title;
    for (size_t i = 0; q[i] && pos + 4 < sizeof(url); i++) {
        url[pos++] = q[i] == ' ' ? '+' : q[i];
    }
    url[pos] = 0;
    g_os.cb.on_browser_open(url);
}

void apps_news_refresh(void)
{
    if (s_news_open >= (int32_t)g_os.news_cnt) s_news_open = -1;
    if (g_os.active == TUYA_OS_APP_NEWS) {
        news_build();
    }
}

void apps_ai_reply(const char *text)
{
    if (!text) return;
    snprintf(s_ai_text_buf, sizeof(s_ai_text_buf), "%s", text);
    if (s_ai_reply) {
        lv_label_set_text(s_ai_reply, s_ai_text_buf);
    }
}

static void news_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_NEWS, "The Dispatch", NULL, NULL);
    s_news_open = (s_news_open >= (int32_t)g_os.news_cnt) ? -1 : s_news_open;

    if (s_news_open >= 0 && s_news_open < (int32_t)g_os.news_cnt) {
        lv_obj_t *card = lv_obj_create(body);
        lv_obj_remove_style_all(card);
        lv_obj_set_size(card, 298, 350);
        lv_obj_set_pos(card, 11, 0);
        ui_card(card);
        lv_obj_set_style_pad_all(card, 12, 0);

        lv_obj_t *tag = ui_label(card, g_os.news[s_news_open].meta, F_micro(), t->c_accent);
        lv_obj_set_pos(tag, 0, 0);
        lv_obj_t *ti = ui_label(card, g_os.news[s_news_open].title, F_title(), t->c_ink);
        lv_obj_set_width(ti, 274);
        lv_label_set_long_mode(ti, LV_LABEL_LONG_WRAP);
        lv_obj_set_pos(ti, 0, 24);
        lv_obj_t *meta = ui_label(card, "HACKER NEWS • LIVE FEED", F_micro(), t->c_muted);
        lv_obj_set_pos(meta, 0, 130);
        lv_obj_t *bo = ui_label(card, "Full article opens in the Altare Cloud Browser.",
                                F_body(), t->c_secondary);
        lv_obj_set_width(bo, 274);
        lv_label_set_long_mode(bo, LV_LABEL_LONG_WRAP);
        lv_obj_set_pos(bo, 0, 152);

        lv_obj_t *read = ui_btn_jet(card, "Read in Browser");
        lv_obj_set_size(read, 160, 34);
        lv_obj_align(read, LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_obj_add_event_cb(read, on_news_read, LV_EVENT_CLICKED, NULL);
        lv_obj_t *back = ui_btn_ghost(card, "Back");
        lv_obj_set_size(back, 80, 34);
        lv_obj_align(back, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
        lv_obj_add_event_cb(back, on_news_open, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
        return;
    }

    lv_obj_t *top = lv_obj_create(body);
    lv_obj_remove_style_all(top);
    lv_obj_set_size(top, 298, 30);
    lv_obj_set_pos(top, 11, 0);
    lv_obj_t *l = ui_label(top, "MORNING BRIEFING", F_micro(), t->c_accent);
    lv_obj_set_pos(l, 0, 8);
    lv_obj_t *sync = ui_btn_jet(top, "Sync");
    lv_obj_set_size(sync, 64, 26);
    lv_obj_align(sync, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_add_event_cb(sync, on_news_sync, LV_EVENT_CLICKED, NULL);

    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, 298, 330);
    lv_obj_set_pos(list, 11, 36);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 8, 0);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_AUTO);

    if (g_os.news_cnt == 0) {
        lv_obj_t *e = ui_label(list, "No headlines yet.\nTap Sync to pull Hacker News.", F_micro(), t->c_muted);
        lv_label_set_long_mode(e, LV_LABEL_LONG_WRAP);
        lv_obj_set_width(e, 270);
    }
    for (uint32_t i = 0; i < g_os.news_cnt && i < OS_MAX_NEWS; i++) {
        lv_obj_t *card = lv_button_create(list);
        lv_obj_remove_style_all(card);
        lv_obj_set_size(card, 298, 84);
        ui_card(card);
        lv_obj_set_style_pad_all(card, 10, 0);
        ui_press(card);
        lv_obj_add_event_cb(card, on_news_open, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        lv_obj_t *src = ui_label(card, g_os.news[i].meta, F_micro(), t->c_accent);
        lv_obj_set_pos(src, 0, 0);
        lv_obj_t *ti = ui_label(card, g_os.news[i].title, F_body(), t->c_ink);
        lv_obj_set_width(ti, 276);
        lv_label_set_long_mode(ti, LV_LABEL_LONG_WRAP);
        lv_obj_set_pos(ti, 0, 18);
    }
}

/* ============================================================================
 * PCB LEDs
 * ========================================================================== */
static lv_obj_t *s_pcb_cv;
static uint16_t *s_pcb_buf;
static uint16_t  s_pcb_phase = 0;
static bool      s_pcb_on[4] = { false, false, false, false };

static void pcb_draw(void)
{
    if (!s_pcb_cv || !s_pcb_buf) return;
    int w = 296, h = 190;
    uint16_t bg = c565b(g_os.th.c_pcb);
    for (int i = 0; i < w * h; i++) s_pcb_buf[i] = bg;
    uint16_t trace = c565b(0x1F4D3A);
    for (int i = 0; i < 4; i++) {
        int y = 70 + i * 14;
        for (int x = 30; x < 266; x++) s_pcb_buf[y * w + x] = trace;
    }
    /* MCU package */
    for (int y = 62; y < 126; y++) {
        for (int x = 110; x < 186; x++) {
            bool border = (x < 113 || x > 182 || y < 65 || y > 122);
            s_pcb_buf[y * w + x] = border ? c565b(0x9CA3AF) : c565b(0x18181D);
        }
    }
    /* LEDs */
    int lx[4] = { 50, 50, 246, 246 };
    int ly[4] = { 58, 134, 58, 134 };
    for (int i = 0; i < 4; i++) {
        bool on = s_pcb_on[i];
        uint16_t col = on ? c565b(g_os.th.c_emerald) : c565b(0x2A3340);
        if (i == 2 && on) col = c565b(g_os.th.c_accent);
        if (i == 3 && on) col = c565b(g_os.th.c_coral);
        for (int dy = -10; dy <= 10; dy++) {
            for (int dx = -10; dx <= 10; dx++) {
                int d = dx * dx + dy * dy;
                if (d > 100) continue;
                int x = lx[i] + dx, y = ly[i] + dy;
                if (x < 0 || y < 0 || x >= w || y >= h) continue;
                if (d > 42) {
                    if (!on) continue;
                    s_pcb_buf[y * w + x] = c565b(0x0C2A20);
                } else {
                    s_pcb_buf[y * w + x] = col;
                }
            }
        }
    }
    lv_obj_invalidate(s_pcb_cv);
}

static void on_pcb_led(lv_event_t *e)
{
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    if (idx != 0) {
        os_toast("D2/D3/RGB need expansion LEDs");
        return;
    }
    s_pcb_on[0] = !s_pcb_on[0];
    if (g_os.cb.on_set_led) g_os.cb.on_set_led(s_pcb_on[0]);
    pcb_draw();
}

static void pcb_build(void);
static void pcb_rebuild_async(void) { pcb_build(); }

static void on_pcb_pattern(lv_event_t *e)
{
    g_os.th.pcb_pattern = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    os_defer(pcb_rebuild_async);
}

static void on_pcb_pwm(lv_event_t *e)
{
    (void)e;
    lv_obj_t *s = lv_event_get_target(e);
    g_os.th.pcb_pwm = (uint8_t)lv_slider_get_value(s);
}

static void pcb_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_PCB, "T5-AI PCB LEDs", NULL, NULL);
    s_pcb_cv = NULL;

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 200);
    lv_obj_set_pos(card, 11, 0);
    lv_obj_set_style_bg_color(card, lv_color_hex(t->c_pcb), 0);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(card, lv_color_hex(0x1F3D30), 0);
    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 16, 0);
    lv_obj_set_style_pad_all(card, 0, 0);

    lv_obj_t *cv = lv_canvas_create(card);
    if (!s_pcb_buf) s_pcb_buf = (uint16_t *)tal_psram_malloc(296 * 190 * 2);
    if (s_pcb_buf) {
        lv_canvas_set_buffer(cv, s_pcb_buf, 296, 190, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, 296, 190);
        lv_obj_set_pos(cv, 1, 5);
        lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(cv, on_pcb_led, LV_EVENT_CLICKED, (void *)(intptr_t)0);
        s_pcb_cv = cv;
    }
    lv_obj_t *silk = ui_label(card, "TUYA T5-AI REV 2.4", F_micro(), 0x6EE7B7);
    lv_obj_set_pos(silk, 12, 6);

    /* switches */
    const char *names[4] = { "D1 IO4", "D2 IO7", "D3 IO12", "RGB PWM" };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *row = lv_obj_create(body);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, 145, 40);
        lv_obj_set_pos(row, 11 + (i % 2) * 153, 208 + (i / 2) * 46);
        ui_card(row);
        lv_obj_set_style_pad_all(row, 8, 0);
        lv_obj_t *l = ui_label(row, names[i], F_micro(), t->c_ink);
        lv_obj_set_pos(l, 0, 8);
        lv_obj_t *sw = ui_switch(row, i == 0 ? s_pcb_on[0] : false, NULL);
        lv_obj_align(sw, LV_ALIGN_RIGHT_MID, 0, 0);
        lv_obj_add_event_cb(sw, on_pcb_led, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }

    /* pattern + pwm */
    lv_obj_t *card2 = lv_obj_create(body);
    lv_obj_remove_style_all(card2);
    lv_obj_set_size(card2, 298, 84);
    lv_obj_set_pos(card2, 11, 292);
    ui_card(card2);
    lv_obj_set_style_pad_all(card2, 8, 0);
    const char *pat[3] = { "Solid", "Blink", "Chase" };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = i == g_os.th.pcb_pattern ? ui_btn_jet(card2, pat[i]) : ui_btn_ghost(card2, pat[i]);
        lv_obj_set_size(b, 88, 28);
        lv_obj_set_pos(b, i * 94, 0);
        lv_obj_add_event_cb(b, on_pcb_pattern, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    lv_obj_t *pl = ui_label(card2, "PWM", F_micro(), t->c_secondary);
    lv_obj_set_pos(pl, 0, 46);
    lv_obj_t *sl = ui_slider(card2, 10, 100, g_os.th.pcb_pwm);
    lv_obj_set_size(sl, 220, 14);
    lv_obj_set_pos(sl, 36, 44);
    lv_obj_add_event_cb(sl, on_pcb_pwm, LV_EVENT_VALUE_CHANGED, NULL);
    pcb_draw();
}

/* ============================================================================
 * LIVING ROOM DIMMER
 * ========================================================================== */
static lv_obj_t *s_room_cv;
static uint16_t *s_room_buf;
static lv_obj_t *s_room_pct, *s_room_kel, *s_room_sw;

static void room_apply(void)
{
    if (g_os.cb.on_set_brightness) {
        g_os.cb.on_set_brightness(35 + (g_os.th.room_pct * 65) / 100);
    }
}

static void room_refresh(void)
{
    if (s_room_cv && s_room_buf) {
        int w = 296, h = 190;
        for (int i = 0; i < w * h; i++) s_room_buf[i] = c565b(g_os.th.c_bg);
        int split = (w * g_os.th.room_pct) / 100;
        uint32_t warm = 0xF59E0B;
        if (g_os.th.room_kelvin == 0) warm = 0xEAB308;
        else if (g_os.th.room_kelvin == 2) warm = 0x93C5FD;
        else if (g_os.th.room_kelvin == 3) warm = 0x818CF8;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                if (x < split) {
                    float f = (float)x / (float)(split > 0 ? split : 1);
                    uint32_t col = mix_color(g_os.th.c_bg, warm, (uint8_t)(18 + 62 * f));
                    s_room_buf[y * w + x] = c565b(col);
                } else if (x < split + 40 && ((x + y) % 4 != 0)) {
                    s_room_buf[y * w + x] = c565b(mix_color(g_os.th.c_bg, warm, 38));
                }
            }
        }
        for (int y = 0; y < h; y++) {
            if (split < w) s_room_buf[y * w + split] = 0xFFFF;
        }
        lv_obj_invalidate(s_room_cv);
    }
    if (s_room_pct) lv_label_set_text_fmt(s_room_pct, "%d%%", g_os.th.room_pct);
    if (s_room_kel) {
        const char *k[4] = { "2200K CANDLE", "2700K WARM", "4000K DAY", "6500K CRISP" };
        lv_label_set_text(s_room_kel, k[g_os.th.room_kelvin]);
    }
}

static void on_room_touch(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_PRESSED && code != LV_EVENT_PRESSING) return;
    lv_indev_t *indev = lv_indev_active();
    if (!indev || !s_room_cv) return;
    lv_point_t p;
    lv_indev_get_point(indev, &p);
    lv_area_t a;
    lv_obj_get_coords(s_room_cv, &a);
    int x = p.x - a.x1;
    if (x < 0) x = 0;
    if (x > 295) x = 295;
    g_os.th.room_pct = (uint8_t)((x * 100) / 295);
    room_refresh();
    room_apply();
}

static void on_room_preset(lv_event_t *e)
{
    g_os.th.room_kelvin = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    room_refresh();
    room_apply();
}

static void on_room_power(lv_event_t *e)
{
    (void)e;
    bool on = lv_obj_has_state(s_room_sw, LV_STATE_CHECKED);
    g_os.th.room_pct = on ? 68 : 0;
    room_refresh();
    room_apply();
}

static void room_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_ROOM, "Living Room", NULL, NULL);
    s_room_cv = NULL;
    s_room_pct = s_room_kel = s_room_sw = NULL;

    s_room_pct = ui_label(body, "", F_display(), t->c_ink);
    lv_obj_set_pos(s_room_pct, 12, 4);
    s_room_kel = ui_label(body, "", F_micro(), t->c_secondary);
    lv_obj_align(s_room_kel, LV_ALIGN_TOP_RIGHT, -12, 14);
    s_room_sw = ui_switch(body, true, on_room_power);
    lv_obj_align(s_room_sw, LV_ALIGN_TOP_RIGHT, -12, 34);

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 200);
    lv_obj_set_pos(card, 11, 66);
    ui_card(card);
    lv_obj_set_style_pad_all(card, 0, 0);
    lv_obj_set_style_clip_corner(card, true, 0);

    lv_obj_t *cv = lv_canvas_create(card);
    if (!s_room_buf) s_room_buf = (uint16_t *)tal_psram_malloc(296 * 190 * 2);
    if (s_room_buf) {
        lv_canvas_set_buffer(cv, s_room_buf, 296, 190, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, 296, 190);
        lv_obj_set_pos(cv, 1, 5);
        lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(cv, on_room_touch, LV_EVENT_ALL, NULL);
        s_room_cv = cv;
    }

    const char *pn[4] = { "Candle", "Warm", "Day", "Crisp" };
    for (int i = 0; i < 4; i++) {
        lv_obj_t *b = i == g_os.th.room_kelvin ? ui_btn_jet(body, pn[i]) : ui_btn_ghost(body, pn[i]);
        lv_obj_set_size(b, 68, 30);
        lv_obj_set_pos(b, 11 + i * 73, 274);
        lv_obj_add_event_cb(b, on_room_preset, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    lv_obj_t *note = ui_label(body, "Curtain maps to the real LCD backlight driver", F_micro(), t->c_muted);
    lv_obj_set_pos(note, 12, 312);
    room_refresh();
}

/* ============================================================================
 * CLIMATE (real SoC temperature)
 * ========================================================================== */
static uint16_t s_clim_target_tenths = 225;
static lv_obj_t *s_clim_big, *s_clim_state, *s_clim_soc, *s_clim_cv;
static uint16_t *s_clim_buf;

static void clim_refresh(void)
{
    int32_t soc = tkl_adc_temperature_get();
    bool soc_ok = (soc > 5 && soc < 110);
    if (s_clim_big) lv_label_set_text_fmt(s_clim_big, "%d.%d°", s_clim_target_tenths / 10, s_clim_target_tenths % 10);
    if (s_clim_soc) {
        if (soc_ok) lv_label_set_text_fmt(s_clim_soc, "SoC %d°C • TARGET %.1f°", (int)soc, (double)s_clim_target_tenths / 10.0);
        else lv_label_set_text_fmt(s_clim_soc, "SoC n/a • TARGET %.1f°", (double)s_clim_target_tenths / 10.0);
    }
    if (s_clim_state) lv_label_set_text(s_clim_state, "NO ROOM SENSOR • TARGET DIAL");
}

static void on_clim_adj(lv_event_t *e)
{
    int d = (int)(intptr_t)lv_event_get_user_data(e);
    int v = (int)s_clim_target_tenths + d;
    if (v < 150) v = 150;
    if (v > 300) v = 300;
    s_clim_target_tenths = (uint16_t)v;
    clim_refresh();
}

static void clim_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_CLIMATE, "Climate", NULL, NULL);
    s_clim_cv = NULL;

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 356);
    lv_obj_set_pos(card, 11, 0);
    ui_card(card);
    lv_obj_set_style_pad_all(card, 0, 0);
    lv_obj_set_style_clip_corner(card, true, 0);

    lv_obj_t *cv = lv_canvas_create(card);
    if (!s_clim_buf) s_clim_buf = (uint16_t *)tal_psram_malloc(296 * 170 * 2);
    if (s_clim_buf) {
        lv_canvas_set_buffer(cv, s_clim_buf, 296, 170, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, 296, 170);
        lv_obj_set_pos(cv, 1, 1);
        s_clim_cv = cv;
        for (int i = 0; i < 296 * 170; i++) s_clim_buf[i] = c565b(t->c_surface);
        for (int y = 0; y < 170; y += 5) {
            for (int x = 0; x < 296; x += 5) {
                float dx = (float)x / 296.0f - 0.5f;
                float dy = (float)y / 170.0f - 0.5f;
                float d = sqrtf(dx * dx + dy * dy * 0.6f);
                float heat = 1.0f - d * 1.5f;
                if (heat < 0.12f) continue;
                int b = ((x / 5) + (y / 5) * 4) & 15;
                if ((float)b / 16.0f > heat) continue;
                uint32_t col = (heat > 0.72f) ? t->c_coral : (heat > 0.42f ? t->c_peri : t->c_accent_soft);
                for (int yy = 0; yy < 4; yy++)
                    for (int xx = 0; xx < 4; xx++)
                        s_clim_buf[(y + yy) * 296 + x + xx] = c565b(col);
            }
        }
        lv_obj_invalidate(cv);
    }

    s_clim_soc = ui_label(card, "--", F_micro(), t->c_secondary);
    lv_obj_set_pos(s_clim_soc, 14, 182);

    s_clim_big = ui_label(card, "22.5°", F_hero(), t->c_ink);
    lv_obj_align(s_clim_big, LV_ALIGN_TOP_MID, 0, 206);

    s_clim_state = ui_label(card, "", F_micro(), t->c_accent);
    lv_obj_align(s_clim_state, LV_ALIGN_TOP_MID, 0, 268);

    lv_obj_t *minus = ui_btn_ghost(card, "-");
    lv_obj_set_size(minus, 52, 52);
    lv_obj_set_style_radius(minus, 26, 0);
    lv_obj_align(minus, LV_ALIGN_TOP_MID, -40, 292);
    lv_obj_add_event_cb(minus, on_clim_adj, LV_EVENT_CLICKED, (void *)(intptr_t)-5);

    lv_obj_t *plus = ui_btn_jet(card, "+");
    lv_obj_set_size(plus, 52, 52);
    lv_obj_set_style_radius(plus, 26, 0);
    lv_obj_align(plus, LV_ALIGN_TOP_MID, 40, 292);
    lv_obj_add_event_cb(plus, on_clim_adj, LV_EVENT_CLICKED, (void *)(intptr_t)5);
    clim_refresh();
}

/* ============================================================================
 * ENERGY (no meter — real system load)
 * ========================================================================== */
static lv_obj_t *s_en_cv;
static uint16_t *s_en_buf;
static uint16_t  s_en_phase = 0;
static lv_obj_t *s_en_val;

static void en_refresh(void)
{
    if (s_en_val) lv_label_set_text_fmt(s_en_val, "%u.%u MB",
        (unsigned)(tal_psram_get_free_heap_size() / 1048576),
        (unsigned)((tal_psram_get_free_heap_size() % 1048576) / 104858));
    if (!s_en_cv || !s_en_buf) return;
    int w = 296, h = 232;
    for (int i = 0; i < w * h; i++) s_en_buf[i] = c565b(g_os.th.c_bg);
    float cx = w / 2.0f, cy = h / 2.0f, rad = 96.0f;
    for (int y = 0; y < h; y += 6) {
        for (int x = 0; x < w; x += 6) {
            float nx = (x - cx) / rad, ny = (y - cy) / rad;
            float r2 = nx * nx + ny * ny;
            if (r2 > 1.0f) continue;
            float nz = sqrtf(1.0f - r2);
            float heat = (0.5f + 0.5f * sinf((float)s_en_phase * 0.04f + nx * 3.0f));
            heat *= 0.4f + 0.6f * nz;
            uint32_t col = heat > 0.75f ? 0xF59E0B : (heat > 0.5f ? g_os.th.c_coral : g_os.th.c_accent);
            for (int yy = 0; yy < 5; yy++)
                for (int xx = 0; xx < 5; xx++)
                    s_en_buf[(y + yy) * w + x + xx] = c565b(col);
        }
    }
    lv_obj_invalidate(s_en_cv);
}

static void on_en_sync(lv_event_t *e)
{
    (void)e;
    en_refresh();
    os_toast("System load refreshed");
}

static void energy_build(void)
{
    os_theme_t *t = &g_os.th;
    lv_obj_t *body = app_shell(TUYA_OS_APP_ENERGY, "Home Energy", NULL, NULL);
    s_en_cv = NULL;

    lv_obj_t *card = lv_obj_create(body);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, 298, 330);
    lv_obj_set_pos(card, 11, 0);
    ui_card(card);
    lv_obj_set_style_pad_all(card, 0, 0);
    lv_obj_set_style_clip_corner(card, true, 0);

    lv_obj_t *cv = lv_canvas_create(card);
    if (!s_en_buf) s_en_buf = (uint16_t *)tal_psram_malloc(296 * 232 * 2);
    if (s_en_buf) {
        lv_canvas_set_buffer(cv, s_en_buf, 296, 232, LV_COLOR_FORMAT_RGB565);
        lv_obj_set_size(cv, 296, 232);
        lv_obj_set_pos(cv, 1, 2);
        s_en_cv = cv;
        en_refresh();
    }
    s_en_val = ui_label(card, "-- MB", F_display(), t->c_ink);
    lv_obj_set_pos(s_en_val, 14, 240);
    lv_obj_t *sub = ui_label(card, "PSRAM FREE • LIVE SYSTEM LOAD", F_micro(), t->c_secondary);
    lv_obj_set_pos(sub, 14, 288);

    lv_obj_t *sync = ui_btn_ghost(body, "Refresh system load");
    lv_obj_set_size(sync, 180, 30);
    lv_obj_set_pos(sync, 11, 340);
    lv_obj_add_event_cb(sync, on_en_sync, LV_EVENT_CLICKED, NULL);
    lv_obj_t *note = ui_label(body, "No energy meter on this board - showing live memory load.", F_micro(), t->c_muted);
    lv_obj_set_pos(note, 12, 374);
}

/* ============================================================================
 * build / tick / enter / sync
 * ========================================================================== */
void apps_build_b(void)
{
    ai_build();
    calc_build();
    notes_build();
    news_build();
    pcb_build();
    room_build();
    clim_build();
    energy_build();
}

void apps_tick_b(void)
{
    if (g_os.active == TUYA_OS_APP_CLIMATE) {
        clim_refresh();
    }
}

void apps_anim_b(void)
{
    if (g_os.active == TUYA_OS_APP_AI && s_ai_cv) {
        s_ai_phase++;
        ai_draw();
    }
    if (g_os.active == TUYA_OS_APP_PCB && s_pcb_cv) {
        s_pcb_phase++;
        if (g_os.th.pcb_pattern == 1 && (s_pcb_phase % 20) == 0) {
            s_pcb_on[0] = !s_pcb_on[0];
            if (g_os.cb.on_set_led) g_os.cb.on_set_led(s_pcb_on[0]);
            pcb_draw();
        }
    }
    if (g_os.active == TUYA_OS_APP_ENERGY && s_en_cv) {
        if ((s_en_phase % 6) == 0) en_refresh();
        s_en_phase++;
    }
}

void apps_enter_b(tuya_os_app_id_t id)
{
    (void)id;
}

void apps_sync_b(void)
{
    if (s_ai_cv && s_ai_badge) {
        lv_label_set_text(s_ai_badge, g_os.ai_state[0] ? g_os.ai_state : "STANDBY");
    }
    if (g_os.active == TUYA_OS_APP_NEWS && g_os.news_cnt > 0) {
        /* keep reader/list in sync when new headlines land */
    }
}
