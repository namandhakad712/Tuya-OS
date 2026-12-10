/**
 * @file status_island_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "status_island_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef STATUS_ISLAND_STRING_LEN
    #define STATUS_ISLAND_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * tone;

    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * pill_text;
    char pill_text_buf[STATUS_ISLAND_STRING_LEN];
    char pill_text_prev_buf[STATUS_ISLAND_STRING_LEN];

    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} status_island_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_island_pop_create(lv_obj_t * obj);

static uint32_t status_island_get_instance_event;
static void status_island_get_instance_cb(lv_event_t * e);
static status_island_t * status_island_get_instance(lv_obj_t * obj);
static void status_island_destroy_instance(status_island_t * inst);
static void status_island_delete_cb(lv_event_t * e);
static lv_style_t * status_island_style_txt_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_island_island_focus_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_island_island_alert_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_island_dot_focus_ref; /* set in create(), read by a binding callback */
static lv_style_t * status_island_dot_alert_ref; /* set in create(), read by a binding callback */
static void status_island_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_island_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_island_island_pill_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_island_island_pill_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void status_island_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void status_island_lv_obj_1_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void status_island_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * status_island_create(lv_obj_t * parent, const char * pill_text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t island_idle;
    static lv_style_t island_focus;
    static lv_style_t island_alert;
    static lv_style_t dot_idle;
    static lv_style_t dot_focus;
    static lv_style_t dot_alert;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&island_idle);
        lv_style_init(&island_focus);
        lv_style_init(&island_alert);
        lv_style_init(&dot_idle);
        lv_style_init(&dot_focus);
        lv_style_init(&dot_alert);

        lv_style_set_bg_color(&island_idle, lv_color_hex(0x10B981));
        lv_style_set_bg_opa(&island_idle, (255 * 100 / 100));
        lv_style_set_bg_color(&island_focus, lv_color_hex(0x294BFF));
        lv_style_set_bg_opa(&island_focus, (255 * 100 / 100));
        lv_style_set_bg_color(&island_alert, lv_color_hex(0xFF6B35));
        lv_style_set_bg_opa(&island_alert, (255 * 100 / 100));
        lv_style_set_bg_color(&dot_idle, lv_color_hex(0x10B981));
        lv_style_set_bg_opa(&dot_idle, (255 * 100 / 100));
        lv_style_set_bg_color(&dot_focus, lv_color_hex(0x294BFF));
        lv_style_set_bg_opa(&dot_focus, (255 * 100 / 100));
        lv_style_set_bg_color(&dot_alert, lv_color_hex(0xFF6B35));
        lv_style_set_bg_opa(&dot_alert, (255 * 100 / 100));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(status_island_get_instance_event == 0) status_island_get_instance_event = lv_event_register_id();
    status_island_t * inst = lv_malloc(sizeof(status_island_t));
    lv_memzero(inst, sizeof(status_island_t));
    inst->tone = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->tone, STATUS_ISLAND_TONE_IDLE);
    inst->pill_text = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->pill_text, inst->pill_text_buf, inst->pill_text_prev_buf, STATUS_ISLAND_STRING_LEN);
    lv_subject_set_string(inst->pill_text, pill_text);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "status_island_#");
        lv_obj_add_event_cb(lv_obj_0, status_island_get_instance_cb, status_island_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 28);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_time_str, status_island_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_add_style(lv_label_0, &style_txt_body, 0);
        lv_obj_add_style(lv_label_0, &style_txt_dark, 0);
        status_island_style_txt_dark_ref = &style_txt_dark;
        lv_subject_add_observer_obj(subject_theme_dark, status_island_lv_label_0_style_enabled_cb, lv_label_0, NULL);

        lv_obj_t * island_pill = lv_button_create(lv_obj_0);
        lv_obj_set_name(island_pill, "island_pill");
        lv_obj_set_width(island_pill, 124);
        lv_obj_set_height(island_pill, 22);
        lv_obj_set_flex_flow(island_pill, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(island_pill, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(island_pill, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(island_pill, 6, 0);
        lv_obj_set_style_radius(island_pill, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(island_pill, 0, 0);
        lv_obj_set_style_pad_all(island_pill, 0, 0);
        lv_obj_add_style(island_pill, &island_idle, 0);
        lv_obj_add_style(island_pill, &island_focus, 0);
        status_island_island_focus_ref = &island_focus;
        lv_subject_add_observer_obj(inst->tone, status_island_island_pill_style_enabled_cb, island_pill, inst);
        lv_obj_add_style(island_pill, &island_alert, 0);
        status_island_island_alert_ref = &island_alert;
        lv_subject_add_observer_obj(inst->tone, status_island_island_pill_style_enabled_cb_2, island_pill, inst);
        lv_obj_t * lv_obj_1 = lv_obj_create(island_pill);
        lv_obj_set_width(lv_obj_1, 6);
        lv_obj_set_height(lv_obj_1, 6);
        lv_obj_set_style_radius(lv_obj_1, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_add_style(lv_obj_1, &dot_idle, 0);
        lv_obj_add_style(lv_obj_1, &dot_focus, 0);
        status_island_dot_focus_ref = &dot_focus;
        lv_subject_add_observer_obj(inst->tone, status_island_lv_obj_1_style_enabled_cb, lv_obj_1, inst);
        lv_obj_add_style(lv_obj_1, &dot_alert, 0);
        status_island_dot_alert_ref = &dot_alert;
        lv_subject_add_observer_obj(inst->tone, status_island_lv_obj_1_style_enabled_cb_2, lv_obj_1, inst);

        lv_obj_t * lv_label_1 = lv_label_create(island_pill);
        lv_subject_add_observer_obj(inst->pill_text, status_island_lv_label_1_text_binding_cb, lv_label_1, inst);
        lv_obj_add_style(lv_label_1, &style_txt_white, 0);

        lv_obj_t * lv_button_0 = lv_button_create(lv_obj_0);
        lv_obj_set_style_bg_opa(lv_button_0, 0, 0);
        lv_obj_set_style_border_width(lv_button_0, 0, 0);
        lv_obj_set_style_pad_all(lv_button_0, 2, 0);
        lv_obj_add_screen_load_event(lv_button_0, LV_EVENT_CLICKED, screen_lock, LV_SCREEN_LOAD_ANIM_OVER_BOTTOM, 260, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_2, "LOCK");
        lv_obj_add_style(lv_label_2, &style_txt_cobalt, 0);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _STATUS_ISLAND_TIMELINE_CNT);
        at_array[STATUS_ISLAND_TIMELINE_TIMELINE_ISLAND_POP] = timeline_timeline_island_pop_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(island_pill, LV_EVENT_CLICKED, status_island_get_timeline(lv_obj_0, STATUS_ISLAND_TIMELINE_TIMELINE_ISLAND_POP), 0, false);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, status_island_delete_cb, LV_EVENT_DELETE, inst);
    else status_island_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void status_island_set_tone(lv_obj_t * obj, status_island_tone_t tone)
{
    status_island_t * inst = status_island_get_instance(obj);
    if(inst) lv_subject_set_int(inst->tone, tone);
}

status_island_tone_t status_island_get_tone(lv_obj_t * obj)
{
    status_island_t * inst = status_island_get_instance(obj);
    return inst ? (status_island_tone_t)lv_subject_get_int(inst->tone) : (status_island_tone_t)0;
}

void status_island_set_pill_text(lv_obj_t * obj, const char * pill_text)
{
    status_island_t * inst = status_island_get_instance(obj);
    if(inst) lv_subject_set_string(inst->pill_text, pill_text);
}

const char * status_island_get_pill_text(lv_obj_t * obj)
{
    status_island_t * inst = status_island_get_instance(obj);
    return inst ? lv_subject_get_string(inst->pill_text) : NULL;
}

lv_anim_timeline_t * status_island_get_timeline(lv_obj_t * obj, status_island_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _STATUS_ISLAND_TIMELINE_CNT) {
        LV_LOG_WARN("status_island has no timeline with %d ID", timeline_id);
        return NULL;
    }

    status_island_t * inst = status_island_get_instance(obj);
    return inst ? inst->timelines[timeline_id] : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Helper function to execute animations */
static void int_anim_exec_cb(lv_anim_t * a, int32_t v)
{
    uint32_t data = (lv_uintptr_t)lv_anim_get_user_data(a);
    lv_style_prop_t prop = data >> 24;
    lv_style_selector_t selector = data & 0x00ffffff;

    lv_style_value_t style_value;
    style_value.num = v;
    lv_obj_set_local_style_prop(a->var, prop, style_value, selector);
}

static lv_anim_timeline_t * timeline_timeline_island_pop_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_WIDTH & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "island_pill"));
    lv_anim_set_values(&a, 116, 146);
    lv_anim_set_duration(&a, 180);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_overshoot);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_WIDTH & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "island_pill"));
    lv_anim_set_values(&a, 146, 116);
    lv_anim_set_duration(&a, 220);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 220, &a);

    return at;
}

