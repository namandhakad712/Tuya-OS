/**
 * @file tuya_os_display.c
 * @brief Native LVGL Touch Wi-Fi/Bridge Setup UI + Double-Buffered JPEG Streamer
 */

#include <stdio.h>
#include <string.h>

#include "lvgl.h"
#include "lv_vendor.h"
#include "tal_api.h"
#include "tal_dma2d.h"
#include "tal_image.h"
#include "tdl_display_manage.h"

#include "tuya_os_display.h"
#include "tuya_home_os.h"

/* capture build: dump every screen over UART once at boot */
#define UI_DUMP_SHOTS 1
void tuya_shot_dump_all(void);
#include "tuya_os_ws.h"

#define STREAM_FB_BYTES     (TUYA_OS_DISP_WIDTH * TUYA_OS_DISP_HEIGHT * 2)
#define MAX_STAGE_FRAME     (340 * 1024)
#define MAX_UI_APS          8

static TDL_DISP_HANDLE_T      sg_disp_hdl      = NULL;
static TDL_DISP_FRAME_BUFF_T *sg_disp_fb[2]    = {NULL, NULL};
static uint8_t                sg_front_idx     = 0;
static uint8_t               *sg_tile_buf      = NULL;
static uint8_t               *sg_rx_stage      = NULL;
static uint32_t               sg_rx_stage_len  = 0;
static bool                   sg_rx_pending    = false;
static uint8_t               *sg_dec_work      = NULL;
static TAL_DMA2D_HANDLE_T     sg_dma2d         = NULL;

static MUTEX_HANDLE           sg_stage_mutex   = NULL;
static SEM_HANDLE             sg_dec_sem       = NULL;
static THREAD_HANDLE          sg_dec_thread    = NULL;

static uint32_t               sg_stat_rx_cnt   = 0;
static uint32_t               sg_stat_dec_cnt  = 0;
static uint32_t               sg_stat_drops    = 0;
static SYS_TICK_T             sg_stat_tick_ms  = 0;
static uint16_t               sg_stat_rx_fps   = 0;
static uint16_t               sg_stat_dec_fps  = 0;
static uint16_t               sg_stat_dec_ms   = 0;
static uint32_t               sg_stat_fbytes   = 0;
static bool                   sg_stat_hw_used  = false;

