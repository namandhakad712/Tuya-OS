/**
 * @file face_thermal_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "face_thermal_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} face_thermal_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_pulse_create(lv_obj_t * obj);

static uint32_t face_thermal_get_instance_event;
static void face_thermal_get_instance_cb(lv_event_t * e);
static face_thermal_t * face_thermal_get_instance(lv_obj_t * obj);
static void face_thermal_destroy_instance(face_thermal_t * inst);
static void face_thermal_delete_cb(lv_event_t * e);
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t face_thermal_play_timeline_event_trigger_code;
static void face_thermal_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void face_thermal_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * face_thermal_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(face_thermal_get_instance_event == 0) face_thermal_get_instance_event = lv_event_register_id();
    face_thermal_t * inst = lv_malloc(sizeof(face_thermal_t));
    lv_memzero(inst, sizeof(face_thermal_t));

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "face_thermal_#");
        lv_obj_add_event_cb(lv_obj_0, face_thermal_get_instance_cb, face_thermal_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 216);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_CARD, 0);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x050507), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        if(face_thermal_play_timeline_event_trigger_code == 0) face_thermal_play_timeline_event_trigger_code = lv_event_register_id();
        lv_obj_t * glow = lv_obj_create(lv_obj_0);
        lv_obj_set_name(glow, "glow");
        lv_obj_set_width(glow, 150);
        lv_obj_set_height(glow, 150);
        lv_obj_set_align(glow, LV_ALIGN_CENTER);
        lv_obj_set_y(glow, -8);
        lv_obj_set_style_radius(glow, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(glow, 0, 0);
        lv_obj_set_style_bg_grad_dir(glow, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_color(glow, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_grad_color(glow, COL_AURORA, 0);
        lv_obj_set_style_bg_opa(glow, (255 * 40 / 100), 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 12, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &style_clean, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &style_clean, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_0, "THERMAL PULSE");
        lv_obj_set_style_text_color(lv_label_0, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_0, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_subject_add_observer_obj(subject_date_str, face_thermal_lv_label_1_text_binding_cb, lv_label_1, NULL);
        lv_obj_set_style_text_color(lv_label_1, COL_SOFT, 0);
        lv_obj_set_style_text_font(lv_label_1, font_micro, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_subject_add_observer_obj(subject_time_str, face_thermal_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(lv_label_2, COL_WHITE, 0);
        lv_obj_set_style_text_font(lv_label_2, font_serif_64, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "OLED • IRIDESCENT");
        lv_obj_set_style_text_color(lv_label_3, COL_PEACH, 0);
        lv_obj_set_style_text_font(lv_label_3, font_micro, 0);
        lv_obj_set_style_text_letter_space(lv_label_3, 2, 0);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _FACE_THERMAL_TIMELINE_CNT);
        at_array[FACE_THERMAL_TIMELINE_TIMELINE_PULSE] = timeline_timeline_pulse_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_obj_0, face_thermal_play_timeline_event_trigger_code, face_thermal_get_timeline(lv_obj_0, FACE_THERMAL_TIMELINE_TIMELINE_PULSE), 0, false);
        if(true) lv_obj_send_event(lv_obj_0, face_thermal_play_timeline_event_trigger_code, NULL);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, face_thermal_delete_cb, LV_EVENT_DELETE, inst);
    else face_thermal_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_anim_timeline_t * face_thermal_get_timeline(lv_obj_t * obj, face_thermal_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _FACE_THERMAL_TIMELINE_CNT) {
        LV_LOG_WARN("face_thermal has no timeline with %d ID", timeline_id);
        return NULL;
    }

    face_thermal_t * inst = face_thermal_get_instance(obj);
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

static lv_anim_timeline_t * timeline_timeline_pulse_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_set_repeat_count(at, LV_ANIM_REPEAT_INFINITE);
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "glow"));
    lv_anim_set_values(&a, 90, 255);
    lv_anim_set_duration(&a, 1800);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "glow"));
    lv_anim_set_values(&a, 255, 90);
    lv_anim_set_duration(&a, 1800);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 1800, &a);

    return at;
}

static void face_thermal_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static face_thermal_t * face_thermal_get_instance(lv_obj_t * obj)
{
    face_thermal_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, face_thermal_get_instance_event, &inst);
    }
    return inst;
}

static void face_thermal_destroy_instance(face_thermal_t * inst)
{
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void face_thermal_delete_cb(lv_event_t * e)
{
    face_thermal_destroy_instance(lv_event_get_user_data(e));
}

static void face_thermal_lv_label_1_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_date_str));
}

static void face_thermal_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_time_str));
}

