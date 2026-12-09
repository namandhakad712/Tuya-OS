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
static lv_style_t * screen_pcb_led_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_pcb_led_screen_pcb_led_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_top_bar_0_right_tag_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_0_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_1_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_2_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_3_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_led_orb_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb(lv_event_t * e);
static void screen_pcb_led_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb_2(lv_event_t * e);
static void screen_pcb_led_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_pcb_led_set_subject_cb_3(lv_event_t * e);
static void screen_pcb_led_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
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
        lv_obj_t * top_bar_0 = top_bar_create(screen_pcb_led, "LED Studio", eval_buf_1);
        lv_subject_add_observer_obj(subject_led_pwm, screen_pcb_led_top_bar_0_right_tag_binding_cb, top_bar_0, NULL);

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_pcb_led);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 136);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_pcb_led_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_pcb_led_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * led_orb_0 = led_orb_create(lv_obj_0, lv_subject_get_int(subject_led_io4), lv_color_hex(0x10B981), "none");
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_led_orb_0_hidden_binding_cb, led_orb_0, NULL);
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_led_orb_0_on_binding_cb, led_orb_0, NULL);

        lv_obj_t * led_orb_1 = led_orb_create(lv_obj_0, lv_subject_get_int(subject_led_io4), lv_color_hex(0x10B981), "blink");
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_led_orb_1_hidden_binding_cb, led_orb_1, NULL);
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_led_orb_1_on_binding_cb, led_orb_1, NULL);

        lv_obj_t * led_orb_2 = led_orb_create(lv_obj_0, lv_subject_get_int(subject_led_io4), lv_color_hex(0x10B981), "chase");
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_led_orb_2_hidden_binding_cb, led_orb_2, NULL);
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_led_orb_2_on_binding_cb, led_orb_2, NULL);

        lv_obj_t * led_orb_3 = led_orb_create(lv_obj_0, lv_subject_get_int(subject_led_io4), lv_color_hex(0x10B981), "soothe");
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_led_orb_3_hidden_binding_cb, led_orb_3, NULL);
        lv_subject_add_observer_obj(subject_led_io4, screen_pcb_led_led_orb_3_on_binding_cb, led_orb_3, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "D1 / IO4 • 480MHz");
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_0, -4);
        lv_obj_add_style(lv_label_0, &style_txt_muted, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_pcb_led);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 30);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_1, "Solid", lv_subject_get_int(subject_led_mode) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_pcb_led_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_1, "Blink", lv_subject_get_int(subject_led_mode) == 1 ? "jet" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_pcb_led_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_1, "Chase", lv_subject_get_int(subject_led_mode) == 2 ? "jet" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_pcb_led_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_1, "Soothe", lv_subject_get_int(subject_led_mode) == 3 ? "jet" : "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_led_mode, screen_pcb_led_pill_button_3_tone_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_pcb_led_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(screen_pcb_led);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 152);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_2, 4, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        led_channel_row_create(lv_obj_2, "D1 / IO4", lv_color_hex(0x10B981), subject_led_io4);

        led_channel_row_create(lv_obj_2, "D2 / IO7", lv_color_hex(0x294BFF), subject_led_io7);

        led_channel_row_create(lv_obj_2, "D3 / IO12", lv_color_hex(0xEAB308), subject_led_io12);

        led_channel_row_create(lv_obj_2, "RGB / PWM", lv_color_hex(0xFF6B35), subject_led_rgb);

        setting_slider_row_create(screen_pcb_led, "PWM Duty", subject_led_pwm, 10, 100);

        nav_strip_create(screen_pcb_led);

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

static void screen_pcb_led_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_pcb_led_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_pcb_led_led_orb_0_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    led_orb_set_on(obj, lv_subject_get_int(subject_led_io4));
}

static void screen_pcb_led_led_orb_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_led_mode) != 0);
}

static void screen_pcb_led_led_orb_1_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    led_orb_set_on(obj, lv_subject_get_int(subject_led_io4));
}

static void screen_pcb_led_led_orb_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_led_mode) != 1);
}

static void screen_pcb_led_led_orb_2_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    led_orb_set_on(obj, lv_subject_get_int(subject_led_io4));
}

static void screen_pcb_led_led_orb_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_led_mode) != 2);
}

static void screen_pcb_led_led_orb_3_on_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    led_orb_set_on(obj, lv_subject_get_int(subject_led_io4));
}

static void screen_pcb_led_led_orb_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_led_mode) != 3);
}

static void screen_pcb_led_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_led_mode) == 0 ? "jet" : "ghost");
}

static void screen_pcb_led_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_mode, 0);
}

static void screen_pcb_led_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_led_mode) == 1 ? "jet" : "ghost");
}

static void screen_pcb_led_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_mode, 1);
}

static void screen_pcb_led_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_led_mode) == 2 ? "jet" : "ghost");
}

static void screen_pcb_led_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_mode, 2);
}

static void screen_pcb_led_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_led_mode) == 3 ? "jet" : "ghost");
}

static void screen_pcb_led_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_led_mode, 3);
}