static lv_obj_t              *sg_panel         = NULL;
static lv_obj_t              *sg_stream_img    = NULL;
static lv_obj_t              *sg_lbl_wifi      = NULL;
static lv_obj_t              *sg_lbl_ws        = NULL;
static lv_obj_t              *sg_lbl_ai        = NULL;
static lv_obj_t              *sg_ta_ssid       = NULL;
static lv_obj_t              *sg_ta_pass       = NULL;
static lv_obj_t              *sg_ta_bridge     = NULL;
static lv_obj_t              *sg_ap_container  = NULL;
static lv_obj_t              *sg_kb            = NULL;
static volatile bool          sg_stream_active = false;
static volatile bool          sg_browser_mode  = false;
static tuya_os_ui_cb_t        sg_ui_cb         = {0};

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
        if ((dx * dx + dy * dy >= 4) && (now - sg_last_move_ms >= 20)) {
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
    sg_panel = lv_obj_create(scr);
    lv_obj_t *panel = sg_panel;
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

    /* Transparent full-screen touch capture overlay during direct LCD streaming */
    sg_stream_img = lv_obj_create(scr);
    lv_obj_set_size(sg_stream_img, TUYA_OS_DISP_WIDTH, TUYA_OS_DISP_HEIGHT);
    lv_obj_set_pos(sg_stream_img, 0, 0);
    lv_obj_set_style_bg_opa(sg_stream_img, 0, 0);
    lv_obj_set_style_border_width(sg_stream_img, 0, 0);
    lv_obj_set_style_pad_all(sg_stream_img, 0, 0);
    lv_obj_clear_flag(sg_stream_img, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(sg_stream_img, __stream_touch_cb, LV_EVENT_ALL, NULL);
}

static void __copy_fb_fast(uint8_t *dst_buf, uint8_t *src_buf)
{
    if (sg_dma2d != NULL) {
        TKL_DMA2D_FRAME_INFO_T src = {
            .type      = TUYA_FRAME_FMT_RGB565,
            .pbuf      = src_buf,
            .width     = TUYA_OS_DISP_WIDTH,
            .height    = TUYA_OS_DISP_HEIGHT,
            .axis      = {0, 0},
            .width_cp  = 0,
            .height_cp = 0,
        };
        TKL_DMA2D_FRAME_INFO_T dst = {
            .type      = TUYA_FRAME_FMT_RGB565,
            .pbuf      = dst_buf,
            .width     = TUYA_OS_DISP_WIDTH,
            .height    = TUYA_OS_DISP_HEIGHT,
            .axis      = {0, 0},
            .width_cp  = 0,
            .height_cp = 0,
        };
        if (tal_dma2d_memcpy(sg_dma2d, &src, &dst) == OPRT_OK &&
            tal_dma2d_wait_finish(sg_dma2d, 100) == OPRT_OK) {
            return;
        }
    }
    memcpy(dst_buf, src_buf, STREAM_FB_BYTES);
}

static bool __decode_rle_rect(const uint8_t *src, uint32_t src_len,
                              uint16_t rx, uint16_t ry, uint16_t rw, uint16_t rh,
                              uint8_t *dst_fb)
{
    if (rw == 0 || rh == 0 ||
        (uint32_t)rx + rw > TUYA_OS_DISP_WIDTH ||
        (uint32_t)ry + rh > TUYA_OS_DISP_HEIGHT) {
        return false;
    }

    uint32_t pos     = 0;
    uint32_t total   = (uint32_t)rw * (uint32_t)rh;
    uint32_t written = 0;
    uint16_t col     = 0;
    uint16_t row     = ry;
    uint16_t *fb16   = (uint16_t *)dst_fb;

    while (written < total && pos < src_len) {
        uint8_t  tag   = src[pos++];
        uint32_t count = (uint32_t)(tag & 0x7Fu) + 1u;
        if (written + count > total) {
            count = total - written;
        }

        if (tag & 0x80u) {
            if (pos + 2u > src_len) {
                return false;
            }
            uint16_t px = (uint16_t)src[pos] | ((uint16_t)src[pos + 1] << 8);
            pos += 2u;

            if (rx == 0 && rw == TUYA_OS_DISP_WIDTH) {
                uint16_t *p = fb16 + (uint32_t)ry * TUYA_OS_DISP_WIDTH + written;
                for (uint32_t k = 0; k < count; k++) {
                    p[k] = px;
                }
            } else {
                uint32_t rem = count;
                while (rem > 0) {
                    uint32_t span = rw - col;
                    if (span > rem) {
                        span = rem;
                    }
                    uint16_t *p = fb16 + (uint32_t)row * TUYA_OS_DISP_WIDTH + rx + col;
                    for (uint32_t k = 0; k < span; k++) {
                        p[k] = px;
                    }
                    col += (uint16_t)span;
                    rem -= span;
                    if (col >= rw) {
                        col = 0;
                        row++;
                    }
                }
            }
        } else {
            uint32_t bytes_need = count * 2u;
            if (pos + bytes_need > src_len) {
                return false;
            }
            const uint8_t *lit = src + pos;
            pos += bytes_need;

            if (rx == 0 && rw == TUYA_OS_DISP_WIDTH) {
                memcpy((uint8_t *)(fb16 + (uint32_t)ry * TUYA_OS_DISP_WIDTH + written), lit, bytes_need);
            } else {
                uint32_t rem = count;
                while (rem > 0) {
                    uint32_t span = rw - col;
                    if (span > rem) {
                        span = rem;
                    }
                    memcpy((uint8_t *)(fb16 + (uint32_t)row * TUYA_OS_DISP_WIDTH + rx + col), lit, span * 2u);
                    lit += span * 2u;
                    col += (uint16_t)span;
                    rem -= span;
                    if (col >= rw) {
                        col = 0;
                        row++;
                    }
                }
            }
        }
        written += count;
    }

    return (written == total);
}

static bool __decode_frame_to_fb(const uint8_t *pkt, uint32_t pkt_len,
                                 TDL_DISP_FRAME_BUFF_T *fb, uint8_t *front_buf, bool *fast_path)
{
    if (fast_path) {
        *fast_path = false;
    }
    if (!pkt || pkt_len < 4 || !fb || !fb->frame) {
        return false;
    }

    uint8_t op = pkt[0];

    /* 0x04: Lossless RLE RGB565 [0x04, xL, xH, yL, yH, wL, wH, hL, hH, ...rle] */
    if (op == 0x04u && pkt_len > 9u) {
        uint16_t rx = (uint16_t)pkt[1] | ((uint16_t)pkt[2] << 8);
        uint16_t ry = (uint16_t)pkt[3] | ((uint16_t)pkt[4] << 8);
        uint16_t rw = (uint16_t)pkt[5] | ((uint16_t)pkt[6] << 8);
        uint16_t rh = (uint16_t)pkt[7] | ((uint16_t)pkt[8] << 8);
        if (rx != 0 || ry != 0 || rw != TUYA_OS_DISP_WIDTH || rh != TUYA_OS_DISP_HEIGHT) {
            if (front_buf) {
                __copy_fb_fast(fb->frame, front_buf);
            }
        }
        if (__decode_rle_rect(pkt + 9, pkt_len - 9u, rx, ry, rw, rh, fb->frame)) {
            if (fast_path) {
                *fast_path = true;
            }
            return true;
        }
        return false;
    }

    /* 0x02: Dirty-Rect JPEG [0x02, xL, xH, yL, yH, ...jpeg] */
    if (op == 0x02u && pkt_len > 7u && sg_tile_buf != NULL) {
        uint16_t       rx        = (uint16_t)pkt[1] | ((uint16_t)pkt[2] << 8);
        uint16_t       ry        = (uint16_t)pkt[3] | ((uint16_t)pkt[4] << 8);
        const uint8_t *jpeg_data = pkt + 5;
        uint32_t       jpeg_len  = pkt_len - 5u;

        TAL_IMAGE_JPEG_INFO_T info = {0};
        if (tal_image_jpeg_get_info(jpeg_data, jpeg_len, &info) != OPRT_OK ||
            info.width == 0 || info.height == 0 ||
            (uint32_t)rx + info.width > TUYA_OS_DISP_WIDTH ||
            (uint32_t)ry + info.height > TUYA_OS_DISP_HEIGHT) {
            return false;
        }

        TAL_IMAGE_JPEG_OUTPUT_T out = {
            .out_buf      = sg_tile_buf,
            .out_buf_size = STREAM_FB_BYTES,
            .out_width    = info.width,
            .out_height   = info.height,
        };
        if (tal_image_jpeg_decode_rgb565(jpeg_data, jpeg_len, &out) != OPRT_OK) {
            return false;
        }

        if (front_buf) {
            __copy_fb_fast(fb->frame, front_buf);
        }
        uint32_t row_bytes = (uint32_t)info.width * 2u;
        for (uint16_t r = 0; r < info.height; r++) {
            uint8_t       *dst_row = fb->frame + (((uint32_t)(ry + r) * TUYA_OS_DISP_WIDTH) + rx) * 2u;
            const uint8_t *src_row = sg_tile_buf + ((uint32_t)r * row_bytes);
            memcpy(dst_row, src_row, row_bytes);
        }
        return true;
    }

    /* 0x01 or raw JPEG (FF D8) */
    const uint8_t *jpeg_data = (op == 0x01u) ? (pkt + 1) : pkt;
    uint32_t       jpeg_len  = (op == 0x01u) ? (pkt_len - 1u) : pkt_len;

    TAL_IMAGE_JPEG_INFO_T info = {0};
    if (tal_image_jpeg_get_info(jpeg_data, jpeg_len, &info) != OPRT_OK ||
        info.width == 0 || info.height == 0 ||
        info.width > TUYA_OS_DISP_WIDTH || info.height > TUYA_OS_DISP_HEIGHT) {
        return false;
    }

    TAL_IMAGE_JPEG_OUTPUT_T out = {
        .out_buf      = fb->frame,
        .out_buf_size = STREAM_FB_BYTES,
        .out_width    = info.width,
        .out_height   = info.height,
    };
    return (tal_image_jpeg_decode_rgb565(jpeg_data, jpeg_len, &out) == OPRT_OK);
}

static void __decode_task(void *arg)
{
    (void)arg;
    while (1) {
        tal_semaphore_wait_forever(sg_dec_sem);

        uint32_t flen = 0;
        tal_mutex_lock(sg_stage_mutex);
        if (sg_rx_pending && sg_rx_stage_len >= 4 && sg_rx_stage_len <= MAX_STAGE_FRAME) {
            memcpy(sg_dec_work, sg_rx_stage, sg_rx_stage_len);
            flen          = sg_rx_stage_len;
            sg_rx_pending = false;
        }
        tal_mutex_unlock(sg_stage_mutex);

        if (flen < 4 || !sg_browser_mode) {
            continue;
        }

        SYS_TICK_T             t0        = tal_system_get_millisecond();
        uint8_t                back_idx  = (uint8_t)(sg_front_idx ^ 1u);
        TDL_DISP_FRAME_BUFF_T *fb        = sg_disp_fb[back_idx];
        uint8_t               *front_buf = sg_disp_fb[sg_front_idx] ? sg_disp_fb[sg_front_idx]->frame : NULL;
        bool                   fast_used = false;

        if (!__decode_frame_to_fb(sg_dec_work, flen, fb, front_buf, &fast_used)) {
            continue;
        }

        if (!sg_browser_mode) {
            continue;
        }

        if (!sg_stream_active) {
            lv_vendor_disp_lock();
            if (!sg_stream_active && sg_browser_mode) {
                sg_stream_active = true;
                if (sg_kb) {
                    lv_obj_add_flag(sg_kb, LV_OBJ_FLAG_HIDDEN);
                }
                if (sg_panel) {
                    lv_obj_add_flag(sg_panel, LV_OBJ_FLAG_HIDDEN);
                }
                tuya_os_native_ui_set_visible(false);
                if (sg_stream_img) {
                    lv_obj_clear_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
                }
            }
            lv_vendor_disp_unlock();
            tal_system_sleep(35);
        }

        if (sg_disp_hdl != NULL) {
            tdl_disp_dev_flush(sg_disp_hdl, fb);
        }
        sg_front_idx = back_idx;

        SYS_TICK_T t1 = tal_system_get_millisecond();
        sg_stat_dec_cnt++;
        sg_stat_dec_ms  = (uint16_t)((t1 >= t0) ? (t1 - t0) : 0);
        sg_stat_fbytes  = flen;
        sg_stat_hw_used = fast_used;

        if (sg_stat_tick_ms == 0) {
            sg_stat_tick_ms = t1;
        } else if (t1 - sg_stat_tick_ms >= 1000) {
            uint32_t dt     = (uint32_t)(t1 - sg_stat_tick_ms);
            sg_stat_rx_fps  = (uint16_t)((sg_stat_rx_cnt * 1000u) / dt);
            sg_stat_dec_fps = (uint16_t)((sg_stat_dec_cnt * 1000u) / dt);
            sg_stat_rx_cnt  = 0;
            sg_stat_dec_cnt = 0;
            sg_stat_tick_ms = t1;
        }
    }
}

OPERATE_RET tuya_os_display_init(const tuya_os_ui_cb_t *cb)
{
    OPERATE_RET rt = OPRT_OK;

    if (cb) {
        sg_ui_cb = *cb;
    }

    sg_disp_fb[0] = tdl_disp_create_frame_buff(DISP_FB_TP_PSRAM, STREAM_FB_BYTES);
    sg_disp_fb[1] = tdl_disp_create_frame_buff(DISP_FB_TP_PSRAM, STREAM_FB_BYTES);
    sg_tile_buf   = (uint8_t *)tal_psram_malloc(STREAM_FB_BYTES);
    sg_rx_stage   = (uint8_t *)tal_psram_malloc(MAX_STAGE_FRAME);
    sg_dec_work   = (uint8_t *)tal_psram_malloc(MAX_STAGE_FRAME);
    if (!sg_disp_fb[0] || !sg_disp_fb[1] || !sg_tile_buf || !sg_rx_stage || !sg_dec_work) {
        PR_ERR("tuya_os_display: PSRAM alloc failed");
        return OPRT_MALLOC_FAILED;
    }
    for (int i = 0; i < 2; i++) {
        sg_disp_fb[i]->fmt     = TUYA_PIXEL_FMT_RGB565;
        sg_disp_fb[i]->width   = TUYA_OS_DISP_WIDTH;
        sg_disp_fb[i]->height  = TUYA_OS_DISP_HEIGHT;
        sg_disp_fb[i]->x_start = 0;
        sg_disp_fb[i]->y_start = 0;
        sg_disp_fb[i]->free_cb = NULL;
        sg_disp_fb[i]->len     = STREAM_FB_BYTES;
        memset(sg_disp_fb[i]->frame, 0, STREAM_FB_BYTES);
    }

    if (tal_dma2d_init(&sg_dma2d) == OPRT_OK) {
        PR_NOTICE("tuya_os_display: DMA2D fast-blit enabled");
    }

    TUYA_CALL_ERR_RETURN(tal_mutex_create_init(&sg_stage_mutex));
    TUYA_CALL_ERR_RETURN(tal_semaphore_create_init(&sg_dec_sem, 0, 1));

    lv_vendor_init(DISPLAY_NAME);
    sg_disp_hdl = tdl_disp_find_dev(DISPLAY_NAME);

    lv_vendor_disp_lock();
    __create_status_ui();
    if (sg_panel) {
        lv_obj_add_flag(sg_panel, LV_OBJ_FLAG_HIDDEN);
    }
    tuya_os_native_ui_init(lv_screen_active(), &sg_ui_cb.native);

    /* LVGL Pro 9.6 UI: build the generated screens and show the clock home. */
    tuya_home_os_init(NULL);
    if(screen_home != NULL) {
        lv_screen_load(screen_home);
        PR_NOTICE("tuya_os_display: LVGL Pro UI loaded (screen_home), children=%d",
                  (int)lv_obj_get_child_cnt(screen_home));
    }
#ifdef UI_DUMP_SHOTS
    tuya_shot_dump_all();
#endif

    if (sg_stream_img != NULL && screen_browser != NULL) {
        /* The cloud-browser surface belongs to screen_browser, not the default screen. */
        lv_obj_set_parent(sg_stream_img, screen_browser);
        lv_obj_set_size(sg_stream_img, TUYA_OS_DISP_WIDTH, TUYA_OS_DISP_HEIGHT);
        lv_obj_set_pos(sg_stream_img, 0, 0);
        lv_obj_move_foreground(sg_stream_img);
        lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
    }
    lv_vendor_disp_unlock();
    lv_vendor_start(5, 1024 * 8);

    THREAD_CFG_T dec_cfg = {
        .thrdname   = "tuya_os_dec",
        .priority   = THREAD_PRIO_2,
        .stackDepth = 1024 * 6,
    };
    TUYA_CALL_ERR_RETURN(tal_thread_create_and_start(&sg_dec_thread, NULL, NULL, __decode_task, NULL, &dec_cfg));

    PR_NOTICE("tuya_os_display initialized (%dx%d)", TUYA_OS_DISP_WIDTH, TUYA_OS_DISP_HEIGHT);
    return OPRT_OK;
}

OPERATE_RET tuya_os_display_push_frame(const uint8_t *frame_data, uint32_t frame_len)
{
    if (!sg_browser_mode) {
        return OPRT_OK;
    }
    if (frame_data == NULL || frame_len < 4 || frame_len > MAX_STAGE_FRAME || sg_rx_stage == NULL) {
        return OPRT_INVALID_PARM;
    }

    tal_mutex_lock(sg_stage_mutex);
    if (sg_rx_pending) {
        sg_stat_drops++;
    }
    memcpy(sg_rx_stage, frame_data, frame_len);
    sg_rx_stage_len = frame_len;
    sg_rx_pending   = true;
    sg_stat_rx_cnt++;
    tal_mutex_unlock(sg_stage_mutex);

    tal_semaphore_post(sg_dec_sem);
    return OPRT_OK;
}

OPERATE_RET tuya_os_display_push_jpeg(const uint8_t *jpeg_data, uint32_t jpeg_len)
{
    if (jpeg_data == NULL || jpeg_len < 4 || jpeg_len + 1 > MAX_STAGE_FRAME || sg_rx_stage == NULL) {
        return OPRT_INVALID_PARM;
    }

    tal_mutex_lock(sg_stage_mutex);
    if (sg_rx_pending) {
        sg_stat_drops++;
    }
    sg_rx_stage[0] = 0x01u;
    memcpy(sg_rx_stage + 1, jpeg_data, jpeg_len);
    sg_rx_stage_len = jpeg_len + 1u;
    sg_rx_pending   = true;
    sg_stat_rx_cnt++;
    tal_mutex_unlock(sg_stage_mutex);

    tal_semaphore_post(sg_dec_sem);
    return OPRT_OK;
}

void tuya_os_display_set_stream_active(bool active)
{
    if (!active) {
        tuya_os_display_set_browser_mode(false);
        return;
    }
    lv_vendor_disp_lock();
    sg_stream_active = active;
    if (sg_stream_img != NULL) {
        if (active && sg_browser_mode) {
            if (sg_panel) {
                lv_obj_add_flag(sg_panel, LV_OBJ_FLAG_HIDDEN);
            }
            tuya_os_native_ui_set_visible(false);
            lv_obj_clear_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
            tuya_os_native_ui_set_visible(true);
            lv_obj_invalidate(lv_screen_active());
        }
    }
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_browser_mode(bool active)
{
    lv_vendor_disp_lock();
    sg_browser_mode = active;
    sg_stream_active = active;
    if (!active) {
        if (sg_stream_img) {
            lv_obj_add_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
        }
        if (sg_panel) {
            lv_obj_add_flag(sg_panel, LV_OBJ_FLAG_HIDDEN);
        }
        tuya_os_native_ui_set_visible(true);
        lv_obj_invalidate(lv_screen_active());
    } else {
        if (sg_panel) {
            lv_obj_add_flag(sg_panel, LV_OBJ_FLAG_HIDDEN);
        }
        tuya_os_native_ui_set_visible(false);
        if (sg_stream_img) {
            lv_obj_clear_flag(sg_stream_img, LV_OBJ_FLAG_HIDDEN);
        }
    }
    lv_vendor_disp_unlock();
}

bool tuya_os_display_is_browser_mode(void)
{
    return sg_browser_mode;
}

void tuya_os_display_open_app(tuya_os_app_id_t app)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_open_app(app);
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_status(const char *wifi_ip, const char *bridge_url,
                                const char *ws_state, const char *ai_state)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_set_status(wifi_ip, bridge_url, ws_state, ai_state);
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_bridge_input(const char *url)
{
    if (!url) {
        return;
    }
    lv_vendor_disp_lock();
    tuya_os_native_ui_set_bridge_input(url);
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_wifi_list(const char **ssids, const int8_t *rssis, uint32_t count)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_set_wifi_list(ssids, rssis, count);
    lv_vendor_disp_unlock();
}

void tuya_os_display_set_ble_list(const tuya_os_ble_dev_t *devs, uint32_t count)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_set_ble_list(devs, count);
    lv_vendor_disp_unlock();
}

void tuya_os_display_on_ai_text(bool is_user, const char *text)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_on_ai_text(is_user, text);
    lv_vendor_disp_unlock();
}

