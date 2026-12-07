/**
 * @file tuya_os_display.c
 * @brief Native LVGL Touch Wi-Fi/Bridge Setup UI + Double-Buffered JPEG Streamer
 */

#include <stdio.h>
#include <string.h>

#include "lvgl.h"
#include "lv_vendor.h"
#include "tal_api.h"
#include "tal_image.h"
#include "tdl_display_manage.h"

#include "tuya_os_display.h"
#include "tuya_os_ws.h"

#define STREAM_FB_BYTES (TUYA_OS_DISP_WIDTH * TUYA_OS_DISP_HEIGHT * 2)
#define MAX_UI_APS      8

static uint8_t         *sg_fb[2]         = {NULL, NULL};
static uint8_t          sg_front_idx     = 0;
static lv_image_dsc_t   sg_img_dsc;
static lv_obj_t        *sg_stream_img    = NULL;
static lv_obj_t        *sg_lbl_wifi      = NULL;
static lv_obj_t        *sg_lbl_ws        = NULL;
static lv_obj_t        *sg_lbl_ai        = NULL;
static lv_obj_t        *sg_ta_ssid       = NULL;
static lv_obj_t        *sg_ta_pass       = NULL;
static lv_obj_t        *sg_ta_bridge     = NULL;
static lv_obj_t        *sg_ap_container  = NULL;
static lv_obj_t        *sg_kb            = NULL;
static bool             sg_stream_active = false;
static tuya_os_ui_cb_t  sg_ui_cb         = {0};

static SYS_TICK_T       sg_last_move_ms  = 0;
static int32_t          sg_last_x        = -1;
static int32_t          sg_last_y        = -1;

static void __stream_touch_cb(lv_event_t *e)
{
    lv_event_code_t code  = lv_event_get_code(e);
    lv_indev_t     *indev = lv_indev_active();
    lv_point_t      pt    = {0, 0};

    if (indev != NULL) {
        lv_indev_get_point(indev, &pt);
    }

    if (code == LV_EVENT_PRESSED) {
        sg_last_x       = pt.x;
        sg_last_y       = pt.y;
        sg_last_move_ms = tal_system_get_millisecond();
        tuya_os_ws_send_touch("touch_start", pt.x, pt.y);
    } else if (code == LV_EVENT_PRESSING) {
        SYS_TICK_T now = tal_system_get_millisecond();
        int32_t    dx  = pt.x - sg_last_x;
        int32_t    dy  = pt.y - sg_last_y;
        if ((dx * dx + dy * dy >= 9) && (now - sg_last_move_ms >= 30)) {
            sg_last_x       = pt.x;
            sg_last_y       = pt.y;
            sg_last_move_ms = now;
            tuya_os_ws_send_touch("touch_move", pt.x, pt.y);
        }
    } else if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
        tuya_os_ws_send_touch("touch_end", pt.x, pt.y);
    }
}

static void __ta_focus_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t       *ta   = lv_event_get_target(e);

    if (code == LV_EVENT_FOCUSED || code == LV_EVENT_CLICKED) {
        lv_keyboard_set_textarea(sg_kb, ta);
        lv_obj_clear_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    }
}

static void __kb_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL) {
        lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    }
}

static void __btn_scan_cb(lv_event_t *e)
{
    (void)e;
    lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    if (sg_lbl_wifi) {
        lv_label_set_text(sg_lbl_wifi, "Wi-Fi: Scanning...");
    }
    if (sg_ui_cb.on_wifi_scan) {
        sg_ui_cb.on_wifi_scan();
    }
}

static void __btn_wifi_conn_cb(lv_event_t *e)
{
    (void)e;
    lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    const char *ssid = lv_textarea_get_text(sg_ta_ssid);
    const char *pass = lv_textarea_get_text(sg_ta_pass);
    if (sg_ui_cb.on_wifi_connect && ssid && ssid[0]) {
        lv_label_set_text_fmt(sg_lbl_wifi, "Wi-Fi: Joining %s...", ssid);
        sg_ui_cb.on_wifi_connect(ssid, pass ? pass : "");
    }
}

static void __btn_bridge_save_cb(lv_event_t *e)
{
    (void)e;
    lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    const char *url = lv_textarea_get_text(sg_ta_bridge);
    if (sg_ui_cb.on_bridge_set && url && url[0]) {
        lv_label_set_text_fmt(sg_lbl_ws, "Bridge: %s", url);
        sg_ui_cb.on_bridge_set(url);
    }
}

