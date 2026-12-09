/**
 * @file setting_slider_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "setting_slider_row_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop type="subject">: owned by the caller, stored, never deleted */
    lv_subject_t * target;
} setting_slider_row_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void setting_slider_row_destroy_instance(setting_slider_row_t * inst);
static void setting_slider_row_delete_cb(lv_event_t * e);
static lv_style_t * setting_slider_row_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * setting_slider_row_style_txt_dark_ref; /* set in create(), read by a binding callback */
static void setting_slider_row_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void setting_slider_row_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void setting_slider_row_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * setting_slider_row_create(lv_obj_t * parent, const char * title, lv_subject_t * target, int32_t min_val, int32_t max_val)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    setting_slider_row_t * inst = lv_malloc(sizeof(setting_slider_row_t));
    lv_memzero(inst, sizeof(setting_slider_row_t));
    inst->target = target;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "setting_slider_row_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_0, 8, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        setting_slider_row_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, setting_slider_row_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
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
        setting_slider_row_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, setting_slider_row_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(inst->target, setting_slider_row_lv_label_1_text_binding_cb, lv_label_1, inst);
        lv_obj_add_style(lv_label_1, &style_txt_cobalt, 0);

        lv_obj_t * lv_slider_0 = lv_slider_create(lv_obj_0);
        lv_obj_set_width(lv_slider_0, lv_pct(100));
        lv_obj_set_height(lv_slider_0, 8);
        lv_slider_set_min_value(lv_slider_0, min_val);
        lv_slider_set_max_value(lv_slider_0, max_val);
        lv_slider_bind_value(lv_slider_0, target);
        lv_obj_set_style_bg_color(lv_slider_0, lv_color_hex(0xE5E5DF), 0);
        lv_obj_set_style_bg_color(lv_slider_0, COL_COBALT, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(lv_slider_0, COL_COBALT, LV_PART_KNOB);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, setting_slider_row_delete_cb, LV_EVENT_DELETE, inst);
    else setting_slider_row_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void setting_slider_row_destroy_instance(setting_slider_row_t * inst)
{
    lv_free(inst);
}

static void setting_slider_row_delete_cb(lv_event_t * e)
{
    setting_slider_row_destroy_instance(lv_event_get_user_data(e));
}

static void setting_slider_row_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, setting_slider_row_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void setting_slider_row_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, setting_slider_row_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void setting_slider_row_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    setting_slider_row_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(inst->target)), "%");
    lv_label_set_text(obj, eval_buf_1);
}