void tuya_os_display_on_news(const char *json_payload)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_on_news(json_payload);
    lv_vendor_disp_unlock();
}

void tuya_os_display_on_sync(const char *json_payload)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_on_sync(json_payload);
    lv_vendor_disp_unlock();
}

void tuya_os_display_sync_hw(int volume, bool muted, int brightness, bool led_on)
{
    lv_vendor_disp_lock();
    tuya_os_native_ui_sync_hw(volume, muted, brightness, led_on);
    lv_vendor_disp_unlock();
}

void tuya_os_display_toast(const char *msg)
{
    if (!msg) {
        return;
    }
    lv_vendor_disp_lock();
    tuya_os_native_ui_show_toast(msg);
    lv_vendor_disp_unlock();
}

OPERATE_RET tuya_os_display_set_brightness(uint8_t percent)
{
    TDL_DISP_HANDLE_T hdl = (sg_disp_hdl != NULL) ? sg_disp_hdl : tdl_disp_find_dev(DISPLAY_NAME);
    if (hdl == NULL) {
        return OPRT_NOT_FOUND;
    }
    if (percent > 100) {
        percent = 100;
    }
    return tdl_disp_set_brightness(hdl, percent);
}

void tuya_os_display_get_stats(tuya_os_disp_stats_t *out)
{
    if (!out) {
        return;
    }
    out->rx_fps           = sg_stat_rx_fps;
    out->dec_fps          = sg_stat_dec_fps;
    out->drop_frames      = sg_stat_drops;
    out->last_dec_ms      = sg_stat_dec_ms;
    out->last_frame_bytes = sg_stat_fbytes;
    out->hw_dec           = sg_stat_hw_used;
}

