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
static lv_style_t * screen_notes_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_notes_screen_notes_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_notes_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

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
        top_bar_create(screen_notes, "Notes & Dispatch", "SYNC");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_notes);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 372);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, true);
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        note_card_create(lv_obj_0, "Tuya T5-AI Pinout", "GPIO 4, 7, 12 LEDs • GPIO 15 PWM RGB", "Today");

        note_card_create(lv_obj_0, "LVGL 9.6 CLI Build", "Run lvglpro validate . then generate .", "Dec 09");

        news_dispatch_card_create(lv_obj_0, "HARDWARE • 3 MIN", "Edge AI Chips Shrink to 480MHz Cortex-M33");

        news_dispatch_card_create(lv_obj_0, "DESIGN • 4 MIN", "Ordered Bayer Halftone on RGB565 Displays");

        lv_obj_t * lv_textarea_0 = lv_textarea_create(lv_obj_0);
        lv_obj_set_width(lv_textarea_0, lv_pct(100));
        lv_obj_set_height(lv_textarea_0, 78);
        lv_textarea_set_placeholder_text(lv_textarea_0, "Quick scratchpad note...");
        lv_obj_set_style_radius(lv_textarea_0, RADIUS_MD, 0);
        lv_obj_add_style(lv_textarea_0, &style_card, 0);
        lv_obj_add_style(lv_textarea_0, &style_card_dark, 0);
        screen_notes_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_notes_lv_textarea_0_style_enabled_cb, lv_textarea_0, NULL);

        nav_strip_create(screen_notes);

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

static void screen_notes_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_notes_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

