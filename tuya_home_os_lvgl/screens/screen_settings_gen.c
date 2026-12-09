/**
 * @file screen_settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_settings_gen.h"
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

static lv_style_t * screen_settings_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_settings_style_subtle_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_settings_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void screen_settings_screen_settings_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_5_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb(lv_event_t * e);
static void screen_settings_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_2(lv_event_t * e);
static void screen_settings_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_3(lv_event_t * e);
static void screen_settings_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_4(lv_event_t * e);
static void screen_settings_pill_button_4_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_5(lv_event_t * e);
static void screen_settings_pill_button_5_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_6(lv_event_t * e);
static void screen_settings_pill_button_6_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_7(lv_event_t * e);
static void screen_settings_pill_button_7_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_set_subject_cb_8(lv_event_t * e);
static void screen_settings_lv_obj_8_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_8_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_9_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_12_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_10_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_12_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_13_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_15_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_14_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_16_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_17_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_19_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_18_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_19_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_20_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_21_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_21_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_22_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_23_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_23_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_24_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_25_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_27_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_27_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_29_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_30_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_31_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_31_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_33_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_label_34_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_settings_lv_obj_35_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_settings_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_settings` is already initialized as a permanent screen. Returning with no change.");
        return screen_settings;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_settings = screen_settings;
        lv_obj_set_name_static(screen_settings, "screen_settings_#");
        lv_obj_set_name(screen_settings, "screen_settings");
        lv_obj_set_flex_flow(screen_settings, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_settings, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_settings, false);

        lv_obj_add_style(screen_settings, &style_scr, 0);
        lv_obj_add_style(screen_settings, &style_scr_dark, 0);
        screen_settings_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_screen_settings_style_enabled_cb, screen_settings, NULL);
        top_bar_create(screen_settings, "Settings", "T5-AI");

        lv_obj_t * lv_tabview_0 = lv_tabview_create(screen_settings);
        lv_obj_set_width(lv_tabview_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_tabview_0, 1);
        lv_tabview_set_tab_bar_position(lv_tabview_0, LV_DIR_BOTTOM);
        lv_tabview_set_active(lv_tabview_0, 0, false);
        lv_obj_set_style_bg_opa(lv_tabview_0, 0, 0);
        lv_obj_set_style_border_width(lv_tabview_0, 0, 0);
        lv_obj_set_style_pad_all(lv_tabview_0, 0, 0);
        lv_obj_set_style_pad_row(lv_tabview_0, 1, 0);
        lv_obj_t * lv_tabview_tab_0 = lv_tabview_add_tab(lv_tabview_0, "Look");
        lv_obj_t * lv_obj_0 = lv_obj_create(lv_tabview_tab_0);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 2, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 52);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_1, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_1, 8, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_subtle, 0);
        lv_obj_add_style(lv_obj_1, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_2, 2, 0);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_0, "Obsidian Dark");
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_1, "Gallery light / thermal dark");
        lv_obj_add_style(lv_label_1, &style_txt_muted, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_3, 8, 0);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_2, "ON");
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_2_hidden_binding_cb, lv_label_2, NULL);
        lv_obj_add_style(lv_label_2, &style_txt_emerald, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_3, "OFF");
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_3_hidden_binding_cb, lv_label_3, NULL);
        lv_obj_add_style(lv_label_3, &style_txt_muted, 0);

        lv_obj_t * lv_switch_0 = lv_switch_create(lv_obj_3);
        lv_obj_set_width(lv_switch_0, 48);
        lv_obj_set_height(lv_switch_0, 26);
        lv_obj_bind_checked(lv_switch_0, subject_theme_dark);
        lv_obj_add_style(lv_switch_0, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_0, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_0, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, 96);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_4, 6, 0);
        lv_obj_set_style_pad_all(lv_obj_4, 10, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &style_subtle, 0);
        lv_obj_add_style(lv_obj_4, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_4_style_enabled_cb, lv_obj_4, NULL);
        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_5, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &style_clean, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_4, "LOCK CLOCK FACE");
        lv_obj_add_style(lv_label_4, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_5);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_lv_label_5_text_binding_cb, lv_label_5, NULL);
        lv_obj_add_style(lv_label_5, &style_txt_muted, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_6, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &style_clean, 0);
        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_6, "Editorial", lv_subject_get_int(subject_lock_clock_style) == 0 ? "jet" : "ghost");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_settings_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_1 = pill_button_create(lv_obj_6, "Stacked", lv_subject_get_int(subject_lock_clock_style) == 3 ? "jet" : "ghost");
        pill_button_set_size(pill_button_1, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_1_tone_binding_cb, pill_button_1, NULL);
        lv_obj_add_event_cb(pill_button_1, screen_settings_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_2 = pill_button_create(lv_obj_6, "Dial", lv_subject_get_int(subject_lock_clock_style) == 6 ? "jet" : "ghost");
        pill_button_set_size(pill_button_2, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_2_tone_binding_cb, pill_button_2, NULL);
        lv_obj_add_event_cb(pill_button_2, screen_settings_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_3 = pill_button_create(lv_obj_6, "Solar", lv_subject_get_int(subject_lock_clock_style) == 8 ? "jet" : "ghost");
        pill_button_set_size(pill_button_3, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_3_tone_binding_cb, pill_button_3, NULL);
        lv_obj_add_event_cb(pill_button_3, screen_settings_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_4);
        lv_obj_set_width(lv_obj_7, lv_pct(100));
        lv_obj_set_height(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_7, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_7, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &style_clean, 0);
        lv_obj_t * pill_button_4 = pill_button_create(lv_obj_7, "Metal", lv_subject_get_int(subject_lock_clock_style) == 9 ? "jet" : "ghost");
        pill_button_set_size(pill_button_4, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_4_tone_binding_cb, pill_button_4, NULL);
        lv_obj_add_event_cb(pill_button_4, screen_settings_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_5 = pill_button_create(lv_obj_7, "Rabbit", lv_subject_get_int(subject_lock_clock_style) == 10 ? "jet" : "ghost");
        pill_button_set_size(pill_button_5, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_5_tone_binding_cb, pill_button_5, NULL);
        lv_obj_add_event_cb(pill_button_5, screen_settings_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_6 = pill_button_create(lv_obj_7, "Flip", lv_subject_get_int(subject_lock_clock_style) == 11 ? "jet" : "ghost");
        pill_button_set_size(pill_button_6, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_6_tone_binding_cb, pill_button_6, NULL);
        lv_obj_add_event_cb(pill_button_6, screen_settings_set_subject_cb_7, LV_EVENT_CLICKED, NULL);

        lv_obj_t * pill_button_7 = pill_button_create(lv_obj_7, "Thermal", lv_subject_get_int(subject_lock_clock_style) == 12 ? "jet" : "ghost");
        pill_button_set_size(pill_button_7, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_lock_clock_style, screen_settings_pill_button_7_tone_binding_cb, pill_button_7, NULL);
        lv_obj_add_event_cb(pill_button_7, screen_settings_set_subject_cb_8, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_8, lv_pct(100));
        lv_obj_set_height(lv_obj_8, 52);
        lv_obj_set_flex_flow(lv_obj_8, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_8, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_8, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_8, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_8, 8, 0);
        lv_obj_set_scrollable(lv_obj_8, false);
        lv_obj_add_style(lv_obj_8, &style_subtle, 0);
        lv_obj_add_style(lv_obj_8, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_8_style_enabled_cb, lv_obj_8, NULL);
        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_8);
        lv_obj_set_width(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_9, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_9, 2, 0);
        lv_obj_set_clickable(lv_obj_9, false);
        lv_obj_set_scrollable(lv_obj_9, false);
        lv_obj_add_style(lv_obj_9, &style_clean, 0);
        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_6, "24-Hour Clock");
        lv_obj_add_style(lv_label_6, &style_txt_body, 0);
        lv_obj_add_style(lv_label_6, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_6_style_enabled_cb, lv_label_6, NULL);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_7, "AM/PM vs 24h");
        lv_obj_add_style(lv_label_7, &style_txt_muted, 0);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_8);
        lv_obj_set_width(lv_obj_10, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_10, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_10, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_10, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_10, 8, 0);
        lv_obj_set_clickable(lv_obj_10, false);
        lv_obj_set_scrollable(lv_obj_10, false);
        lv_obj_add_style(lv_obj_10, &style_clean, 0);
        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_8, "ON");
        lv_subject_add_observer_obj(subject_time_24h, screen_settings_lv_label_8_hidden_binding_cb, lv_label_8, NULL);
        lv_obj_add_style(lv_label_8, &style_txt_emerald, 0);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_10);
        lv_label_set_text(lv_label_9, "OFF");
        lv_subject_add_observer_obj(subject_time_24h, screen_settings_lv_label_9_hidden_binding_cb, lv_label_9, NULL);
        lv_obj_add_style(lv_label_9, &style_txt_muted, 0);

        lv_obj_t * lv_switch_1 = lv_switch_create(lv_obj_10);
        lv_obj_set_width(lv_switch_1, 48);
        lv_obj_set_height(lv_switch_1, 26);
        lv_obj_bind_checked(lv_switch_1, subject_time_24h);
        lv_obj_add_style(lv_switch_1, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_1, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_1, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_1, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_tabview_tab_1 = lv_tabview_add_tab(lv_tabview_0, "Sound");
        lv_obj_t * lv_obj_11 = lv_obj_create(lv_tabview_tab_1);
        lv_obj_set_width(lv_obj_11, lv_pct(100));
        lv_obj_set_height(lv_obj_11, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_11, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_11, 10, 0);
        lv_obj_set_style_pad_all(lv_obj_11, 2, 0);
        lv_obj_set_scrollable(lv_obj_11, false);
        lv_obj_add_style(lv_obj_11, &style_clean, 0);
        setting_slider_row_create(lv_obj_11, "Speaker Volume", subject_volume, 0, 100);

        setting_slider_row_create(lv_obj_11, "LCD Backlight", subject_backlight, 10, 100);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_11);
        lv_obj_set_width(lv_obj_12, lv_pct(100));
        lv_obj_set_height(lv_obj_12, 52);
        lv_obj_set_flex_flow(lv_obj_12, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_12, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_12, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_12, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_12, 8, 0);
        lv_obj_set_scrollable(lv_obj_12, false);
        lv_obj_add_style(lv_obj_12, &style_subtle, 0);
        lv_obj_add_style(lv_obj_12, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_12_style_enabled_cb, lv_obj_12, NULL);
        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_12);
        lv_obj_set_width(lv_obj_13, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_13, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_13, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_13, 2, 0);
        lv_obj_set_clickable(lv_obj_13, false);
        lv_obj_set_scrollable(lv_obj_13, false);
        lv_obj_add_style(lv_obj_13, &style_clean, 0);
        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_13);
        lv_label_set_text(lv_label_10, "Mute All");
        lv_obj_add_style(lv_label_10, &style_txt_body, 0);
        lv_obj_add_style(lv_label_10, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_10_style_enabled_cb, lv_label_10, NULL);

        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_13);
        lv_label_set_text(lv_label_11, "Chimes + TTS");
        lv_obj_add_style(lv_label_11, &style_txt_muted, 0);

        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_12);
        lv_obj_set_width(lv_obj_14, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_14, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_14, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_14, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_14, 8, 0);
        lv_obj_set_clickable(lv_obj_14, false);
        lv_obj_set_scrollable(lv_obj_14, false);
        lv_obj_add_style(lv_obj_14, &style_clean, 0);
        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_14);
        lv_label_set_text(lv_label_12, "ON");
        lv_subject_add_observer_obj(subject_muted, screen_settings_lv_label_12_hidden_binding_cb, lv_label_12, NULL);
        lv_obj_add_style(lv_label_12, &style_txt_emerald, 0);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_14);
        lv_label_set_text(lv_label_13, "OFF");
        lv_subject_add_observer_obj(subject_muted, screen_settings_lv_label_13_hidden_binding_cb, lv_label_13, NULL);
        lv_obj_add_style(lv_label_13, &style_txt_muted, 0);

        lv_obj_t * lv_switch_2 = lv_switch_create(lv_obj_14);
        lv_obj_set_width(lv_switch_2, 48);
        lv_obj_set_height(lv_switch_2, 26);
        lv_obj_bind_checked(lv_switch_2, subject_muted);
        lv_obj_add_style(lv_switch_2, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_2, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_2, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_2, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_11);
        lv_obj_set_width(lv_obj_15, lv_pct(100));
        lv_obj_set_height(lv_obj_15, 52);
        lv_obj_set_flex_flow(lv_obj_15, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_15, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_15, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_15, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_15, 8, 0);
        lv_obj_set_scrollable(lv_obj_15, false);
        lv_obj_add_style(lv_obj_15, &style_subtle, 0);
        lv_obj_add_style(lv_obj_15, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_15_style_enabled_cb, lv_obj_15, NULL);
        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_15);
        lv_obj_set_width(lv_obj_16, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_16, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_16, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_16, 2, 0);
        lv_obj_set_clickable(lv_obj_16, false);
        lv_obj_set_scrollable(lv_obj_16, false);
        lv_obj_add_style(lv_obj_16, &style_clean, 0);
        lv_obj_t * lv_label_14 = lv_label_create(lv_obj_16);
        lv_label_set_text(lv_label_14, "Haptics");
        lv_obj_add_style(lv_label_14, &style_txt_body, 0);
        lv_obj_add_style(lv_label_14, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_14_style_enabled_cb, lv_label_14, NULL);

        lv_obj_t * lv_label_15 = lv_label_create(lv_obj_16);
        lv_label_set_text(lv_label_15, "Touch feedback");
        lv_obj_add_style(lv_label_15, &style_txt_muted, 0);

        lv_obj_t * lv_obj_17 = lv_obj_create(lv_obj_15);
        lv_obj_set_width(lv_obj_17, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_17, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_17, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_17, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_17, 8, 0);
        lv_obj_set_clickable(lv_obj_17, false);
        lv_obj_set_scrollable(lv_obj_17, false);
        lv_obj_add_style(lv_obj_17, &style_clean, 0);
        lv_obj_t * lv_label_16 = lv_label_create(lv_obj_17);
        lv_label_set_text(lv_label_16, "ON");
        lv_subject_add_observer_obj(subject_haptics_on, screen_settings_lv_label_16_hidden_binding_cb, lv_label_16, NULL);
        lv_obj_add_style(lv_label_16, &style_txt_emerald, 0);

        lv_obj_t * lv_label_17 = lv_label_create(lv_obj_17);
        lv_label_set_text(lv_label_17, "OFF");
        lv_subject_add_observer_obj(subject_haptics_on, screen_settings_lv_label_17_hidden_binding_cb, lv_label_17, NULL);
        lv_obj_add_style(lv_label_17, &style_txt_muted, 0);

        lv_obj_t * lv_switch_3 = lv_switch_create(lv_obj_17);
        lv_obj_set_width(lv_switch_3, 48);
        lv_obj_set_height(lv_switch_3, 26);
        lv_obj_bind_checked(lv_switch_3, subject_haptics_on);
        lv_obj_add_style(lv_switch_3, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_3, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_3, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_3, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_tabview_tab_2 = lv_tabview_add_tab(lv_tabview_0, "System");
        lv_obj_t * lv_obj_18 = lv_obj_create(lv_tabview_tab_2);
        lv_obj_set_width(lv_obj_18, lv_pct(100));
        lv_obj_set_height(lv_obj_18, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_18, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_18, 8, 0);
        lv_obj_set_style_pad_all(lv_obj_18, 2, 0);
        lv_obj_set_scrollable(lv_obj_18, false);
        lv_obj_add_style(lv_obj_18, &style_clean, 0);
        lv_obj_t * lv_obj_19 = lv_obj_create(lv_obj_18);
        lv_obj_set_width(lv_obj_19, lv_pct(100));
        lv_obj_set_height(lv_obj_19, 52);
        lv_obj_set_flex_flow(lv_obj_19, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_19, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_19, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_19, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_19, 8, 0);
        lv_obj_set_scrollable(lv_obj_19, false);
        lv_obj_add_style(lv_obj_19, &style_subtle, 0);
        lv_obj_add_style(lv_obj_19, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_19_style_enabled_cb, lv_obj_19, NULL);
        lv_obj_t * lv_label_18 = lv_label_create(lv_obj_19);
        lv_label_set_text(lv_label_18, "Wi-Fi 6");
        lv_obj_add_style(lv_label_18, &style_txt_body, 0);
        lv_obj_add_style(lv_label_18, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_18_style_enabled_cb, lv_label_18, NULL);

        lv_obj_t * lv_obj_20 = lv_obj_create(lv_obj_19);
        lv_obj_set_width(lv_obj_20, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_20, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_20, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_20, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_20, 8, 0);
        lv_obj_set_clickable(lv_obj_20, false);
        lv_obj_set_scrollable(lv_obj_20, false);
        lv_obj_add_style(lv_obj_20, &style_clean, 0);
        lv_obj_t * lv_label_19 = lv_label_create(lv_obj_20);
        lv_label_set_text(lv_label_19, "ON");
        lv_subject_add_observer_obj(subject_wifi_on, screen_settings_lv_label_19_hidden_binding_cb, lv_label_19, NULL);
        lv_obj_add_style(lv_label_19, &style_txt_emerald, 0);

        lv_obj_t * lv_label_20 = lv_label_create(lv_obj_20);
        lv_label_set_text(lv_label_20, "OFF");
        lv_subject_add_observer_obj(subject_wifi_on, screen_settings_lv_label_20_hidden_binding_cb, lv_label_20, NULL);
        lv_obj_add_style(lv_label_20, &style_txt_muted, 0);

        lv_obj_t * lv_switch_4 = lv_switch_create(lv_obj_20);
        lv_obj_set_width(lv_switch_4, 48);
        lv_obj_set_height(lv_switch_4, 26);
        lv_obj_bind_checked(lv_switch_4, subject_wifi_on);
        lv_obj_add_style(lv_switch_4, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_4, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_4, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_4, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_21 = lv_obj_create(lv_obj_18);
        lv_obj_set_width(lv_obj_21, lv_pct(100));
        lv_obj_set_height(lv_obj_21, 52);
        lv_obj_set_flex_flow(lv_obj_21, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_21, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_21, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_21, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_21, 8, 0);
        lv_obj_set_scrollable(lv_obj_21, false);
        lv_obj_add_style(lv_obj_21, &style_subtle, 0);
        lv_obj_add_style(lv_obj_21, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_21_style_enabled_cb, lv_obj_21, NULL);
        lv_obj_t * lv_label_21 = lv_label_create(lv_obj_21);
        lv_label_set_text(lv_label_21, "Bluetooth LE");
        lv_obj_add_style(lv_label_21, &style_txt_body, 0);
        lv_obj_add_style(lv_label_21, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_21_style_enabled_cb, lv_label_21, NULL);

        lv_obj_t * lv_obj_22 = lv_obj_create(lv_obj_21);
        lv_obj_set_width(lv_obj_22, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_22, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_22, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_22, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_22, 8, 0);
        lv_obj_set_clickable(lv_obj_22, false);
        lv_obj_set_scrollable(lv_obj_22, false);
        lv_obj_add_style(lv_obj_22, &style_clean, 0);
        lv_obj_t * lv_label_22 = lv_label_create(lv_obj_22);
        lv_label_set_text(lv_label_22, "ON");
        lv_subject_add_observer_obj(subject_ble_on, screen_settings_lv_label_22_hidden_binding_cb, lv_label_22, NULL);
        lv_obj_add_style(lv_label_22, &style_txt_emerald, 0);

        lv_obj_t * lv_label_23 = lv_label_create(lv_obj_22);
        lv_label_set_text(lv_label_23, "OFF");
        lv_subject_add_observer_obj(subject_ble_on, screen_settings_lv_label_23_hidden_binding_cb, lv_label_23, NULL);
        lv_obj_add_style(lv_label_23, &style_txt_muted, 0);

        lv_obj_t * lv_switch_5 = lv_switch_create(lv_obj_22);
        lv_obj_set_width(lv_switch_5, 48);
        lv_obj_set_height(lv_switch_5, 26);
        lv_obj_bind_checked(lv_switch_5, subject_ble_on);
        lv_obj_add_style(lv_switch_5, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_5, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_5, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_5, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_23 = lv_obj_create(lv_obj_18);
        lv_obj_set_width(lv_obj_23, lv_pct(100));
        lv_obj_set_height(lv_obj_23, 52);
        lv_obj_set_flex_flow(lv_obj_23, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_23, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_23, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_23, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_23, 12, 0);
        lv_obj_set_scrollable(lv_obj_23, false);
        lv_obj_add_style(lv_obj_23, &style_subtle, 0);
        lv_obj_add_style(lv_obj_23, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_23_style_enabled_cb, lv_obj_23, NULL);
        lv_obj_t * lv_label_24 = lv_label_create(lv_obj_23);
        lv_label_set_text(lv_label_24, "Session");
        lv_obj_add_style(lv_label_24, &style_txt_body, 0);
        lv_obj_add_style(lv_label_24, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_24_style_enabled_cb, lv_label_24, NULL);

        lv_obj_t * lv_obj_24 = lv_obj_create(lv_obj_23);
        lv_obj_set_width(lv_obj_24, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_24, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_24, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_24, 6, 0);
        lv_obj_set_scrollable(lv_obj_24, false);
        lv_obj_add_style(lv_obj_24, &style_clean, 0);
        lv_obj_t * pill_button_8 = pill_button_create(lv_obj_24, "Lock", "jet");
        pill_button_set_size(pill_button_8, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_8, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 240, 0);

        lv_obj_t * pill_button_9 = pill_button_create(lv_obj_24, "Reset", "coral");
        pill_button_set_size(pill_button_9, PILL_BUTTON_SIZE_SM);
        lv_obj_add_screen_load_event(pill_button_9, LV_EVENT_CLICKED, screen_confirm, LV_SCREEN_LOAD_ANIM_FADE_IN, 200, 0);

        lv_obj_t * lv_obj_25 = lv_obj_create(lv_obj_18);
        lv_obj_set_width(lv_obj_25, lv_pct(100));
        lv_obj_set_height(lv_obj_25, 66);
        lv_obj_set_flex_flow(lv_obj_25, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(lv_obj_25, 10, 0);
        lv_obj_set_style_pad_row(lv_obj_25, 4, 0);
        lv_obj_set_scrollable(lv_obj_25, false);
        lv_obj_add_style(lv_obj_25, &style_subtle, 0);
        lv_obj_add_style(lv_obj_25, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_25_style_enabled_cb, lv_obj_25, NULL);
        lv_obj_t * lv_label_25 = lv_label_create(lv_obj_25);
        lv_label_set_text(lv_label_25, "TUYA HOME OS");
        lv_obj_add_style(lv_label_25, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_26 = lv_label_create(lv_obj_25);
        lv_label_set_text(lv_label_26, "LVGL Pro 9.6 XML UI • T5-AI 480MHz • 8MB PSRAM");
        lv_obj_add_style(lv_label_26, &style_txt_muted, 0);

        lv_obj_t * lv_tabview_tab_3 = lv_tabview_add_tab(lv_tabview_0, "A11y");
        lv_obj_t * lv_obj_26 = lv_obj_create(lv_tabview_tab_3);
        lv_obj_set_width(lv_obj_26, lv_pct(100));
        lv_obj_set_height(lv_obj_26, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_26, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_26, 8, 0);
        lv_obj_set_style_pad_all(lv_obj_26, 2, 0);
        lv_obj_set_scrollable(lv_obj_26, false);
        lv_obj_add_style(lv_obj_26, &style_clean, 0);
        lv_obj_t * lv_obj_27 = lv_obj_create(lv_obj_26);
        lv_obj_set_width(lv_obj_27, lv_pct(100));
        lv_obj_set_height(lv_obj_27, 52);
        lv_obj_set_flex_flow(lv_obj_27, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_27, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_27, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_27, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_27, 8, 0);
        lv_obj_set_scrollable(lv_obj_27, false);
        lv_obj_add_style(lv_obj_27, &style_subtle, 0);
        lv_obj_add_style(lv_obj_27, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_27_style_enabled_cb, lv_obj_27, NULL);
        lv_obj_t * lv_obj_28 = lv_obj_create(lv_obj_27);
        lv_obj_set_width(lv_obj_28, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_28, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_28, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_28, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_28, 10, 0);
        lv_obj_set_clickable(lv_obj_28, false);
        lv_obj_set_scrollable(lv_obj_28, false);
        lv_obj_add_style(lv_obj_28, &style_clean, 0);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_28);
        lv_image_set_src(lv_image_0, icon_sun);
        lv_obj_set_width(lv_image_0, 18);
        lv_obj_set_height(lv_image_0, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_0, COL_OCHRE, 0);

        lv_obj_t * lv_obj_29 = lv_obj_create(lv_obj_28);
        lv_obj_set_width(lv_obj_29, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_29, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_29, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_29, 2, 0);
        lv_obj_set_clickable(lv_obj_29, false);
        lv_obj_set_scrollable(lv_obj_29, false);
        lv_obj_add_style(lv_obj_29, &style_clean, 0);
        lv_obj_t * lv_label_27 = lv_label_create(lv_obj_29);
        lv_label_set_text(lv_label_27, "Reduce Motion");
        lv_obj_add_style(lv_label_27, &style_txt_body, 0);
        lv_obj_add_style(lv_label_27, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_27_style_enabled_cb, lv_label_27, NULL);

        lv_obj_t * lv_label_28 = lv_label_create(lv_obj_29);
        lv_label_set_text(lv_label_28, "Calms ambient timelines");
        lv_obj_add_style(lv_label_28, &style_txt_muted, 0);

        lv_obj_t * lv_obj_30 = lv_obj_create(lv_obj_27);
        lv_obj_set_width(lv_obj_30, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_30, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_30, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_30, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_30, 8, 0);
        lv_obj_set_clickable(lv_obj_30, false);
        lv_obj_set_scrollable(lv_obj_30, false);
        lv_obj_add_style(lv_obj_30, &style_clean, 0);
        lv_obj_t * lv_label_29 = lv_label_create(lv_obj_30);
        lv_label_set_text(lv_label_29, "ON");
        lv_subject_add_observer_obj(subject_reduce_motion, screen_settings_lv_label_29_hidden_binding_cb, lv_label_29, NULL);
        lv_obj_add_style(lv_label_29, &style_txt_emerald, 0);

        lv_obj_t * lv_label_30 = lv_label_create(lv_obj_30);
        lv_label_set_text(lv_label_30, "OFF");
        lv_subject_add_observer_obj(subject_reduce_motion, screen_settings_lv_label_30_hidden_binding_cb, lv_label_30, NULL);
        lv_obj_add_style(lv_label_30, &style_txt_muted, 0);

        lv_obj_t * lv_switch_6 = lv_switch_create(lv_obj_30);
        lv_obj_set_width(lv_switch_6, 48);
        lv_obj_set_height(lv_switch_6, 26);
        lv_obj_bind_checked(lv_switch_6, subject_reduce_motion);
        lv_obj_add_style(lv_switch_6, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_6, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_6, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_6, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_31 = lv_obj_create(lv_obj_26);
        lv_obj_set_width(lv_obj_31, lv_pct(100));
        lv_obj_set_height(lv_obj_31, 52);
        lv_obj_set_flex_flow(lv_obj_31, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_31, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_31, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_left(lv_obj_31, 12, 0);
        lv_obj_set_style_pad_right(lv_obj_31, 8, 0);
        lv_obj_set_scrollable(lv_obj_31, false);
        lv_obj_add_style(lv_obj_31, &style_subtle, 0);
        lv_obj_add_style(lv_obj_31, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_31_style_enabled_cb, lv_obj_31, NULL);
        lv_obj_t * lv_obj_32 = lv_obj_create(lv_obj_31);
        lv_obj_set_width(lv_obj_32, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_32, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_32, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_32, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_32, 10, 0);
        lv_obj_set_clickable(lv_obj_32, false);
        lv_obj_set_scrollable(lv_obj_32, false);
        lv_obj_add_style(lv_obj_32, &style_clean, 0);
        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_32);
        lv_image_set_src(lv_image_1, icon_file_text);
        lv_obj_set_width(lv_image_1, 18);
        lv_obj_set_height(lv_image_1, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_1, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_1, COL_COBALT, 0);

        lv_obj_t * lv_obj_33 = lv_obj_create(lv_obj_32);
        lv_obj_set_width(lv_obj_33, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_33, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_33, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_33, 2, 0);
        lv_obj_set_clickable(lv_obj_33, false);
        lv_obj_set_scrollable(lv_obj_33, false);
        lv_obj_add_style(lv_obj_33, &style_clean, 0);
        lv_obj_t * lv_label_31 = lv_label_create(lv_obj_33);
        lv_label_set_text(lv_label_31, "Larger Text");
        lv_obj_add_style(lv_label_31, &style_txt_body, 0);
        lv_obj_add_style(lv_label_31, &style_txt_dark, 0);
        screen_settings_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_label_31_style_enabled_cb, lv_label_31, NULL);

        lv_obj_t * lv_label_32 = lv_label_create(lv_obj_33);
        lv_label_set_text(lv_label_32, "Boosts body size");
        lv_obj_add_style(lv_label_32, &style_txt_muted, 0);

        lv_obj_t * lv_obj_34 = lv_obj_create(lv_obj_31);
        lv_obj_set_width(lv_obj_34, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_34, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_34, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_34, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_34, 8, 0);
        lv_obj_set_clickable(lv_obj_34, false);
        lv_obj_set_scrollable(lv_obj_34, false);
        lv_obj_add_style(lv_obj_34, &style_clean, 0);
        lv_obj_t * lv_label_33 = lv_label_create(lv_obj_34);
        lv_label_set_text(lv_label_33, "ON");
        lv_subject_add_observer_obj(subject_large_text, screen_settings_lv_label_33_hidden_binding_cb, lv_label_33, NULL);
        lv_obj_add_style(lv_label_33, &style_txt_emerald, 0);

        lv_obj_t * lv_label_34 = lv_label_create(lv_obj_34);
        lv_label_set_text(lv_label_34, "OFF");
        lv_subject_add_observer_obj(subject_large_text, screen_settings_lv_label_34_hidden_binding_cb, lv_label_34, NULL);
        lv_obj_add_style(lv_label_34, &style_txt_muted, 0);

        lv_obj_t * lv_switch_7 = lv_switch_create(lv_obj_34);
        lv_obj_set_width(lv_switch_7, 48);
        lv_obj_set_height(lv_switch_7, 26);
        lv_obj_bind_checked(lv_switch_7, subject_large_text);
        lv_obj_add_style(lv_switch_7, &style_switch_track, 0);
        lv_obj_add_style(lv_switch_7, &style_switch_track_on, LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_7, &style_switch_track_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(lv_switch_7, &style_switch_knob, LV_PART_KNOB);

        lv_obj_t * lv_obj_35 = lv_obj_create(lv_obj_26);
        lv_obj_set_width(lv_obj_35, lv_pct(100));
        lv_obj_set_height(lv_obj_35, 64);
        lv_obj_set_flex_flow(lv_obj_35, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(lv_obj_35, 10, 0);
        lv_obj_set_style_pad_row(lv_obj_35, 2, 0);
        lv_obj_set_scrollable(lv_obj_35, false);
        lv_obj_add_style(lv_obj_35, &style_subtle, 0);
        lv_obj_add_style(lv_obj_35, &style_subtle_dark, 0);
        screen_settings_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_settings_lv_obj_35_style_enabled_cb, lv_obj_35, NULL);
        lv_obj_t * lv_label_35 = lv_label_create(lv_obj_35);
        lv_label_set_text(lv_label_35, "CONTRAST");
        lv_obj_add_style(lv_label_35, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_36 = lv_label_create(lv_obj_35);
        lv_label_set_text(lv_label_36, "Body text stays at 4.5:1 on both themes; captions are decorative only.");
        lv_obj_add_style(lv_label_36, &style_txt_muted, 0);

        the_root = screen_settings;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_settings_screen_settings_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_theme_dark) == 0);
}

static void screen_settings_lv_label_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_theme_dark) != 0);
}

static void screen_settings_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_5_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s", "FACE ", (int)((lv_subject_get_int(subject_lock_clock_style) + 1)), " / 8");
    lv_label_set_text(obj, eval_buf_1);
}

static void screen_settings_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 0 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 0);
}

static void screen_settings_pill_button_1_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 3 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 3);
}

static void screen_settings_pill_button_2_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 6 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 6);
}

static void screen_settings_pill_button_3_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 8 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 8);
}

static void screen_settings_pill_button_4_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 9 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 9);
}

static void screen_settings_pill_button_5_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 10 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 10);
}

static void screen_settings_pill_button_6_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 11 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 11);
}

static void screen_settings_pill_button_7_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_lock_clock_style) == 12 ? "jet" : "ghost");
}

static void screen_settings_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_lock_clock_style, 12);
}

static void screen_settings_lv_obj_8_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_8_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_time_24h) == 0);
}

static void screen_settings_lv_label_9_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_time_24h) != 0);
}

static void screen_settings_lv_obj_12_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_10_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_12_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_muted) == 0);
}

static void screen_settings_lv_label_13_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_muted) != 0);
}

static void screen_settings_lv_obj_15_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_14_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_16_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_haptics_on) == 0);
}

static void screen_settings_lv_label_17_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_haptics_on) != 0);
}

static void screen_settings_lv_obj_19_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_18_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_19_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_wifi_on) == 0);
}

static void screen_settings_lv_label_20_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_wifi_on) != 0);
}

static void screen_settings_lv_obj_21_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_21_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_22_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_ble_on) == 0);
}

static void screen_settings_lv_label_23_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_ble_on) != 0);
}

static void screen_settings_lv_obj_23_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_24_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_obj_25_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_obj_27_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_27_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_29_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_reduce_motion) == 0);
}

static void screen_settings_lv_label_30_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_reduce_motion) != 0);
}

static void screen_settings_lv_obj_31_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_31_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_settings_lv_label_33_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_large_text) == 0);
}

static void screen_settings_lv_label_34_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_large_text) != 0);
}

static void screen_settings_lv_obj_35_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_settings_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

