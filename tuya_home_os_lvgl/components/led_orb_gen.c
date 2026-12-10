/**
 * @file led_orb_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "led_orb_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * on;

    /* A plain <prop> a binding froze. The runtime inlines it, because it
     * re-parses the view per instance; the generator compiles once, so the value
     * is kept here and read back in the callback. A plain field, not a subject:
     * nothing ever notifies on it. */
    char * pulse_snapshot;
    lv_color_t color_snapshot;

    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;

    /* One bit per `{…}` trigger, so only a false-to-true edge fires */
    uint8_t play_timeline_event_lv_obj_0_prev : 1;
    uint8_t play_timeline_event_lv_obj_0_2_prev : 1;
    uint8_t play_timeline_event_lv_obj_0_3_prev : 1;
} led_orb_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_blink_create(lv_obj_t * obj);
static lv_anim_timeline_t * timeline_timeline_soothe_create(lv_obj_t * obj);
static lv_anim_timeline_t * timeline_timeline_chase_create(lv_obj_t * obj);

static uint32_t led_orb_get_instance_event;
static void led_orb_get_instance_cb(lv_event_t * e);
static led_orb_t * led_orb_get_instance(lv_obj_t * obj);
static void led_orb_destroy_instance(led_orb_t * inst);
static void led_orb_delete_cb(lv_event_t * e);
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t led_orb_play_timeline_event_trigger_code;
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t led_orb_play_timeline_event_trigger_code_2;
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t led_orb_play_timeline_event_trigger_code_3;
static void led_orb_lv_obj_0_play_timeline_event_cond_cb(lv_observer_t * observer, lv_subject_t * subject);
static void led_orb_lv_obj_0_play_timeline_event_cond_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void led_orb_lv_obj_0_play_timeline_event_cond_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void led_orb_lv_obj_1_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void led_orb_lv_obj_2_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void led_orb_lv_obj_3_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void led_orb_orb_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * led_orb_create(lv_obj_t * parent, int32_t on, lv_color_t color, const char * pulse)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(led_orb_get_instance_event == 0) led_orb_get_instance_event = lv_event_register_id();
    led_orb_t * inst = lv_malloc(sizeof(led_orb_t));
    lv_memzero(inst, sizeof(led_orb_t));
    inst->on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->on, on);
    inst->pulse_snapshot = lv_strdup(pulse);
    inst->color_snapshot = color;

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "led_orb_#");
        lv_obj_add_event_cb(lv_obj_0, led_orb_get_instance_cb, led_orb_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, 140);
        lv_obj_set_height(lv_obj_0, 140);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);

        if(led_orb_play_timeline_event_trigger_code == 0) led_orb_play_timeline_event_trigger_code = lv_event_register_id();
        if(led_orb_play_timeline_event_trigger_code_2 == 0) led_orb_play_timeline_event_trigger_code_2 = lv_event_register_id();
        if(led_orb_play_timeline_event_trigger_code_3 == 0) led_orb_play_timeline_event_trigger_code_3 = lv_event_register_id();
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 120);
        lv_obj_set_height(lv_obj_1, 120);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_1, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_1, color, 0);
        lv_subject_add_observer_obj(inst->on, led_orb_lv_obj_1_style_bg_opa_binding_cb, lv_obj_1, inst);
        lv_obj_set_clickable(lv_obj_1, false);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 86);
        lv_obj_set_height(lv_obj_2, 86);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_2, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_2, color, 0);
        lv_subject_add_observer_obj(inst->on, led_orb_lv_obj_2_style_bg_opa_binding_cb, lv_obj_2, inst);
        lv_obj_set_clickable(lv_obj_2, false);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 56);
        lv_obj_set_height(lv_obj_3, 56);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_bg_color(lv_obj_3, color, 0);
        lv_subject_add_observer_obj(inst->on, led_orb_lv_obj_3_style_bg_opa_binding_cb, lv_obj_3, inst);
        lv_obj_set_clickable(lv_obj_3, false);

        lv_obj_t * orb = lv_obj_create(lv_obj_0);
        lv_obj_set_name(orb, "orb");
        lv_obj_set_width(orb, 34);
        lv_obj_set_height(orb, 34);
        lv_obj_set_align(orb, LV_ALIGN_CENTER);
        lv_obj_set_style_radius(orb, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(orb, 0, 0);
        lv_subject_add_observer_obj(inst->on, led_orb_orb_style_bg_color_binding_cb, orb, inst);
        lv_obj_set_style_bg_opa(orb, (255 * 100 / 100), 0);
        lv_obj_set_clickable(orb, false);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _LED_ORB_TIMELINE_CNT);
        at_array[LED_ORB_TIMELINE_TIMELINE_BLINK] = timeline_timeline_blink_create(lv_obj_0);
        at_array[LED_ORB_TIMELINE_TIMELINE_SOOTHE] = timeline_timeline_soothe_create(lv_obj_0);
        at_array[LED_ORB_TIMELINE_TIMELINE_CHASE] = timeline_timeline_chase_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_obj_0, led_orb_play_timeline_event_trigger_code, led_orb_get_timeline(lv_obj_0, LED_ORB_TIMELINE_TIMELINE_BLINK), 0, false);
        lv_subject_add_observer_obj(inst->on, led_orb_lv_obj_0_play_timeline_event_cond_cb, lv_obj_0, inst);
        lv_obj_add_play_timeline_event(lv_obj_0, led_orb_play_timeline_event_trigger_code_2, led_orb_get_timeline(lv_obj_0, LED_ORB_TIMELINE_TIMELINE_SOOTHE), 0, false);
        lv_subject_add_observer_obj(inst->on, led_orb_lv_obj_0_play_timeline_event_cond_cb_2, lv_obj_0, inst);
        lv_obj_add_play_timeline_event(lv_obj_0, led_orb_play_timeline_event_trigger_code_3, led_orb_get_timeline(lv_obj_0, LED_ORB_TIMELINE_TIMELINE_CHASE), 0, false);
        lv_subject_add_observer_obj(inst->on, led_orb_lv_obj_0_play_timeline_event_cond_cb_3, lv_obj_0, inst);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, led_orb_delete_cb, LV_EVENT_DELETE, inst);
    else led_orb_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void led_orb_set_on(lv_obj_t * obj, int32_t on)
{
    led_orb_t * inst = led_orb_get_instance(obj);
    if(inst) lv_subject_set_int(inst->on, on);
}

