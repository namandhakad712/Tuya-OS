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
static void screen_radar_screen_radar_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_set_subject_cb(lv_event_t * e);
static void screen_radar_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_set_subject_cb_2(lv_event_t * e);
static void screen_radar_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_radar_set_subject_cb_3(lv_event_t * e);
static void screen_radar_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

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
        lv_obj_set_height(lv_obj_0, 30);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_0, 6, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_0, "All", lv_subject_get_int(subject_rf_filter) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_radar_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_0, "Bluetooth", lv_subject_get_int(subject_rf_filter) == 1 ? "cobalt" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_radar_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_0, "Wi-Fi", lv_subject_get_int(subject_rf_filter) == 2 ? "coral" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_rf_filter, screen_radar_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_radar_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_radar);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 240);
        lv_obj_set_style_clip_corner(lv_obj_1, true, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_card, 0);
        lv_obj_add_style(lv_obj_1, &style_card_dark, 0);
        screen_radar_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_radar_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 220);
        lv_obj_set_height(lv_obj_2, 220);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_2, RADIUS_PILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, 0, 0);
        lv_obj_set_style_border_width(lv_obj_2, 1, 0);
        lv_obj_set_style_border_color(lv_obj_2, COL_BORDER_LIGHT, 0);
        lv_obj_set_clickable(lv_obj_2, false);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, 150);
        lv_obj_set_height(lv_obj_3, 150);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, 0, 0);
        lv_obj_set_style_border_width(lv_obj_3, 1, 0);
        lv_obj_set_style_border_color(lv_obj_3, COL_BORDER_LIGHT, 0);
        lv_obj_set_clickable(lv_obj_3, false);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_4, 80);
        lv_obj_set_height(lv_obj_4, 80);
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
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_5, COL_COBALT, 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 100 / 100), 0);
        lv_obj_set_clickable(lv_obj_5, false);

        lv_obj_t * radar_sweep_0 = radar_sweep_create(lv_obj_1);
        lv_obj_set_align(radar_sweep_0, LV_ALIGN_CENTER);
        lv_obj_set_y(radar_sweep_0, -55);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "SWEEPING • 2.4 GHz");
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_0, -10);
        lv_obj_add_style(lv_label_0, &style_txt_muted, 0);

        lv_obj_t * empty_state_0 = empty_state_create(screen_radar, icon_radar, "No devices yet", "Wi-Fi and BLE scanning starts when the firmware link is up.");
        lv_obj_set_height(empty_state_0, 118);

        lv_obj_t * lv_label_1 = lv_label_create(screen_radar);
        lv_label_set_text(lv_label_1, "Radio scan runs on the T5; this screen only shows what it reports.");
        lv_obj_add_style(lv_label_1, &style_txt_muted, 0);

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

