/**
 * @file editorial_stat_card_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "editorial_stat_card_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef EDITORIAL_STAT_CARD_STRING_LEN
    #define EDITORIAL_STAT_CARD_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * value_text;
    char value_text_buf[EDITORIAL_STAT_CARD_STRING_LEN];
    char value_text_prev_buf[EDITORIAL_STAT_CARD_STRING_LEN];
    lv_subject_t * footer;
    char footer_buf[EDITORIAL_STAT_CARD_STRING_LEN];
    char footer_prev_buf[EDITORIAL_STAT_CARD_STRING_LEN];
    lv_subject_t * accent;
    char accent_buf[EDITORIAL_STAT_CARD_STRING_LEN];
    char accent_prev_buf[EDITORIAL_STAT_CARD_STRING_LEN];
} editorial_stat_card_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t editorial_stat_card_get_instance_event;
static void editorial_stat_card_get_instance_cb(lv_event_t * e);
static editorial_stat_card_t * editorial_stat_card_get_instance(lv_obj_t * obj);
static void editorial_stat_card_destroy_instance(editorial_stat_card_t * inst);
static void editorial_stat_card_delete_cb(lv_event_t * e);
static lv_style_t * editorial_stat_card_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * editorial_stat_card_kicker_coral_ref; /* set in create(), read by a binding callback */
static lv_style_t * editorial_stat_card_kicker_emerald_ref; /* set in create(), read by a binding callback */
static lv_style_t * editorial_stat_card_kicker_ochre_ref; /* set in create(), read by a binding callback */
static lv_style_t * editorial_stat_card_style_txt_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * editorial_stat_card_style_txt_sub_dark_ref; /* set in create(), read by a binding callback */
static void editorial_stat_card_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void editorial_stat_card_lv_label_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * editorial_stat_card_create(lv_obj_t * parent, const char * kicker, const char * value_text, const char * footer, const char * accent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t kicker_base;
    static lv_style_t kicker_coral;
    static lv_style_t kicker_emerald;
    static lv_style_t kicker_ochre;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&kicker_base);
        lv_style_init(&kicker_coral);
        lv_style_init(&kicker_emerald);
        lv_style_init(&kicker_ochre);

        lv_style_set_text_color(&kicker_base, lv_color_hex(0x294BFF));
        lv_style_set_text_color(&kicker_coral, lv_color_hex(0xFF6B35));
        lv_style_set_text_color(&kicker_emerald, lv_color_hex(0x10B981));
        lv_style_set_text_color(&kicker_ochre, lv_color_hex(0xB47B2B));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(editorial_stat_card_get_instance_event == 0) editorial_stat_card_get_instance_event = lv_event_register_id();
    editorial_stat_card_t * inst = lv_malloc(sizeof(editorial_stat_card_t));
    lv_memzero(inst, sizeof(editorial_stat_card_t));
    inst->value_text = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->value_text, inst->value_text_buf, inst->value_text_prev_buf, EDITORIAL_STAT_CARD_STRING_LEN);
    lv_subject_set_string(inst->value_text, value_text);
    inst->footer = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->footer, inst->footer_buf, inst->footer_prev_buf, EDITORIAL_STAT_CARD_STRING_LEN);
    lv_subject_set_string(inst->footer, footer);
    inst->accent = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->accent, inst->accent_buf, inst->accent_prev_buf, EDITORIAL_STAT_CARD_STRING_LEN);
    lv_subject_set_string(inst->accent, accent);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "editorial_stat_card_#");
        lv_obj_add_event_cb(lv_obj_0, editorial_stat_card_get_instance_cb, editorial_stat_card_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, 142);
        lv_obj_set_height(lv_obj_0, 102);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_card, 0);
        lv_obj_add_style(lv_obj_0, &style_card_dark, 0);
        editorial_stat_card_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, editorial_stat_card_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, kicker);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_add_style(lv_label_0, &kicker_base, 0);
        lv_obj_add_style(lv_label_0, &kicker_coral, 0);
        editorial_stat_card_kicker_coral_ref = &kicker_coral;
        lv_subject_add_observer_obj(inst->accent, editorial_stat_card_lv_label_0_style_enabled_cb, lv_label_0, inst);
        lv_obj_add_style(lv_label_0, &kicker_emerald, 0);
        editorial_stat_card_kicker_emerald_ref = &kicker_emerald;
        lv_subject_add_observer_obj(inst->accent, editorial_stat_card_lv_label_0_style_enabled_cb_2, lv_label_0, inst);
        lv_obj_add_style(lv_label_0, &kicker_ochre, 0);
        editorial_stat_card_kicker_ochre_ref = &kicker_ochre;
        lv_subject_add_observer_obj(inst->accent, editorial_stat_card_lv_label_0_style_enabled_cb_3, lv_label_0, inst);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(inst->value_text, editorial_stat_card_lv_label_1_text_binding_cb, lv_label_1, inst);
        lv_obj_add_style(lv_label_1, &style_txt_h3, 0);
        lv_obj_add_style(lv_label_1, &style_txt_dark, 0);
        editorial_stat_card_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, editorial_stat_card_lv_label_1_style_enabled_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(inst->footer, editorial_stat_card_lv_label_2_text_binding_cb, lv_label_2, inst);
        lv_obj_add_style(lv_label_2, &style_txt_sub, 0);
        lv_obj_add_style(lv_label_2, &style_txt_sub_dark, 0);
        editorial_stat_card_style_txt_sub_dark_ref = &style_txt_sub_dark;
        lv_subject_add_observer_obj(subject_theme_dark, editorial_stat_card_lv_label_2_style_enabled_cb, lv_label_2, NULL);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, editorial_stat_card_delete_cb, LV_EVENT_DELETE, inst);
    else editorial_stat_card_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void editorial_stat_card_set_value_text(lv_obj_t * obj, const char * value_text)
{
    editorial_stat_card_t * inst = editorial_stat_card_get_instance(obj);
    if(inst) lv_subject_set_string(inst->value_text, value_text);
}