int32_t led_orb_get_on(lv_obj_t * obj)
{
    led_orb_t * inst = led_orb_get_instance(obj);
    return inst ? (int32_t)lv_subject_get_int(inst->on) : (int32_t)0;
}

lv_anim_timeline_t * led_orb_get_timeline(lv_obj_t * obj, led_orb_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _LED_ORB_TIMELINE_CNT) {
        LV_LOG_WARN("led_orb has no timeline with %d ID", timeline_id);
        return NULL;
    }

    led_orb_t * inst = led_orb_get_instance(obj);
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

static lv_anim_timeline_t * timeline_timeline_blink_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_set_repeat_count(at, LV_ANIM_REPEAT_INFINITE);
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 255, 40);
    lv_anim_set_duration(&a, 320);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 40, 255);
    lv_anim_set_duration(&a, 320);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 320, &a);

    return at;
}

static lv_anim_timeline_t * timeline_timeline_soothe_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_set_repeat_count(at, LV_ANIM_REPEAT_INFINITE);
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 120, 255);
    lv_anim_set_duration(&a, 2400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 255, 120);
    lv_anim_set_duration(&a, 2400);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 2400, &a);

    return at;
}

static lv_anim_timeline_t * timeline_timeline_chase_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_set_repeat_count(at, LV_ANIM_REPEAT_INFINITE);
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 255, 90);
    lv_anim_set_duration(&a, 450);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_linear);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 90, 255);
    lv_anim_set_duration(&a, 450);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_linear);
    lv_anim_timeline_add(at, 450, &a);

    return at;
}

static void led_orb_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static led_orb_t * led_orb_get_instance(lv_obj_t * obj)
{
    led_orb_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, led_orb_get_instance_event, &inst);
    }
    return inst;
}

static void led_orb_destroy_instance(led_orb_t * inst)
{
    lv_subject_delete(inst->on);
    lv_free(inst->pulse_snapshot);
    if(inst->timelines) {
        for(uint32_t i = 0; i < 3; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void led_orb_delete_cb(lv_event_t * e)
{
    led_orb_destroy_instance(lv_event_get_user_data(e));
}

static void led_orb_lv_obj_0_play_timeline_event_cond_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bool now = (lv_streq(inst->pulse_snapshot, "blink") && lv_subject_get_int(inst->on) == 1);
    if(now && !inst->play_timeline_event_lv_obj_0_prev) lv_obj_send_event(obj, led_orb_play_timeline_event_trigger_code, NULL);
    inst->play_timeline_event_lv_obj_0_prev = now;
}

static void led_orb_lv_obj_0_play_timeline_event_cond_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bool now = (lv_streq(inst->pulse_snapshot, "soothe") && lv_subject_get_int(inst->on) == 1);
    if(now && !inst->play_timeline_event_lv_obj_0_2_prev) lv_obj_send_event(obj, led_orb_play_timeline_event_trigger_code_2, NULL);
    inst->play_timeline_event_lv_obj_0_2_prev = now;
}

static void led_orb_lv_obj_0_play_timeline_event_cond_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bool now = (lv_streq(inst->pulse_snapshot, "chase") && lv_subject_get_int(inst->on) == 1);
    if(now && !inst->play_timeline_event_lv_obj_0_3_prev) lv_obj_send_event(obj, led_orb_play_timeline_event_trigger_code_3, NULL);
    inst->play_timeline_event_lv_obj_0_3_prev = now;
}

static void led_orb_lv_obj_1_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_opa(obj, lv_subject_get_int(inst->on) == 1 ? 26 : 10, 0);
}

static void led_orb_lv_obj_2_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_opa(obj, lv_subject_get_int(inst->on) == 1 ? 56 : 20, 0);
}

static void led_orb_lv_obj_3_style_bg_opa_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_opa(obj, lv_subject_get_int(inst->on) == 1 ? 140 : 46, 0);
}

static void led_orb_orb_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_orb_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(inst->on) == 1 ? inst->color_snapshot : lv_color_hex(0x2A3340), 0);
}