OPERATE_RET tuya_os_display_capture_rgb565(uint16_t **out_buf, uint16_t *out_w, uint16_t *out_h)
{
#if LV_USE_SNAPSHOT
    if (out_buf == NULL || out_w == NULL || out_h == NULL) {
        return OPRT_INVALID_PARM;
    }
    lv_vendor_disp_lock();
    lv_draw_buf_t *snap = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_RGB565);
    if (snap == NULL) {
        lv_vendor_disp_unlock();
        return OPRT_COM_ERROR;
    }
    uint32_t w      = snap->header.w;
    uint32_t h      = snap->header.h;
    uint32_t stride = snap->header.stride;
    uint32_t row    = w * 2u;
    uint32_t len    = row * h;
    uint16_t *copy  = (uint16_t *)tal_psram_malloc(len);
    if (copy == NULL) {
        lv_draw_buf_destroy(snap);
        lv_vendor_disp_unlock();
        return OPRT_MALLOC_FAILED;
    }
    for (uint32_t y = 0; y < h; y++) {
        memcpy((uint8_t *)copy + y * row, snap->data + y * stride, row);
    }
    lv_draw_buf_destroy(snap);
    lv_vendor_disp_unlock();
    *out_buf = copy;
    *out_w   = (uint16_t)w;
    *out_h   = (uint16_t)h;
    return OPRT_OK;
#else
    (void)out_buf;
    (void)out_w;
    (void)out_h;
    return OPRT_NOT_SUPPORTED;
#endif
}