static void status_island_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static status_island_t * status_island_get_instance(lv_obj_t * obj)
{
    status_island_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, status_island_get_instance_event, &inst);
    }
    return inst;
}

static void status_island_destroy_instance(status_island_t * inst)
{
    lv_subject_delete(inst->tone);
    lv_subject_delete(inst->pill_text);
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void status_island_delete_cb(lv_event_t * e)
{
    status_island_destroy_instance(lv_event_get_user_data(e));
}

static void status_island_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

static void status_island_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_island_style_txt_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void status_island_island_pill_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    status_island_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_island_island_focus_ref, 0, lv_subject_get_int(inst->tone) == STATUS_ISLAND_TONE_FOCUS);
}

static void status_island_island_pill_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    status_island_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_island_island_alert_ref, 0, lv_subject_get_int(inst->tone) == STATUS_ISLAND_TONE_ALERT);
}

static void status_island_lv_obj_1_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    status_island_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_island_dot_focus_ref, 0, lv_subject_get_int(inst->tone) == STATUS_ISLAND_TONE_FOCUS);
}

static void status_island_lv_obj_1_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    status_island_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, status_island_dot_alert_ref, 0, lv_subject_get_int(inst->tone) == STATUS_ISLAND_TONE_ALERT);
}

static void status_island_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    status_island_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->pill_text));
}

