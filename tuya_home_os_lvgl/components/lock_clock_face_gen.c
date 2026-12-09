/**
 * @file lock_clock_face_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "lock_clock_face_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * face;
} lock_clock_face_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t lock_clock_face_get_instance_event;
static void lock_clock_face_get_instance_cb(lv_event_t * e);
static lock_clock_face_t * lock_clock_face_get_instance(lv_obj_t * obj);
static void lock_clock_face_destroy_instance(lock_clock_face_t * inst);
static void lock_clock_face_delete_cb(lv_event_t * e);
static void lock_clock_face_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_5_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_6_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_7_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_8_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_7_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_13_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_8_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_14_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_15_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_10_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_18_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_19_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_11_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_12_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_20_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_label_21_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_20_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_21_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_22_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_23_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_24_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void lock_clock_face_lv_obj_25_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lock_clock_face_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(lock_clock_face_get_instance_event == 0) lock_clock_face_get_instance_event = lv_event_register_id();
    lock_clock_face_t * inst = lv_malloc(sizeof(lock_clock_face_t));
    lv_memzero(inst, sizeof(lock_clock_face_t));
    inst->face = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->face, LOCK_CLOCK_FACE_FACE_EDITORIAL);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "lock_clock_face_#");
        lv_obj_add_event_cb(lv_obj_0, lock_clock_face_get_instance_cb, lock_clock_face_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 8, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_1_hidden_binding_cb, lv_obj_1, inst);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_style_text_color(lv_label_1, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_1, font_serif_64, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 8, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_3, 24);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_3, COL_BLACK, 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 55 / 100), 0);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 1, 0);
        lv_obj_set_style_border_color(lv_obj_3, COL_WHITE, 0);
        lv_obj_set_style_border_opa(lv_obj_3, (255 * 25 / 100), 0);
        lv_obj_set_style_pad_left(lv_obj_3, 10, 0);
        lv_obj_set_style_pad_right(lv_obj_3, 10, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_3);
        lv_subject_add_observer_obj(subject_pomo_min, lock_clock_face_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_add_style(lv_label_2, &style_txt_white, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_4, 24);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_4, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_bg_color(lv_obj_4, COL_BLACK, 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 55 / 100), 0);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 1, 0);
        lv_obj_set_style_border_color(lv_obj_4, COL_WHITE, 0);
        lv_obj_set_style_border_opa(lv_obj_4, (255 * 25 / 100), 0);
        lv_obj_set_style_pad_left(lv_obj_4, 10, 0);
        lv_obj_set_style_pad_right(lv_obj_4, 10, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_3, "24C CLEAR");
        lv_obj_add_style(lv_label_3, &style_txt_white, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_5, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_5, 8, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_5_hidden_binding_cb, lv_obj_5, inst);
        lv_obj_add_style(lv_obj_5, &style_clean, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_5);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_4_text_binding_cb, lv_label_4, NULL);
        lv_obj_set_style_text_color(lv_label_4, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_4, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_4, 4, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_5);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_5_text_binding_cb, lv_label_5, NULL);
        lv_obj_set_style_text_color(lv_label_5, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_5, font_serif_64, 0);
        lv_obj_set_style_text_letter_space(lv_label_5, 6, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_6, "SYNCED • 480MHz");
        lv_obj_set_style_text_color(lv_label_6, COL_GREY_500, 0);
        lv_obj_set_style_text_font(lv_label_6, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_6, 2, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_6, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_6, 6, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_6_hidden_binding_cb, lv_obj_6, inst);
        lv_obj_add_style(lv_obj_6, &style_clean, 0);
        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_6);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_7_text_binding_cb, lv_label_7, NULL);
        lv_obj_set_style_text_color(lv_label_7, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_7, font_micro, 0);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_6);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_8_text_binding_cb, lv_label_8, NULL);
        lv_obj_set_style_text_font(lv_label_8, font_h3, 0);
        lv_obj_set_style_text_color(lv_label_8, COL_WHITE, 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_7, lv_pct(100));
        lv_obj_set_height(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_7, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_7, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_7, 0, 0);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_7_hidden_binding_cb, lv_obj_7, inst);
        lv_obj_add_style(lv_obj_7, &style_clean, 0);
        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_7);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_9_text_binding_cb, lv_label_9, NULL);
        lv_obj_set_style_text_color(lv_label_9, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_9, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_9, 2, 0);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_7);
        lv_label_bind_text(lv_label_10, subject_hh, NULL);
        lv_obj_set_style_text_color(lv_label_10, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_10, font_serif_96, 0);
        lv_obj_set_style_text_letter_space(lv_label_10, -6, 0);

        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_11, ":");
        lv_obj_set_style_text_color(lv_label_11, COL_AURORA, 0);
        lv_obj_set_style_text_font(lv_label_11, font_serif_32, 0);

        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_7);
        lv_label_bind_text(lv_label_12, subject_mm, NULL);
        lv_obj_set_style_text_color(lv_label_12, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_12, font_serif_96, 0);
        lv_obj_set_style_text_letter_space(lv_label_12, -6, 0);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_7);
        lv_subject_add_observer_obj(subject_ampm, lock_clock_face_lv_label_13_text_binding_cb, lv_label_13, NULL);
        lv_obj_set_style_text_color(lv_label_13, COL_GREY_500, 0);
        lv_obj_set_style_text_font(lv_label_13, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_13, 3, 0);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_8, lv_pct(100));
        lv_obj_set_height(lv_obj_8, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_8, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_8, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_8, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_8, 10, 0);
        lv_obj_set_scrollable(lv_obj_8, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_8_hidden_binding_cb, lv_obj_8, inst);
        lv_obj_add_style(lv_obj_8, &style_clean, 0);
        lv_obj_t * lv_label_14 = lv_label_create(lv_obj_8);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_14_text_binding_cb, lv_label_14, NULL);
        lv_obj_set_style_text_color(lv_label_14, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_14, font_serif_64, 0);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_8);
        lv_obj_set_width(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_9, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_9, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_pad_row(lv_obj_9, 4, 0);
        lv_obj_set_scrollable(lv_obj_9, false);
        lv_obj_add_style(lv_obj_9, &style_clean, 0);
        lv_obj_t * lv_label_15 = lv_label_create(lv_obj_9);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_15_text_binding_cb, lv_label_15, NULL);
        lv_obj_set_style_text_color(lv_label_15, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_15, font_micro, 0);

        lv_obj_t * lv_label_16 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_16, "T5-AI");
        lv_obj_set_style_text_color(lv_label_16, COL_AURORA, 0);
        lv_obj_set_style_text_font(lv_label_16, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_16, 2, 0);

        lv_obj_t * lv_label_17 = lv_label_create(lv_obj_9);
        lv_label_set_text(lv_label_17, "480 MHz");
        lv_obj_set_style_text_color(lv_label_17, COL_GREY_500, 0);
        lv_obj_set_style_text_font(lv_label_17, font_micro, 0);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_10, lv_pct(100));
        lv_obj_set_height(lv_obj_10, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_10, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_10, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_10, 4, 0);
        lv_obj_set_scrollable(lv_obj_10, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_10_hidden_binding_cb, lv_obj_10, inst);
        lv_obj_add_style(lv_obj_10, &style_clean, 0);
        lv_obj_t * lv_label_18 = lv_label_create(lv_obj_10);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_18_text_binding_cb, lv_label_18, NULL);
        lv_obj_set_style_text_color(lv_label_18, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_18, font_serif_64, 0);

        lv_obj_t * lv_label_19 = lv_label_create(lv_obj_10);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_19_text_binding_cb, lv_label_19, NULL);
        lv_obj_set_style_text_color(lv_label_19, COL_STEEL, 0);
        lv_obj_set_style_text_font(lv_label_19, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_19, 3, 0);

        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_11, lv_pct(100));
        lv_obj_set_height(lv_obj_11, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_11, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_11, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_11, 6, 0);
        lv_obj_set_scrollable(lv_obj_11, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_11_hidden_binding_cb, lv_obj_11, inst);
        lv_obj_add_style(lv_obj_11, &style_clean, 0);
        watch_dial_create(lv_obj_11, COL_AURORA);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_12, lv_pct(100));
        lv_obj_set_height(lv_obj_12, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_12, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_12, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_12, 10, 0);
        lv_obj_set_scrollable(lv_obj_12, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_12_hidden_binding_cb, lv_obj_12, inst);
        lv_obj_add_style(lv_obj_12, &style_clean, 0);
        lv_obj_t * lv_label_20 = lv_label_create(lv_obj_12);
        lv_subject_add_observer_obj(subject_date_str, lock_clock_face_lv_label_20_text_binding_cb, lv_label_20, NULL);
        lv_obj_set_style_text_color(lv_label_20, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_20, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_20, 4, 0);

        lv_obj_t * lv_label_21 = lv_label_create(lv_obj_12);
        lv_subject_add_observer_obj(subject_time_str, lock_clock_face_lv_label_21_text_binding_cb, lv_label_21, NULL);
        lv_obj_set_style_text_color(lv_label_21, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_21, font_serif_96, 0);
        lv_obj_set_style_text_letter_space(lv_label_21, -6, 0);

        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_12);
        lv_obj_set_width(lv_obj_13, 180);
        lv_obj_set_height(lv_obj_13, 26);
        lv_obj_set_flex_flow(lv_obj_13, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_13, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_13, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_clickable(lv_obj_13, false);
        lv_obj_set_scrollable(lv_obj_13, false);
        lv_obj_add_style(lv_obj_13, &style_clean, 0);
        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_14, 22);
        lv_obj_set_height(lv_obj_14, 8);
        lv_obj_set_style_radius(lv_obj_14, 1, 0);
        lv_obj_set_style_border_width(lv_obj_14, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_14, COL_COBALT, 0);
        lv_obj_set_style_bg_opa(lv_obj_14, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_15, 22);
        lv_obj_set_height(lv_obj_15, 14);
        lv_obj_set_style_radius(lv_obj_15, 1, 0);
        lv_obj_set_style_border_width(lv_obj_15, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_15, COL_COBALT, 0);
        lv_obj_set_style_bg_opa(lv_obj_15, (255 * 80 / 100), 0);

        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_16, 22);
        lv_obj_set_height(lv_obj_16, 20);
        lv_obj_set_style_radius(lv_obj_16, 1, 0);
        lv_obj_set_style_border_width(lv_obj_16, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_16, COL_PERIWINKLE, 0);
        lv_obj_set_style_bg_opa(lv_obj_16, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_17 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_17, 22);
        lv_obj_set_height(lv_obj_17, 26);
        lv_obj_set_style_radius(lv_obj_17, 1, 0);
        lv_obj_set_style_border_width(lv_obj_17, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_17, COL_CORAL, 0);
        lv_obj_set_style_bg_opa(lv_obj_17, (255 * 100 / 100), 0);

        lv_obj_t * lv_obj_18 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_18, 22);
        lv_obj_set_height(lv_obj_18, 18);
        lv_obj_set_style_radius(lv_obj_18, 1, 0);
        lv_obj_set_style_border_width(lv_obj_18, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_18, COL_COBALT, 0);
        lv_obj_set_style_bg_opa(lv_obj_18, (255 * 80 / 100), 0);

        lv_obj_t * lv_obj_19 = lv_obj_create(lv_obj_13);
        lv_obj_set_width(lv_obj_19, 22);
        lv_obj_set_height(lv_obj_19, 10);
        lv_obj_set_style_radius(lv_obj_19, 1, 0);
        lv_obj_set_style_border_width(lv_obj_19, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_19, COL_PERIWINKLE, 0);
        lv_obj_set_style_bg_opa(lv_obj_19, (255 * 60 / 100), 0);

        lv_obj_t * lv_label_22 = lv_label_create(lv_obj_12);
        lv_label_set_text(lv_label_22, "BAUHAUS 02");
        lv_obj_set_style_text_color(lv_label_22, COL_STEEL, 0);
        lv_obj_set_style_text_font(lv_label_22, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_22, 3, 0);

        lv_obj_t * lv_obj_20 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_20, lv_pct(100));
        lv_obj_set_height(lv_obj_20, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_20, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_20_hidden_binding_cb, lv_obj_20, inst);
        lv_obj_add_style(lv_obj_20, &style_clean, 0);
        face_solar_create(lv_obj_20);

        lv_obj_t * lv_obj_21 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_21, lv_pct(100));
        lv_obj_set_height(lv_obj_21, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_21, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_21_hidden_binding_cb, lv_obj_21, inst);
        lv_obj_add_style(lv_obj_21, &style_clean, 0);
        face_metal_create(lv_obj_21);

        lv_obj_t * lv_obj_22 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_22, lv_pct(100));
        lv_obj_set_height(lv_obj_22, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_22, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_22_hidden_binding_cb, lv_obj_22, inst);
        lv_obj_add_style(lv_obj_22, &style_clean, 0);
        face_rabbit_create(lv_obj_22);

        lv_obj_t * lv_obj_23 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_23, lv_pct(100));
        lv_obj_set_height(lv_obj_23, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_23, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_23_hidden_binding_cb, lv_obj_23, inst);
        lv_obj_add_style(lv_obj_23, &style_clean, 0);
        face_flip_create(lv_obj_23);

        lv_obj_t * lv_obj_24 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_24, lv_pct(100));
        lv_obj_set_height(lv_obj_24, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_24, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_24_hidden_binding_cb, lv_obj_24, inst);
        lv_obj_add_style(lv_obj_24, &style_clean, 0);
        face_thermal_create(lv_obj_24);

        lv_obj_t * lv_obj_25 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_25, lv_pct(100));
        lv_obj_set_height(lv_obj_25, LV_SIZE_CONTENT);
        lv_obj_set_scrollable(lv_obj_25, false);
        lv_subject_add_observer_obj(inst->face, lock_clock_face_lv_obj_25_hidden_binding_cb, lv_obj_25, inst);
        lv_obj_add_style(lv_obj_25, &style_clean, 0);
        face_orrery_create(lv_obj_25);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, lock_clock_face_delete_cb, LV_EVENT_DELETE, inst);
    else lock_clock_face_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void lock_clock_face_set_face(lv_obj_t * obj, lock_clock_face_face_t face)
{
    lock_clock_face_t * inst = lock_clock_face_get_instance(obj);
    if(inst) lv_subject_set_int(inst->face, face);
}

lock_clock_face_face_t lock_clock_face_get_face(lv_obj_t * obj)
{
    lock_clock_face_t * inst = lock_clock_face_get_instance(obj);
    return inst ? (lock_clock_face_face_t)lv_subject_get_int(inst->face) : (lock_clock_face_face_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lock_clock_face_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static lock_clock_face_t * lock_clock_face_get_instance(lv_obj_t * obj)
{
    lock_clock_face_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, lock_clock_face_get_instance_event, &inst);
    }
    return inst;
}

static void lock_clock_face_destroy_instance(lock_clock_face_t * inst)
{
    lv_subject_delete(inst->face);
    lv_free(inst);
}

static void lock_clock_face_delete_cb(lv_event_t * e)
{
    lock_clock_face_destroy_instance(lv_event_get_user_data(e));
}

static void lock_clock_face_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_EDITORIAL);
}

static void lock_clock_face_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%d%s", "FOCUS ", (int)(lv_subject_get_int(subject_pomo_min)), ":00");
    lv_label_set_text(obj, eval_buf_1);
}

static void lock_clock_face_lv_obj_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_MONO);
}

static void lock_clock_face_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_label_5_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_obj_6_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_COMPACT);
}

static void lock_clock_face_lv_label_7_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_label_8_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_obj_7_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_STACKED);
}

static void lock_clock_face_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_label_13_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_ampm));
}

static void lock_clock_face_lv_obj_8_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_RAIL);
}

static void lock_clock_face_lv_label_14_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_label_15_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_obj_10_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_MINIMAL);
}

static void lock_clock_face_lv_label_18_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_label_19_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_obj_11_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_DIAL);
}

static void lock_clock_face_lv_obj_12_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_BAUHAUS);
}

static void lock_clock_face_lv_label_20_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void lock_clock_face_lv_label_21_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void lock_clock_face_lv_obj_20_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_SOLAR);
}

static void lock_clock_face_lv_obj_21_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_METAL);
}

static void lock_clock_face_lv_obj_22_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_MASCOT);
}

static void lock_clock_face_lv_obj_23_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_FLIP);
}

static void lock_clock_face_lv_obj_24_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_PULSE);
}

static void lock_clock_face_lv_obj_25_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lock_clock_face_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->face) != LOCK_CLOCK_FACE_FACE_ORRERY);
}

