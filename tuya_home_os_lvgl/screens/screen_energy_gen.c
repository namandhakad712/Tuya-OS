/**
 * @file screen_energy_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_energy_gen.h"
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

static lv_style_t * screen_energy_style_scr_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * screen_energy_style_card_dark_ref; /* set in create(), read by a binding callback */
static void screen_energy_screen_energy_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void screen_energy_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_energy_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`screen_energy` is already initialized as a permanent screen. Returning with no change.");
        return screen_energy;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * screen_energy = screen_energy;
        lv_obj_set_name_static(screen_energy, "screen_energy_#");
        lv_obj_set_name(screen_energy, "screen_energy");
        lv_obj_set_flex_flow(screen_energy, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(screen_energy, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(screen_energy, false);

        lv_obj_add_style(screen_energy, &style_scr, 0);
        lv_obj_add_style(screen_energy, &style_scr_dark, 0);
        screen_energy_style_scr_dark_ref = &style_scr_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_energy_screen_energy_style_enabled_cb, screen_energy, NULL);
        top_bar_create(screen_energy, "Energy", "NO METER");

        empty_state_create(screen_energy, icon_zap, "No power meter bound", "Bind a metering DP or a solar input; this screen stays empty until real watts exist.");

        lv_obj_t * lv_obj_0 = lv_obj_create(screen_energy);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 190);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(lv_obj_0, 10, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 6, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        screen_energy_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, screen_energy_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "POWER DRAW • 24H");
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "—");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(lv_label_1, COL_MUTED_LIGHT, 0);
        lv_obj_set_style_text_font(lv_label_1, font_serif_32, 0);

        lv_obj_t * lv_scale_0 = lv_scale_create(lv_obj_0);
        lv_obj_set_width(lv_scale_0, lv_pct(100));
        lv_obj_set_flex_grow(lv_scale_0, 1);
        lv_scale_set_mode(lv_scale_0, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
        lv_scale_set_total_tick_count(lv_scale_0, 5);
        lv_scale_set_major_tick_every(lv_scale_0, 1);
        lv_scale_set_label_show(lv_scale_0, true);
        static const char *lv_scale_0_text_src_0[] = {"00", "06", "12", "18", "24", NULL};
        lv_scale_set_text_src(lv_scale_0, lv_scale_0_text_src_0);
        lv_obj_set_style_line_width(lv_scale_0, 1, 0);
        lv_obj_set_style_line_color(lv_scale_0, COL_BORDER_LIGHT, 0);
        lv_obj_set_style_text_font(lv_scale_0, font_micro, LV_PART_INDICATOR);
        lv_obj_set_style_text_color(lv_scale_0, COL_MUTED_LIGHT, LV_PART_INDICATOR);

        lv_obj_t * lv_label_2 = lv_label_create(screen_energy);
        lv_label_set_text(lv_label_2, "Charts render only after a data source is connected — no invented numbers.");
        lv_obj_add_style(lv_label_2, &style_txt_muted, 0);

        the_root = screen_energy;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void screen_energy_screen_energy_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_energy_style_scr_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void screen_energy_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, screen_energy_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

