/**
 * @file app_squircle_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "app_squircle_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef APP_SQUIRCLE_STRING_LEN
    #define APP_SQUIRCLE_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * accent;
    char accent_buf[APP_SQUIRCLE_STRING_LEN];
    char accent_prev_buf[APP_SQUIRCLE_STRING_LEN];
} app_squircle_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t app_squircle_get_instance_event;
static void app_squircle_get_instance_cb(lv_event_t * e);
static app_squircle_t * app_squircle_get_instance(lv_obj_t * obj);
static void app_squircle_destroy_instance(app_squircle_t * inst);
static void app_squircle_delete_cb(lv_event_t * e);
static lv_style_t * app_squircle_style_subtle_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_tint_coral_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_tint_emerald_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_tint_ochre_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_tint_ink_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_tint_ink_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * app_squircle_style_txt_sub_dark_ref; /* set in create(), read by a binding callback */
static void app_squircle_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_image_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_image_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_image_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_image_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_image_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject);
static void app_squircle_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * app_squircle_create(lv_obj_t * parent, const void * icon, const char * label, const char * accent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t tint_base;
    static lv_style_t tint_coral;
    static lv_style_t tint_emerald;
    static lv_style_t tint_ochre;
    static lv_style_t tint_ink;
    static lv_style_t tint_ink_dark;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&tint_base);
        lv_style_init(&tint_coral);
        lv_style_init(&tint_emerald);
        lv_style_init(&tint_ochre);
        lv_style_init(&tint_ink);
        lv_style_init(&tint_ink_dark);

        lv_style_set_image_recolor(&tint_base, lv_color_hex(0x294BFF));
        lv_style_set_image_recolor_opa(&tint_base, (255 * 100 / 100));
        lv_style_set_image_recolor(&tint_coral, lv_color_hex(0xFF6B35));
        lv_style_set_image_recolor_opa(&tint_coral, (255 * 100 / 100));
        lv_style_set_image_recolor(&tint_emerald, lv_color_hex(0x10B981));
        lv_style_set_image_recolor_opa(&tint_emerald, (255 * 100 / 100));
        lv_style_set_image_recolor(&tint_ochre, lv_color_hex(0xB47B2B));
        lv_style_set_image_recolor_opa(&tint_ochre, (255 * 100 / 100));
        lv_style_set_image_recolor(&tint_ink, lv_color_hex(0x111113));
        lv_style_set_image_recolor_opa(&tint_ink, (255 * 100 / 100));
        lv_style_set_image_recolor(&tint_ink_dark, lv_color_hex(0xF5F5F7));
        lv_style_set_image_recolor_opa(&tint_ink_dark, (255 * 100 / 100));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(app_squircle_get_instance_event == 0) app_squircle_get_instance_event = lv_event_register_id();
    app_squircle_t * inst = lv_malloc(sizeof(app_squircle_t));
    lv_memzero(inst, sizeof(app_squircle_t));
    inst->accent = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->accent, inst->accent_buf, inst->accent_prev_buf, APP_SQUIRCLE_STRING_LEN);
    lv_subject_set_string(inst->accent, accent);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "app_squircle_#");
        lv_obj_add_event_cb(lv_button_0, app_squircle_get_instance_cb, app_squircle_get_instance_event, inst);
        lv_obj_set_width(lv_button_0, 72);
        lv_obj_set_height(lv_button_0, 84);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_button_0, 4, 0);
        lv_obj_set_style_bg_opa(lv_button_0, 0, 0);
        lv_obj_set_style_border_width(lv_button_0, 0, 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);

        lv_obj_add_style(lv_button_0, &style_press, LV_STATE_PRESSED);
        lv_obj_t * lv_obj_0 = lv_obj_create(lv_button_0);
        lv_obj_set_width(lv_obj_0, 52);
        lv_obj_set_height(lv_obj_0, 52);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_radius(lv_obj_0, 15, 0);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &style_subtle, 0);
        lv_obj_add_style(lv_obj_0, &style_subtle_dark, 0);
        app_squircle_style_subtle_dark_ref = &style_subtle_dark;
        lv_subject_add_observer_obj(subject_theme_dark, app_squircle_lv_obj_0_style_enabled_cb, lv_obj_0, NULL);
        lv_obj_add_style(lv_obj_0, &style_card_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, icon);
        lv_obj_add_style(lv_image_0, &tint_base, 0);
        lv_obj_add_style(lv_image_0, &tint_coral, 0);
        app_squircle_tint_coral_ref = &tint_coral;
        lv_subject_add_observer_obj(inst->accent, app_squircle_lv_image_0_style_enabled_cb, lv_image_0, inst);
        lv_obj_add_style(lv_image_0, &tint_emerald, 0);
        app_squircle_tint_emerald_ref = &tint_emerald;
        lv_subject_add_observer_obj(inst->accent, app_squircle_lv_image_0_style_enabled_cb_2, lv_image_0, inst);
        lv_obj_add_style(lv_image_0, &tint_ochre, 0);
        app_squircle_tint_ochre_ref = &tint_ochre;
        lv_subject_add_observer_obj(inst->accent, app_squircle_lv_image_0_style_enabled_cb_3, lv_image_0, inst);
        lv_obj_add_style(lv_image_0, &tint_ink, 0);
        app_squircle_tint_ink_ref = &tint_ink;
        lv_subject_add_observer_obj(inst->accent, app_squircle_lv_image_0_style_enabled_cb_4, lv_image_0, inst);
        lv_obj_add_style(lv_image_0, &tint_ink_dark, 0);
        app_squircle_tint_ink_dark_ref = &tint_ink_dark;
        lv_subject_add_observer_obj(inst->accent, app_squircle_lv_image_0_style_enabled_cb_5, lv_image_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, app_squircle_lv_image_0_style_enabled_cb_5, lv_image_0, inst);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, label);
        lv_obj_add_style(lv_label_0, &style_txt_sub, 0);
        lv_obj_add_style(lv_label_0, &style_txt_sub_dark, 0);
        app_squircle_style_txt_sub_dark_ref = &style_txt_sub_dark;
        lv_subject_add_observer_obj(subject_theme_dark, app_squircle_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, app_squircle_delete_cb, LV_EVENT_DELETE, inst);
    else app_squircle_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void app_squircle_set_accent(lv_obj_t * obj, const char * accent)
{
    app_squircle_t * inst = app_squircle_get_instance(obj);
    if(inst) lv_subject_set_string(inst->accent, accent);
}

