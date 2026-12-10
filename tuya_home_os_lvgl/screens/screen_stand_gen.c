/**
 * @file screen_stand_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_stand_gen.h"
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

static lv_style_t * screen_stand_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_stand_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_stand_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_stand_screen_stand_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_lv_qrcode_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_lv_qrcode_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_lv_qrcode_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_set_subject_cb(lv_event_t * e);
static void screen_stand_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_set_subject_cb_2(lv_event_t * e);
static void screen_stand_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_stand_set_subject_cb_3(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_stand_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_stand` is already initialized as a permanent screen. Returning with no change.");
        return screen_stand;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_stand = screen_stand;
        lv_obj_set_name_static(screen_stand, "screen_stand_#");
        lv_obj_set_name(screen_stand, "screen_stand");
        lv_obj_set_flex_flow(screen_stand, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_stand, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_stand, false);

        lv_obj_add_style(screen_stand, &style_scr, 0);
        lv_obj_add_style(screen_stand, &style_scr_dark, 0);
        screen_stand_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_stand_screen_stand_style_enabled_cb, screen_stand, NULL);
        top_bar_create(screen_stand, "Smart Stand", "DESK MODE");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_stand);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_0, 1);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 10, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_stand_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_stand_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 188);
        lv_obj_set_height(lv_obj_1, 188);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_1, COL_WHITE, 0);
        lv_obj_set_style_bg_opa(lv_obj_1, (255 * 100 / 100), 0);
        lv_obj_set_style_radius(lv_obj_1, 14, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 10, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_t * lv_qrcode_0 = lv_qrcode_create(lv_obj_1);
        lv_qrcode_set_size(lv_qrcode_0, 168);
        lv_qrcode_set_quiet_zone(lv_qrcode_0, true);
        lv_qrcode_set_data(lv_qrcode_0, "WIFI:T:WPA;S:Tuya-Studio;P:t5ai-480;H:false;;");
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_lv_qrcode_0_hidden_binding_cb, lv_qrcode_0, NULL);

        lv_obj_t * lv_qrcode_1 = lv_qrcode_create(lv_obj_1);
        lv_qrcode_set_size(lv_qrcode_1, 168);
        lv_qrcode_set_quiet_zone(lv_qrcode_1, true);
        lv_qrcode_set_data(lv_qrcode_1, "upi://pay?pa=naman@upi&pn=Tuya%20OS&cu=INR");
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_lv_qrcode_1_hidden_binding_cb, lv_qrcode_1, NULL);

        lv_obj_t * lv_qrcode_2 = lv_qrcode_create(lv_obj_1);
        lv_qrcode_set_size(lv_qrcode_2, 168);
        lv_qrcode_set_quiet_zone(lv_qrcode_2, true);
        lv_qrcode_set_data(lv_qrcode_2, "https://namandhakad712.github.io/Tuya-OS/");
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_lv_qrcode_2_hidden_binding_cb, lv_qrcode_2, NULL);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_stand_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_stand_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "SCAN WITH YOUR PHONE CAMERA");
        lv_obj_add_style(lv_label_1, &style_txt_muted, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(screen_stand);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_pad_column(lv_obj_2, 8, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_2, "Wi-Fi", lv_subject_get_int(subject_stand_mode) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_stand_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_2, "UPI", lv_subject_get_int(subject_stand_mode) == 1 ? "jet" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_stand_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_2, "Docs", lv_subject_get_int(subject_stand_mode) == 2 ? "jet" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_stand_mode, screen_stand_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_stand_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        the_root = screen_stand;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_stand_screen_stand_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_stand_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_stand_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_stand_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_stand_lv_qrcode_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_stand_mode) != 0);
}

static void screen_stand_lv_qrcode_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_stand_mode) != 1);
}

static void screen_stand_lv_qrcode_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_stand_mode) != 2);
}

static void screen_stand_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s", (lv_subject_get_int(subject_stand_mode) == 1 ? "UPI PAYMENT" : "PROJECT DOCS") ? "true" : "false");
    lv_label_set_text(obj, lv_subject_get_int(subject_stand_mode) == 0 ? "JOIN THE WI-FI" : eval_buf_1);
}

static void screen_stand_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_stand_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_stand_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_stand_mode) == 0 ? "jet" : "ghost");
}

static void screen_stand_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_stand_mode, 0);
}

static void screen_stand_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_stand_mode) == 1 ? "jet" : "ghost");
}

static void screen_stand_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_stand_mode, 1);
}

static void screen_stand_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_stand_mode) == 2 ? "jet" : "ghost");
}

static void screen_stand_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_stand_mode, 2);
}