static void __ap_chip_click_cb(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_target(e);
    const char *ssid = (const char *)lv_obj_get_user_data(btn);
    if (ssid && sg_ta_ssid && sg_ta_pass) {
        lv_textarea_set_text(sg_ta_ssid, ssid);
        lv_textarea_set_text(sg_ta_pass, "");
        lv_keyboard_set_textarea(sg_kb, sg_ta_pass);
        lv_obj_clear_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    }
}

static lv_obj_t *__make_btn(lv_obj_t *parent, const char *txt, uint32_t bg_hex, lv_event_cb_t cb)
{
    lv_obj_t *btn = lv_button_create(parent);
    lv_obj_set_style_bg_color(btn, lv_color_hex(bg_hex), 0);
    lv_obj_set_style_radius(btn, 10, 0);
    lv_obj_set_style_pad_hor(btn, 10, 0);
    lv_obj_set_style_pad_ver(btn, 6, 0);
    lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *lbl = lv_label_create(btn);
    lv_label_set_text(lbl, txt);
    lv_obj_set_style_text_color(lbl, lv_color_hex(0xffffff), 0);
    lv_obj_center(lbl);
    return btn;
}

static void __create_status_ui(void)
{
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x07090e), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);

    /* Scrollable setup container */
    lv_obj_t *panel = lv_obj_create(scr);
    lv_obj_set_size(panel, 304, 464);
    lv_obj_center(panel);
    lv_obj_set_style_bg_color(panel, lv_color_hex(0x111520), 0);
    lv_obj_set_style_border_color(panel, lv_color_hex(0x2563eb), 0);
    lv_obj_set_style_border_width(panel, 1, 0);
    lv_obj_set_style_radius(panel, 16, 0);
    lv_obj_set_style_pad_all(panel, 10, 0);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(panel, 6, 0);

    lv_obj_t *hdr = lv_obj_create(panel);
    lv_obj_set_size(hdr, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(hdr, 0, 0);
    lv_obj_set_style_border_width(hdr, 0, 0);
    lv_obj_set_style_pad_all(hdr, 0, 0);
    lv_obj_set_flex_flow(hdr, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(hdr, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *title = lv_label_create(hdr);
    lv_label_set_text(title, "TUYA OS SETUP");
    lv_obj_set_style_text_color(title, lv_color_hex(0xf8fafc), 0);
    __make_btn(hdr, "Scan Wi-Fi", 0x2563eb, __btn_scan_cb);

    sg_lbl_wifi = lv_label_create(panel);
    lv_obj_set_width(sg_lbl_wifi, LV_PCT(100));
    lv_label_set_text(sg_lbl_wifi, "Wi-Fi: Not connected");
    lv_obj_set_style_text_color(sg_lbl_wifi, lv_color_hex(0xfbbf24), 0);

    sg_lbl_ws = lv_label_create(panel);
    lv_obj_set_width(sg_lbl_ws, LV_PCT(100));
    lv_label_set_long_mode(sg_lbl_ws, LV_LABEL_LONG_DOT);
    lv_label_set_text(sg_lbl_ws, "Bridge: Waiting");
    lv_obj_set_style_text_color(sg_lbl_ws, lv_color_hex(0x93c5fd), 0);

    sg_lbl_ai = lv_label_create(panel);
    lv_obj_set_width(sg_lbl_ai, LV_PCT(100));
    lv_label_set_text(sg_lbl_ai, "Tuya AI: STANDBY");
    lv_obj_set_style_text_color(sg_lbl_ai, lv_color_hex(0x34d399), 0);

    /* Scanned SSID buttons container */
    sg_ap_container = lv_obj_create(panel);
    lv_obj_set_size(sg_ap_container, LV_PCT(100), 86);
    lv_obj_set_style_bg_color(sg_ap_container, lv_color_hex(0x0b0e17), 0);
    lv_obj_set_style_border_color(sg_ap_container, lv_color_hex(0x273043), 0);
    lv_obj_set_style_border_width(sg_ap_container, 1, 0);
    lv_obj_set_style_radius(sg_ap_container, 10, 0);
    lv_obj_set_style_pad_all(sg_ap_container, 6, 0);
    lv_obj_set_flex_flow(sg_ap_container, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_gap(sg_ap_container, 5, 0);

    lv_obj_t *ap_hint = lv_label_create(sg_ap_container);
    lv_label_set_text(ap_hint, "Tap 'Scan Wi-Fi' to list SSIDs");
    lv_obj_set_style_text_color(ap_hint, lv_color_hex(0x64748b), 0);

    sg_ta_ssid = lv_textarea_create(panel);
    lv_obj_set_size(sg_ta_ssid, LV_PCT(100), 36);
    lv_textarea_set_one_line(sg_ta_ssid, true);
    lv_textarea_set_placeholder_text(sg_ta_ssid, "2.4GHz Wi-Fi SSID");
    lv_obj_add_event_cb(sg_ta_ssid, __ta_focus_cb, LV_EVENT_ALL, NULL);

    lv_obj_t *pw_row = lv_obj_create(panel);
    lv_obj_set_size(pw_row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(pw_row, 0, 0);
    lv_obj_set_style_border_width(pw_row, 0, 0);
    lv_obj_set_style_pad_all(pw_row, 0, 0);
    lv_obj_set_flex_flow(pw_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(pw_row, 6, 0);

    sg_ta_pass = lv_textarea_create(pw_row);
    lv_obj_set_height(sg_ta_pass, 36);
    lv_obj_set_flex_grow(sg_ta_pass, 1);
    lv_textarea_set_one_line(sg_ta_pass, true);
    lv_textarea_set_password_mode(sg_ta_pass, true);
    lv_textarea_set_placeholder_text(sg_ta_pass, "Password");
    lv_obj_add_event_cb(sg_ta_pass, __ta_focus_cb, LV_EVENT_ALL, NULL);
    __make_btn(pw_row, "Join", 0x16a34a, __btn_wifi_conn_cb);

    lv_obj_t *br_row = lv_obj_create(panel);
    lv_obj_set_size(br_row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(br_row, 0, 0);
    lv_obj_set_style_border_width(br_row, 0, 0);
    lv_obj_set_style_pad_all(br_row, 0, 0);
    lv_obj_set_flex_flow(br_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(br_row, 6, 0);

    sg_ta_bridge = lv_textarea_create(br_row);
    lv_obj_set_height(sg_ta_bridge, 36);
    lv_obj_set_flex_grow(sg_ta_bridge, 1);
    lv_textarea_set_one_line(sg_ta_bridge, true);
    lv_textarea_set_placeholder_text(sg_ta_bridge, "ws:// or wss://bridge/ws");
    lv_obj_add_event_cb(sg_ta_bridge, __ta_focus_cb, LV_EVENT_ALL, NULL);
    __make_btn(br_row, "Set", 0x6366f1, __btn_bridge_save_cb);

    /* On-screen Touch Keyboard (hidden until a field is tapped) */
    sg_kb = lv_keyboard_create(scr);
    lv_obj_set_size(sg_kb, TUYA_OS_DISP_WIDTH, 185);
    lv_obj_align(sg_kb, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(sg_kb, __kb_event_cb, LV_EVENT_ALL, NULL);

    /* Full-screen stream image overlay */
    sg_stream_img = lv_image_create(scr);
    lv_obj_set_size(sg_stream_img, TUYA_OS_DISP_WIDTH, TUYA_OS_DISP_HEIGHT);
    lv_obj_set_pos(sg_stream_img, 0, 0);
    lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(sg_stream_img, __stream_touch_cb, LV_EVENT_ALL, NULL);
}

OPERATE_RET tuya_os_display_init(const tuya_os_ui_cb_t *cb)
{
    if (cb) {
        sg_ui_cb = *cb;
    }

    sg_fb[0] = (uint8_t *)tal_psram_malloc(STREAM_FB_BYTES);
    sg_fb[1] = (uint8_t *)tal_psram_malloc(STREAM_FB_BYTES);
    if (sg_fb[0] == NULL || sg_fb[1] == NULL) {
        PR_ERR("tuya_os_display: PSRAM alloc failed");
        return OPRT_MALLOC_FAILED;
    }
    memset(sg_fb[0], 0, STREAM_FB_BYTES);
    memset(sg_fb[1], 0, STREAM_FB_BYTES);

    lv_vendor_init(DISPLAY_NAME);
    lv_vendor_disp_lock();
    __create_status_ui();
    lv_vendor_disp_unlock();
    lv_vendor_start(5, 1024 * 8);

    PR_NOTICE("tuya_os_display initialized (%dx%d)", TUYA_OS_DISP_WIDTH, TUYA_OS_DISP_HEIGHT);
    return OPRT_OK;
}

OPERATE_RET tuya_os_display_push_jpeg(const uint8_t *jpeg_data, uint32_t jpeg_len)
{
    if (jpeg_data == NULL || jpeg_len < 4 || sg_fb[0] == NULL || sg_fb[1] == NULL) {
        return OPRT_INVALID_PARM;
    }

    TAL_IMAGE_JPEG_INFO_T info = {0};
    OPERATE_RET           rt   = tal_image_jpeg_get_info(jpeg_data, jpeg_len, &info);
    if (rt != OPRT_OK || info.width == 0 || info.height == 0 ||
        info.width > TUYA_OS_DISP_WIDTH || info.height > TUYA_OS_DISP_HEIGHT) {
        return OPRT_COM_ERROR;
    }

    uint8_t                 back_idx = (uint8_t)(sg_front_idx ^ 1u);
    TAL_IMAGE_JPEG_OUTPUT_T out      = {
        .out_buf      = sg_fb[back_idx],
        .out_buf_size = STREAM_FB_BYTES,
        .out_width    = info.width,
        .out_height   = info.height,
    };

    rt = tal_image_jpeg_decode_rgb565(jpeg_data, jpeg_len, &out);
    if (rt != OPRT_OK) {
        return rt;
    }

    lv_vendor_disp_lock();
    sg_front_idx = back_idx;
    memset(&sg_img_dsc, 0, sizeof(sg_img_dsc));
    sg_img_dsc.header.cf = LV_COLOR_FORMAT_RGB565;
    sg_img_dsc.header.w  = info.width;
    sg_img_dsc.header.h  = info.height;
    sg_img_dsc.data      = sg_fb[sg_front_idx];
    sg_img_dsc.data_size = (uint32_t)info.width * info.height * 2u;

    lv_image_set_src(sg_stream_img, &sg_img_dsc);
    if (!sg_stream_active) {
        sg_stream_active = true;
        lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
    }
    lv_obj_invalidate(sg_stream_img);
    lv_vendor_disp_unlock();

    return OPRT_OK;
}

void tuya_os_display_set_stream_active(bool active)
{
    lv_vendor_disp_lock();
    sg_stream_active = active;
    if (sg_stream_img != NULL) {
        if (active) {
            lv_obj_clear_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
        }
    }
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_status(const char *wifi_ip, const char *bridge_url,
                                const char *ws_state, const char *ai_state)
{
    lv_vendor_disp_lock();
    if (sg_lbl_wifi && wifi_ip) {
        lv_label_set_text_fmt(sg_lbl_wifi, "Wi-Fi: %s", wifi_ip);
    }
    if (sg_lbl_ws && (bridge_url || ws_state)) {
        lv_label_set_text_fmt(sg_lbl_ws, "Bridge: %s %s",
                              ws_state ? ws_state : "",
                              bridge_url ? bridge_url : "");
    }
    if (sg_lbl_ai && ai_state) {
        lv_label_set_text_fmt(sg_lbl_ai, "Tuya AI: %s", ai_state);
    }
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_bridge_input(const char *url)
{
    if (!url) {
        return;
    }
    lv_vendor_disp_lock();
    if (sg_ta_bridge) {
        lv_textarea_set_text(sg_ta_bridge, url);
    }
    lv_vendor_disp_unlock();
}

static char sg_ap_ssid_store[MAX_UI_APS][34];

void tuya_os_display_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count)
{
    lv_vendor_disp_lock();
    if (sg_ap_container == NULL) {
        lv_vendor_disp_unlock();
        return;
    }
    lv_obj_clean(sg_ap_container);

    uint32_t limit = (count > MAX_UI_APS) ? MAX_UI_APS : count;
    if (limit == 0) {
        lv_obj_t *lbl = lv_label_create(sg_ap_container);
        lv_label_set_text(lbl, "No Wi-Fi APs found");
        lv_obj_set_style_text_color(lbl, lv_color_hex(0x94a3b8), 0);
        lv_vendor_disp_unlock();
        return;
    }

    for (uint32_t i = 0; i < limit; i++) {
        if (!ssids[i] || !ssids[i][0]) {
            continue;
        }
        snprintf(sg_ap_ssid_store[i], sizeof(sg_ap_ssid_store[i]), "%s", ssids[i]);
        char label[48];
        snprintf(label, sizeof(label), "%s (%d)", ssids[i], (int)rssis[i]);

        lv_obj_t *btn = lv_button_create(sg_ap_container);
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x1e293b), 0);
        lv_obj_set_style_radius(btn, 8, 0);
        lv_obj_set_style_pad_hor(btn, 8, 0);
        lv_obj_set_style_pad_ver(btn, 4, 0);
        lv_obj_set_user_data(btn, sg_ap_ssid_store[i]);
        lv_obj_add_event_cb(btn, __ap_chip_click_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t *lbl = lv_label_create(btn);
        lv_label_set_text(lbl, label);
        lv_obj_set_style_text_color(lbl, lv_color_hex(0xe2e8f0), 0);
    }
    lv_vendor_disp_unlock();
}

OPERATE_RET tuya_os_display_set_brightness(uint8_t percent)
{
    TDL_DISP_HANDLE_T hdl = tdl_disp_find_dev(DISPLAY_NAME);
    if (hdl == NULL) {
        return OPRT_NOT_FOUND;
    }
    if (percent > 100) {
        percent = 100;
    }
    return tdl_disp_set_brightness(hdl, percent);
}
