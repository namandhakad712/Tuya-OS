/**
 * @file screen_notes_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_notes_gen.h"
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

static lv_style_t * screen_notes_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_notes_style_txt_caption_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_notes_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_notes_screen_notes_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_pill_button_0_label_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_set_subject_cb(lv_event_t * e);
static void screen_notes_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_notes_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_notes` is already initialized as a permanent screen. Returning with no change.");
        return screen_notes;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_notes = screen_notes;
        lv_obj_set_name_static(screen_notes, "screen_notes_#");
        lv_obj_set_name(screen_notes, "screen_notes");
        lv_obj_set_flex_flow(screen_notes, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_notes, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_notes, false);

        lv_obj_add_style(screen_notes, &style_scr, 0);
        lv_obj_add_style(screen_notes, &style_scr_dark, 0);
        screen_notes_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_notes_screen_notes_style_enabled_cb, screen_notes, NULL);
        top_bar_create(screen_notes, "Scratchpad", "LOCAL");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_notes);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "TYPE OR DICTATE");
        lv_obj_add_style(lv_label_0, &style_txt_caption, 0);
        lv_obj_add_style(lv_label_0, &style_txt_caption_dark, 0);
        screen_notes_style_txt_caption_dark_ref = &style_txt_caption_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_notes_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * pill_button_0 = pill_button_create(lv_obj_0, lv_subject_get_int(subject_notes_dictating) == 1 ? "Stop" : "Dictate", lv_subject_get_int(subject_notes_dictating) == 1 ? "coral" : "jet");
        pill_button_set_size(pill_button_0, PILL_BUTTON_SIZE_SM);
        lv_subject_add_observer_obj(subject_notes_dictating, screen_notes_pill_button_0_label_binding_cb, pill_button_0, NULL);
        lv_subject_add_observer_obj(subject_notes_dictating, screen_notes_pill_button_0_tone_binding_cb, pill_button_0, NULL);
        lv_obj_add_event_cb(pill_button_0, screen_notes_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_textarea_0 = lv_textarea_create(screen_notes);
        lv_obj_set_width(lv_textarea_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_textarea_0, 1);
        lv_textarea_set_placeholder_text(lv_textarea_0, "Type here, or tap Dictate and speak into the T5 mic...");
        lv_obj_set_style_radius(lv_textarea_0, RADIUS_CARD, 0);
        lv_obj_set_style_pad_all(lv_textarea_0, 12, 0);
        lv_obj_add_style(lv_textarea_0, &style_card, 0);
        lv_obj_add_style(lv_textarea_0, &style_card_dark, 0);
        screen_notes_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_notes_lv_textarea_0_style_enabled_cb, lv_textarea_0, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(screen_notes);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 64);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_1, 6, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_subject_add_observer_obj(subject_notes_dictating, screen_notes_lv_obj_1_hidden_binding_cb, lv_obj_1, NULL);
        lv_obj_add_style(lv_obj_1, &style_card, 0);
        lv_obj_add_style(lv_obj_1, &style_card_dark, 0);
        screen_notes_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_notes_lv_obj_1_style_enabled_cb, lv_obj_1, NULL);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_1);
        lv_image_set_src(lv_image_0, icon_mic);
        lv_obj_set_width(lv_image_0, 18);
        lv_obj_set_height(lv_image_0, 18);
        lv_obj_set_style_image_recolor_opa(lv_image_0, (255 * 100 / 100), 0);
        lv_obj_set_style_image_recolor(lv_image_0, COL_CORAL, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, 4);
        lv_obj_set_height(lv_obj_2, 14);
        lv_obj_set_style_radius(lv_obj_2, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_2, COL_CORAL, 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_3, 4);
        lv_obj_set_height(lv_obj_3, 22);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COL_CORAL, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 80 / 100), 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_4, 4);
        lv_obj_set_height(lv_obj_4, 10);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COL_CORAL, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_5, 4);
        lv_obj_set_height(lv_obj_5, 26);
        lv_obj_set_style_radius(lv_obj_5, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_5, COL_CORAL, 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 70 / 100), 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_6, 4);
        lv_obj_set_height(lv_obj_6, 16);
        lv_obj_set_style_radius(lv_obj_6, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_6, COL_CORAL, 0);
        lv_obj_set_style_bg_opa(lv_obj_6, (255 * 90 / 100), 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "LISTENING");
        lv_obj_add_style(lv_label_1, &style_txt_muted, 0);

        lv_obj_t * lv_label_2 = lv_label_create(screen_notes);
        lv_label_set_text(lv_label_2, "Speech-to-text runs on the bridge; notes stay on the board.");
        lv_obj_add_style(lv_label_2, &style_txt_muted, 0);

        the_root = screen_notes;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_notes_screen_notes_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_notes_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_notes_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_notes_style_txt_caption_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_notes_pill_button_0_label_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_label(obj, lv_subject_get_int(subject_notes_dictating) == 1 ? "Stop" : "Dictate");
}

static void screen_notes_pill_button_0_tone_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    pill_button_set_tone(obj, lv_subject_get_int(subject_notes_dictating) == 1 ? "coral" : "jet");
}

static void screen_notes_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_notes_dictating, !lv_subject_get_int(subject_notes_dictating));
}

static void screen_notes_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_notes_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_notes_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_notes_dictating) == 0);
}

static void screen_notes_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_notes_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

