/**
 * @file screen_radar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_radar_gen.h"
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

static lv_style_t * screen_radar_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_radar_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_radar_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_radar_screen_radar_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_set_subject_cb(lv_event_t * e);
static void screen_radar_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_set_subject_cb_2(lv_event_t * e);
static void screen_radar_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_set_subject_cb_3(lv_event_t * e);
static void screen_radar_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_rf_radar_blip_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_rf_radar_blip_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_rf_radar_blip_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_rf_radar_blip_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_lv_obj_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_radar_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_radar` is already initialized as a permanent screen. Returning with no change.");
        return screen_radar;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_radar = screen_radar;
        lv_obj_set_name_static(screen_radar, "screen_radar_#");
        lv_obj_set_name(screen_radar, "screen_radar");
        lv_obj_set_flex_flow(screen_radar, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_radar, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_radar, false);

        lv_obj_add_style(screen_radar, &style_scr, 0);
        lv_obj_add_style(screen_radar, &style_scr_dark, 0);
        screen_radar_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_radar_screen_radar_style_enabled_cb, screen_radar, NULL);
        top_bar_create(screen_radar, "RF Radar", "2.4 GHz");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_radar);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_0, 6, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_0, "ALL", lv_subject_get_int(subject_rf_filter) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_radar_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_0, "BLE 5.4", lv_subject_get_int(subject_rf_filter) == 1 ? "cobalt" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_radar_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_0, "Wi-Fi 6", lv_subject_get_int(subject_rf_filter) == 2 ? "coral" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_radar_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_radar);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 284);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_card, 0);
        lv_obj_add_style(lv_obj_1, &style_card_dark, 0);
        screen_radar_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_radar_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 224);
        lv_obj_set_height(lv_obj_2, 224);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_2, RADIUS_PILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, 0, 0);
        lv_obj_set_style_border_width(lv_obj_2, 1, 0);
        lv_obj_set_style_border_color(lv_obj_2, COL_BORDER_LIGHT, 0);
        lv_obj_set_clickable(lv_obj_2, false);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, 144);
        lv_obj_set_height(lv_obj_3, 144);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, 0, 0);
        lv_obj_set_style_border_width(lv_obj_3, 1, 0);
        lv_obj_set_style_border_color(lv_obj_3, COL_BORDER_LIGHT, 0);
        lv_obj_set_clickable(lv_obj_3, false);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_4, 68);
        lv_obj_set_height(lv_obj_4, 68);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, 0, 0);
        lv_obj_set_style_border_width(lv_obj_4, 1, 0);
        lv_obj_set_style_border_color(lv_obj_4, COL_BORDER_LIGHT, 0);
        lv_obj_set_clickable(lv_obj_4, false);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_5, 8);
        lv_obj_set_height(lv_obj_5, 8);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_5, RADIUS_PILL, 0);
        lv_obj_set_style_bg_color(lv_obj_5, COL_COBALT, 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_clickable(lv_obj_5, false);

        lv_obj_t * rf_radar_blip_0 = rf_radar_blip_create(lv_obj_1, "AirPods Pro 2", "-44 dBm • CH 37", "AC:DE:48:90:12");
        lv_obj_set_x(rf_radar_blip_0, 172);
        lv_obj_set_y(rf_radar_blip_0, 84);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_rf_radar_blip_0_hidden_binding_cb, rf_radar_blip_0, NULL);
        rf_radar_blip_set_radio(rf_radar_blip_0, RF_RADAR_BLIP_RADIO_BLE);

        lv_obj_t * rf_radar_blip_1 = rf_radar_blip_create(lv_obj_1, "JioFiber-5G-Studio", "-48 dBm • CH 6", "D8:F1:5B:21:8A");
        lv_obj_set_x(rf_radar_blip_1, 78);
        lv_obj_set_y(rf_radar_blip_1, 102);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_rf_radar_blip_1_hidden_binding_cb, rf_radar_blip_1, NULL);
        rf_radar_blip_set_radio(rf_radar_blip_1, RF_RADAR_BLIP_RADIO_WIFI);

        lv_obj_t * rf_radar_blip_2 = rf_radar_blip_create(lv_obj_1, "Tuya-T5-Mesh-02", "-55 dBm • CH 38", "A4:CF:12:8B:04");
        lv_obj_set_x(rf_radar_blip_2, 196);
        lv_obj_set_y(rf_radar_blip_2, 188);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_rf_radar_blip_2_hidden_binding_cb, rf_radar_blip_2, NULL);
        rf_radar_blip_set_radio(rf_radar_blip_2, RF_RADAR_BLIP_RADIO_BLE);

        lv_obj_t * rf_radar_blip_3 = rf_radar_blip_create(lv_obj_1, "TP-Link_Workshop", "-67 dBm • CH 11", "B0:BE:76:11:4C");
        lv_obj_set_x(rf_radar_blip_3, 94);
        lv_obj_set_y(rf_radar_blip_3, 196);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_rf_radar_blip_3_hidden_binding_cb, rf_radar_blip_3, NULL);
        rf_radar_blip_set_radio(rf_radar_blip_3, RF_RADAR_BLIP_RADIO_WIFI);

        lv_obj_t * lv_obj_6 = lv_obj_create(screen_radar);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, 66);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_6, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_6, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &style_card, 0);
        lv_obj_add_style(lv_obj_6, &style_card_dark, 0);
        screen_radar_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_radar_lv_obj_6_style_enabled_cb, lv_obj_6, NULL);
        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_6);
        lv_obj_set_width(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_7, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_7, 2, 0);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_7);
        lv_subject_add_observer_obj(subject_rf_name, screen_radar_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_radar_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_radar_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_7);
        lv_subject_add_observer_obj(subject_rf_mac, screen_radar_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_sub, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_6);
        lv_subject_add_observer_obj(subject_rf_rssi, screen_radar_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_add_style(lv_label_2, &style_txt_emerald, 0);

        nav_strip_create(screen_radar);

        the_root = screen_radar;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_radar_screen_radar_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_radar_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_radar_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_rf_filter) == 0 ? "jet" : "ghost");
}

static void screen_radar_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_rf_filter, 0);
}

static void screen_radar_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_rf_filter) == 1 ? "cobalt" : "ghost");
}

static void screen_radar_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_rf_filter, 1);
}

static void screen_radar_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_rf_filter) == 2 ? "coral" : "ghost");
}

static void screen_radar_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_rf_filter, 2);
}

static void screen_radar_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_radar_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_radar_rf_radar_blip_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_rf_filter) == 2);
}

static void screen_radar_rf_radar_blip_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_rf_filter) == 1);
}

static void screen_radar_rf_radar_blip_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_rf_filter) == 2);
}

static void screen_radar_rf_radar_blip_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_rf_filter) == 1);
}

static void screen_radar_lv_obj_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_radar_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_radar_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_rf_name));
}

static void screen_radar_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_radar_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_radar_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_rf_mac));
}

static void screen_radar_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_rf_rssi));
}

