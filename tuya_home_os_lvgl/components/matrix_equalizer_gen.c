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

typedef struct {
    /* <prop type="subject">: owned by the caller, stored, never deleted */
    lv_subject_t * level_subj;
} matrix_equalizer_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void matrix_equalizer_destroy_instance(matrix_equalizer_t * inst);
static void matrix_equalizer_delete_cb(lv_event_t * e);
static lv_style_t * matrix_equalizer_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * matrix_equalizer_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void matrix_equalizer_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_4_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_5_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_6_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_7_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_8_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_9_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void matrix_equalizer_lv_obj_10_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * matrix_equalizer_create(lv_obj_t * parent, const char * title, lv_subject_t * level_subj)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    matrix_equalizer_t * inst = lv_malloc(sizeof(matrix_equalizer_t));
    lv_memzero(inst, sizeof(matrix_equalizer_t));
    inst->level_subj = level_subj;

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

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_label_1_text_binding_cb, lv_label_1, inst);
        lv_obj_add_style(lv_label_1, &style_txt_cobalt, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 26);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, 28);
        lv_obj_set_height(lv_obj_3, 8);
        lv_obj_set_style_radius(lv_obj_3, 2, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_3_style_bg_color_binding_cb, lv_obj_3, inst);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, 28);
        lv_obj_set_height(lv_obj_4, 11);
        lv_obj_set_style_radius(lv_obj_4, 2, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_4_style_bg_color_binding_cb, lv_obj_4, inst);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_5, 28);
        lv_obj_set_height(lv_obj_5, 14);
        lv_obj_set_style_radius(lv_obj_5, 2, 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_5_style_bg_color_binding_cb, lv_obj_5, inst);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_6, 28);
        lv_obj_set_height(lv_obj_6, 17);
        lv_obj_set_style_radius(lv_obj_6, 2, 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_6_style_bg_color_binding_cb, lv_obj_6, inst);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_7, 28);
        lv_obj_set_height(lv_obj_7, 20);
        lv_obj_set_style_radius(lv_obj_7, 2, 0);
        lv_obj_set_style_border_width(lv_obj_7, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_7_style_bg_color_binding_cb, lv_obj_7, inst);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_8, 28);
        lv_obj_set_height(lv_obj_8, 22);
        lv_obj_set_style_radius(lv_obj_8, 2, 0);
        lv_obj_set_style_border_width(lv_obj_8, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_8_style_bg_color_binding_cb, lv_obj_8, inst);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_9, 28);
        lv_obj_set_height(lv_obj_9, 24);
        lv_obj_set_style_radius(lv_obj_9, 2, 0);
        lv_obj_set_style_border_width(lv_obj_9, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_9_style_bg_color_binding_cb, lv_obj_9, inst);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_10, 28);
        lv_obj_set_height(lv_obj_10, 26);
        lv_obj_set_style_radius(lv_obj_10, 2, 0);
        lv_obj_set_style_border_width(lv_obj_10, 0, 0);
        lv_subject_add_observer_obj(inst->level_subj, matrix_equalizer_lv_obj_10_style_bg_color_binding_cb, lv_obj_10, inst);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, matrix_equalizer_delete_cb, LV_EVENT_DELETE, inst);
    else matrix_equalizer_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void matrix_equalizer_destroy_instance(matrix_equalizer_t * inst)
{
    lv_free(inst);
}

static void matrix_equalizer_delete_cb(lv_event_t * e)
{
    matrix_equalizer_destroy_instance(lv_event_get_user_data(e));
}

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

static void matrix_equalizer_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(inst->level_subj)), "%");
    lv_label_set_text(obj, eval_buf_1);
}

static void matrix_equalizer_lv_obj_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 12 ? lv_color_hex(0x294BFF) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_4_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 25 ? lv_color_hex(0x294BFF) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_5_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 37 ? lv_color_hex(0x294BFF) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_6_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 50 ? lv_color_hex(0x294BFF) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_7_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 62 ? lv_color_hex(0x294BFF) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_8_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 75 ? lv_color_hex(0x294BFF) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_9_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 87 ? lv_color_hex(0xFF6B35) : lv_color_hex(0xCECEC5), 0);
}

static void matrix_equalizer_lv_obj_10_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    matrix_equalizer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->level_subj) >= 95 ? lv_color_hex(0xFF6B35) : lv_color_hex(0xCECEC5), 0);
}

