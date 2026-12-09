/**
 * @file matrix_equalizer_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "matrix_equalizer_gen.h"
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

static lv_style_t * matrix_equalizer_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * matrix_equalizer_style_txt_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * matrix_equalizer_style_eq_track_dark_ref; /* set in create(), read by a binding callback */
static void matrix_equalizer_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_bar_7_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * matrix_equalizer_create(lv_obj_t * parent, const char * title, lv_subject_t * level_subj)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_eq_track;
    static lv_style_t style_eq_track_dark;
    static lv_style_t style_eq_fill;
    static lv_style_t style_eq_fill_hot;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_eq_track);
        lv_style_init(&style_eq_track_dark);
        lv_style_init(&style_eq_fill);
        lv_style_init(&style_eq_fill_hot);

        lv_style_set_bg_color(&style_eq_track, COL_SUBTLE_LIGHT);
        lv_style_set_bg_opa(&style_eq_track, (255 * 100 / 100));
        lv_style_set_radius(&style_eq_track, 2);
        lv_style_set_border_width(&style_eq_track, 0);
        lv_style_set_bg_color(&style_eq_track_dark, COL_SUBTLE_DARK);
        lv_style_set_bg_color(&style_eq_fill, COL_COBALT);
        lv_style_set_radius(&style_eq_fill, 2);
        lv_style_set_bg_color(&style_eq_fill_hot, COL_CORAL);
        lv_style_set_radius(&style_eq_fill_hot, 2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "matrix_equalizer_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        matrix_equalizer_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, title);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        matrix_equalizer_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 2, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_label_bind_text(lv_label_1, level_subj, NULL);
        lv_obj_add_style(lv_label_1, &style_txt_cobalt, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_2, "%");
        lv_obj_add_style(lv_label_2, &style_txt_muted, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, 26);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_3, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &style_clean, 0);
        lv_obj_t * lv_bar_0 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_0, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_0, 28);
        lv_obj_set_height(lv_bar_0, 8);
        lv_bar_set_min_value(lv_bar_0, 0);
        lv_bar_set_max_value(lv_bar_0, 12);
        lv_bar_bind_value(lv_bar_0, level_subj);
        lv_obj_set_clickable(lv_bar_0, false);
        lv_obj_add_style(lv_bar_0, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_0, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_0_style_enabled_cb, lv_bar_0, NULL);
        lv_obj_add_style(lv_bar_0, &style_eq_fill, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_1 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_1, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_1, 28);
        lv_obj_set_height(lv_bar_1, 11);
        lv_bar_set_min_value(lv_bar_1, 0);
        lv_bar_set_max_value(lv_bar_1, 25);
        lv_bar_bind_value(lv_bar_1, level_subj);
        lv_obj_set_clickable(lv_bar_1, false);
        lv_obj_add_style(lv_bar_1, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_1, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_1_style_enabled_cb, lv_bar_1, NULL);
        lv_obj_add_style(lv_bar_1, &style_eq_fill, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_2 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_2, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_2, 28);
        lv_obj_set_height(lv_bar_2, 14);
        lv_bar_set_min_value(lv_bar_2, 0);
        lv_bar_set_max_value(lv_bar_2, 37);
        lv_bar_bind_value(lv_bar_2, level_subj);
        lv_obj_set_clickable(lv_bar_2, false);
        lv_obj_add_style(lv_bar_2, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_2, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_2_style_enabled_cb, lv_bar_2, NULL);
        lv_obj_add_style(lv_bar_2, &style_eq_fill, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_3 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_3, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_3, 28);
        lv_obj_set_height(lv_bar_3, 17);
        lv_bar_set_min_value(lv_bar_3, 0);
        lv_bar_set_max_value(lv_bar_3, 50);
        lv_bar_bind_value(lv_bar_3, level_subj);
        lv_obj_set_clickable(lv_bar_3, false);
        lv_obj_add_style(lv_bar_3, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_3, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_3_style_enabled_cb, lv_bar_3, NULL);
        lv_obj_add_style(lv_bar_3, &style_eq_fill, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_4 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_4, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_4, 28);
        lv_obj_set_height(lv_bar_4, 20);
        lv_bar_set_min_value(lv_bar_4, 0);
        lv_bar_set_max_value(lv_bar_4, 62);
        lv_bar_bind_value(lv_bar_4, level_subj);
        lv_obj_set_clickable(lv_bar_4, false);
        lv_obj_add_style(lv_bar_4, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_4, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_4_style_enabled_cb, lv_bar_4, NULL);
        lv_obj_add_style(lv_bar_4, &style_eq_fill, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_5 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_5, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_5, 28);
        lv_obj_set_height(lv_bar_5, 22);
        lv_bar_set_min_value(lv_bar_5, 0);
        lv_bar_set_max_value(lv_bar_5, 75);
        lv_bar_bind_value(lv_bar_5, level_subj);
        lv_obj_set_clickable(lv_bar_5, false);
        lv_obj_add_style(lv_bar_5, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_5, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_5_style_enabled_cb, lv_bar_5, NULL);
        lv_obj_add_style(lv_bar_5, &style_eq_fill, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_6 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_6, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_6, 28);
        lv_obj_set_height(lv_bar_6, 24);
        lv_bar_set_min_value(lv_bar_6, 0);
        lv_bar_set_max_value(lv_bar_6, 87);
        lv_bar_bind_value(lv_bar_6, level_subj);
        lv_obj_set_clickable(lv_bar_6, false);
        lv_obj_add_style(lv_bar_6, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_6, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_6_style_enabled_cb, lv_bar_6, NULL);
        lv_obj_add_style(lv_bar_6, &style_eq_fill_hot, LV_PART_INDICATOR);

        lv_obj_t * lv_bar_7 = lv_bar_create(lv_obj_3);
        lv_bar_set_orientation(lv_bar_7, LV_BAR_ORIENTATION_VERTICAL);
        lv_obj_set_width(lv_bar_7, 28);
        lv_obj_set_height(lv_bar_7, 26);
        lv_bar_set_min_value(lv_bar_7, 0);
        lv_bar_set_max_value(lv_bar_7, 95);
        lv_bar_bind_value(lv_bar_7, level_subj);
        lv_obj_set_clickable(lv_bar_7, false);
        lv_obj_add_style(lv_bar_7, &style_eq_track, 0);
        lv_obj_add_style(lv_bar_7, &style_eq_track_dark, 0);
        matrix_equalizer_style_eq_track_dark_ref = &style_eq_track_dark;
        lv_subject_add_observer_obj(subject_theme_dark, matrix_equalizer_lv_bar_7_style_enabled_cb, lv_bar_7, NULL);
        lv_obj_add_style(lv_bar_7, &style_eq_fill_hot, LV_PART_INDICATOR);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void matrix_equalizer_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void matrix_equalizer_lv_bar_7_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, matrix_equalizer_style_eq_track_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

