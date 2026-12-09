/**
 * @file screen_pcb_led_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_pcb_led_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_style_t * screen_pcb_led_style_scr_dark_ref; /* set in create(), read by a binding callback */
static void screen_pcb_led_screen_pcb_led_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_obj_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_obj_2_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_obj_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_obj_4_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_led_0_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_led_1_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_led_2_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_led_3_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_pcb_led_node_0_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb(lv_event_t * e);
static void screen_pcb_led_pcb_led_node_1_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb_2(lv_event_t * e);
static void screen_pcb_led_pcb_led_node_2_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb_3(lv_event_t * e);
static void screen_pcb_led_pcb_led_node_3_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb_4(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_pcb_led_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_pcb_led` is already initialized as a permanent screen. Returning with no change.");
        return screen_pcb_led;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];

        lv_obj_t * screen_pcb_led = screen_pcb_led;
        lv_obj_set_name_static(screen_pcb_led, "screen_pcb_led_#");
        lv_obj_set_name(screen_pcb_led, "screen_pcb_led");
        lv_obj_set_flex_flow(screen_pcb_led, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_pcb_led, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_pcb_led, false);

        lv_obj_add_style(screen_pcb_led, &style_scr, 0);
        lv_obj_add_style(screen_pcb_led, &style_scr_dark, 0);
        screen_pcb_led_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_pcb_led_screen_pcb_led_style_enabled_cb, screen_pcb_led, NULL);
        lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s", "PWM ", (int)(lv_subject_get_int(subject_led_pwm)), "%");
        lv_obj_t * top_bar_0 = top_bar_create(screen_pcb_led, "T5-AI PCB LEDs", eval_buf_1);
        lv_subject_add_observer_obj(subject_led_pwm, screen_pcb_led_top_bar_0_right_tag_binding_cb, top_bar_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_pcb_led);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 168);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_pcb_board, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "TUYA T5-AI REV 2.4");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_add_style(lv_label_0, &style_txt_pcb, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_1, 32);
        lv_obj_set_y(lv_obj_1, 64);
        lv_obj_set_width(lv_obj_1, 66);
        lv_obj_set_height(lv_obj_1, 3);
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_lv_obj_1_style_bg_color_binding_cb, lv_obj_1, NULL);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 32);
        lv_obj_set_y(lv_obj_2, 102);
        lv_obj_set_width(lv_obj_2, 66);
        lv_obj_set_height(lv_obj_2, 3);
        lv_subject_add_observer_obj(subject_led_io7, screen_pcb_led_lv_obj_2_style_bg_color_binding_cb, lv_obj_2, NULL);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_3, 180);
        lv_obj_set_y(lv_obj_3, 64);
        lv_obj_set_width(lv_obj_3, 66);
        lv_obj_set_height(lv_obj_3, 3);
        lv_subject_add_observer_obj(subject_led_io12, screen_pcb_led_lv_obj_3_style_bg_color_binding_cb, lv_obj_3, NULL);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 180);
        lv_obj_set_y(lv_obj_4, 102);
        lv_obj_set_width(lv_obj_4, 66);
        lv_obj_set_height(lv_obj_4, 3);
        lv_subject_add_observer_obj(subject_led_rgb, screen_pcb_led_lv_obj_4_style_bg_color_binding_cb, lv_obj_4, NULL);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_5, 84);
        lv_obj_set_height(lv_obj_5, 68);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_CENTER);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_5, lv_color_hex(0x18181D), 0);
        lv_obj_set_style_border_color(lv_obj_5, lv_color_hex(0x9CA3AF), 0);
        lv_obj_set_style_border_width(lv_obj_5, 1, 0);
        lv_obj_set_style_radius(lv_obj_5, 6, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_1, "T5-E1");
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(lv_label_1, font_body_14, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_2, "480MHz");
        lv_obj_add_style(lv_label_2, &style_txt_pcb, 0);

        lv_obj_t * lv_led_0 = lv_led_create(lv_obj_0);
        lv_obj_set_x(lv_led_0, 16);
        lv_obj_set_y(lv_led_0, 56);
        lv_obj_set_width(lv_led_0, 16);
        lv_obj_set_height(lv_led_0, 16);
        lv_led_set_color(lv_led_0, lv_color_hex(0x10B981));
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_lv_led_0_brightness_binding_cb, lv_led_0, NULL);

        lv_obj_t * lv_led_1 = lv_led_create(lv_obj_0);
        lv_obj_set_x(lv_led_1, 16);
        lv_obj_set_y(lv_led_1, 94);
        lv_obj_set_width(lv_led_1, 16);
        lv_obj_set_height(lv_led_1, 16);
        lv_led_set_color(lv_led_1, lv_color_hex(0x294BFF));
        lv_subject_add_observer_obj(subject_led_io7, screen_pcb_led_lv_led_1_brightness_binding_cb, lv_led_1, NULL);

        lv_obj_t * lv_led_2 = lv_led_create(lv_obj_0);
        lv_obj_set_x(lv_led_2, 246);
        lv_obj_set_y(lv_led_2, 56);
        lv_obj_set_width(lv_led_2, 16);
        lv_obj_set_height(lv_led_2, 16);
        lv_led_set_color(lv_led_2, lv_color_hex(0xEAB308));
        lv_subject_add_observer_obj(subject_led_io12, screen_pcb_led_lv_led_2_brightness_binding_cb, lv_led_2, NULL);

        lv_obj_t * lv_led_3 = lv_led_create(lv_obj_0);
        lv_obj_set_x(lv_led_3, 246);
        lv_obj_set_y(lv_led_3, 94);
        lv_obj_set_width(lv_led_3, 16);
        lv_obj_set_height(lv_led_3, 16);
        lv_led_set_color(lv_led_3, lv_color_hex(0xFF6B35));
        lv_subject_add_observer_obj(subject_led_rgb, screen_pcb_led_lv_led_3_brightness_binding_cb, lv_led_3, NULL);

        lv_obj_t * lv_obj_6 = lv_obj_create(screen_pcb_led);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, 112);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_flex_main_place(lv_obj_6, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_track_place(lv_obj_6, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &style_clean, 0);
        lv_obj_t * pcb_led_node_0 = pcb_led_node_create(lv_obj_6, "D1 • IO4", lv_color_hex(0x10B981), lv_subject_get_int(subject_led_io4));
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_pcb_led_node_0_on_binding_cb, pcb_led_node_0, NULL);
        lv_obj_add_event_cb(pcb_led_node_0, screen_pcb_led_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pcb_led_node_1 = pcb_led_node_create(lv_obj_6, "D2 • IO7", lv_color_hex(0x294BFF), lv_subject_get_int(subject_led_io7));
        lv_subject_add_observer_obj(subject_led_io7, screen_pcb_led_pcb_led_node_1_on_binding_cb, pcb_led_node_1, NULL);
        lv_obj_add_event_cb(pcb_led_node_1, screen_pcb_led_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pcb_led_node_2 = pcb_led_node_create(lv_obj_6, "D3 • IO12", lv_color_hex(0xEAB308), lv_subject_get_int(subject_led_io12));
        lv_subject_add_observer_obj(subject_led_io12, screen_pcb_led_pcb_led_node_2_on_binding_cb, pcb_led_node_2, NULL);
        lv_obj_add_event_cb(pcb_led_node_2, screen_pcb_led_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pcb_led_node_3 = pcb_led_node_create(lv_obj_6, "RGB • PWM", lv_color_hex(0xFF6B35), lv_subject_get_int(subject_led_rgb));
        lv_subject_add_observer_obj(subject_led_rgb, screen_pcb_led_pcb_led_node_3_on_binding_cb, pcb_led_node_3, NULL);
        lv_obj_add_event_cb(pcb_led_node_3, screen_pcb_led_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        setting_slider_row_create(screen_pcb_led, "GPIO PWM Duty", subject_led_pwm, 10, 100);

        the_root = screen_pcb_led;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_pcb_led_screen_pcb_led_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_pcb_led_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_pcb_led_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s", "PWM ", (int)(lv_subject_get_int(subject_led_pwm)), "%");
    top_bar_set_right_tag(obj, eval_buf_1);
}

static void screen_pcb_led_lv_obj_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_led_io4) == 1 ? lv_color_hex(0x10B981) : lv_color_hex(0x1F4D3A), 0);
}

static void screen_pcb_led_lv_obj_2_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_led_io7) == 1 ? lv_color_hex(0x294BFF) : lv_color_hex(0x1F4D3A), 0);
}

static void screen_pcb_led_lv_obj_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_led_io12) == 1 ? lv_color_hex(0xEAB308) : lv_color_hex(0x1F4D3A), 0);
}

static void screen_pcb_led_lv_obj_4_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_led_rgb) == 1 ? lv_color_hex(0xFF6B35) : lv_color_hex(0x1F4D3A), 0);
}

static void screen_pcb_led_lv_led_0_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_led_set_brightness(obj, lv_subject_get_int(subject_led_io4) == 1 ? 255 : 25);
}

static void screen_pcb_led_lv_led_1_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_led_set_brightness(obj, lv_subject_get_int(subject_led_io7) == 1 ? 255 : 25);
}

static void screen_pcb_led_lv_led_2_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_led_set_brightness(obj, lv_subject_get_int(subject_led_io12) == 1 ? 255 : 25);
}

static void screen_pcb_led_lv_led_3_brightness_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_led_set_brightness(obj, lv_subject_get_int(subject_led_rgb) == 1 ? 255 : 25);
}

static void screen_pcb_led_pcb_led_node_0_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pcb_led_node_set_on(obj, lv_subject_get_int(subject_led_io4));
}

static void screen_pcb_led_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_io4, !lv_subject_get_int(subject_led_io4));
}

static void screen_pcb_led_pcb_led_node_1_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pcb_led_node_set_on(obj, lv_subject_get_int(subject_led_io7));
}

static void screen_pcb_led_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_io7, !lv_subject_get_int(subject_led_io7));
}

static void screen_pcb_led_pcb_led_node_2_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pcb_led_node_set_on(obj, lv_subject_get_int(subject_led_io12));
}

static void screen_pcb_led_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_io12, !lv_subject_get_int(subject_led_io12));
}

static void screen_pcb_led_pcb_led_node_3_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pcb_led_node_set_on(obj, lv_subject_get_int(subject_led_rgb));
}

static void screen_pcb_led_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_rgb, !lv_subject_get_int(subject_led_rgb));
}