const char * app_squircle_get_accent(lv_obj_t * obj)
{
    app_squircle_t * inst = app_squircle_get_instance(obj);
    return inst ? lv_subject_get_string(inst->accent) : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void app_squircle_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static app_squircle_t * app_squircle_get_instance(lv_obj_t * obj)
{
    app_squircle_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, app_squircle_get_instance_event, &inst);
    }
    return inst;
}

static void app_squircle_destroy_instance(app_squircle_t * inst)
{
    lv_subject_delete(inst->accent);
    lv_free(inst);
}

static void app_squircle_delete_cb(lv_event_t * e)
{
    app_squircle_destroy_instance(lv_event_get_user_data(e));
}

static void app_squircle_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_style_subtle_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void app_squircle_lv_image_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    app_squircle_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_tint_coral_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "coral"));
}

static void app_squircle_lv_image_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    app_squircle_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_tint_emerald_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "emerald"));
}

static void app_squircle_lv_image_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    app_squircle_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_tint_ochre_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "ochre"));
}

static void app_squircle_lv_image_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    app_squircle_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_tint_ink_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "ink"));
}

static void app_squircle_lv_image_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    app_squircle_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_tint_ink_dark_ref, 0, lv_streq(lv_subject_get_string(inst->accent), "ink") && lv_subject_get_int(subject_theme_dark) == 1);
}

static void app_squircle_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, app_squircle_style_txt_sub_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