const char * editorial_stat_card_get_value_text(lv_obj_t * obj)
{
    editorial_stat_card_t * inst = editorial_stat_card_get_instance(obj);
    return inst ? lv_subject_get_string(inst->value_text) : NULL;
}

void editorial_stat_card_set_footer(lv_obj_t * obj, const char * footer)
{
    editorial_stat_card_t * inst = editorial_stat_card_get_instance(obj);
    if(inst) lv_subject_set_string(inst->footer, footer);
}

const char * editorial_stat_card_get_footer(lv_obj_t * obj)
{
    editorial_stat_card_t * inst = editorial_stat_card_get_instance(obj);
    return inst ? lv_subject_get_string(inst->footer) : NULL;
}

void editorial_stat_card_set_accent(lv_obj_t * obj, const char * accent)
{
    editorial_stat_card_t * inst = editorial_stat_card_get_instance(obj);
    if(inst) lv_subject_set_string(inst->accent, accent);
}

const char * editorial_stat_card_get_accent(lv_obj_t * obj)
{
    editorial_stat_card_t * inst = editorial_stat_card_get_instance(obj);
    return inst ? lv_subject_get_string(inst->accent) : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void editorial_stat_card_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static editorial_stat_card_t * editorial_stat_card_get_instance(lv_obj_t * obj)
{
    editorial_stat_card_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, editorial_stat_card_get_instance_event, &inst);
    }
    return inst;
}

static void editorial_stat_card_destroy_instance(editorial_stat_card_t * inst)
{
    lv_subject_delete(inst->value_text);
    lv_subject_delete(inst->footer);
    lv_subject_delete(inst->accent);
    lv_free(inst);
}

static void editorial_stat_card_delete_cb(lv_event_t * e)
{
    editorial_stat_card_destroy_instance(lv_event_get_user_data(e));
}

static void editorial_stat_card_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, editorial_stat_card_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void editorial_stat_card_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    editorial_stat_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, editorial_stat_card_kicker_coral_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "coral"));
}

static void editorial_stat_card_lv_label_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    editorial_stat_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, editorial_stat_card_kicker_emerald_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "emerald"));
}

static void editorial_stat_card_lv_label_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    editorial_stat_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, editorial_stat_card_kicker_ochre_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "ochre"));
}

static void editorial_stat_card_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    editorial_stat_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->value_text));
}

static void editorial_stat_card_lv_label_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, editorial_stat_card_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void editorial_stat_card_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    editorial_stat_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->footer));
}

static void editorial_stat_card_lv_label_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, editorial_stat_card_style_txt_sub_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

