/**
 * @file ai_orb_stage_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "ai_orb_stage_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * skin;

    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} ai_orb_stage_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_rabbit_speak_create(lv_obj_t * obj);

static uint32_t ai_orb_stage_get_instance_event;
static void ai_orb_stage_get_instance_cb(lv_event_t * e);
static ai_orb_stage_t * ai_orb_stage_get_instance(lv_obj_t * obj);
static void ai_orb_stage_destroy_instance(ai_orb_stage_t * inst);
static void ai_orb_stage_delete_cb(lv_event_t * e);
static lv_style_t * ai_orb_stage_style_card_dark_ref; /* set in create(), read by a binding callback */
static void ai_orb_stage_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void ai_orb_stage_bayer_wallpaper_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void ai_orb_stage_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void ai_orb_stage_ai_head_wrap_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void ai_orb_stage_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * ai_orb_stage_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(ai_orb_stage_get_instance_event == 0) ai_orb_stage_get_instance_event = lv_event_register_id();
    ai_orb_stage_t * inst = lv_malloc(sizeof(ai_orb_stage_t));
    lv_memzero(inst, sizeof(ai_orb_stage_t));
    inst->skin = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->skin, AI_ORB_STAGE_SKIN_RABBIT);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "ai_orb_stage_#");
        lv_obj_add_event_cb(lv_button_0, ai_orb_stage_get_instance_cb, ai_orb_stage_get_instance_event, inst);
        lv_obj_set_width(lv_button_0, lv_pct(100));
        lv_obj_set_height(lv_button_0, 164);
        lv_obj_set_style_clip_corner(lv_button_0, true, 0);
        lv_obj_set_style_pad_all(lv_button_0, 0, 0);

        lv_obj_add_style(lv_button_0, &style_press, LV_STATE_PRESSED);
        lv_obj_add_style(lv_button_0, &style_card, 0);
        lv_obj_add_style(lv_button_0, &style_card_dark, 0);
        ai_orb_stage_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(subject_theme_dark, ai_orb_stage_lv_button_0_style_enabled_cb, lv_button_0, NULL);
        lv_obj_t * bayer_wallpaper_0 = bayer_wallpaper_create(lv_button_0);
        lv_subject_add_observer_obj(inst->skin, ai_orb_stage_bayer_wallpaper_0_hidden_binding_cb, bayer_wallpaper_0, inst);
        lv_subject_add_observer_obj(inst->skin, ai_orb_stage_bayer_wallpaper_0_pattern_variant_binding_cb, bayer_wallpaper_0, inst);

        lv_obj_t * ai_head_wrap = lv_obj_create(lv_button_0);
        lv_obj_set_name(ai_head_wrap, "ai_head_wrap");
        lv_obj_set_width(ai_head_wrap, 160);
        lv_obj_set_height(ai_head_wrap, 132);
        lv_obj_set_align(ai_head_wrap, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(inst->skin, ai_orb_stage_ai_head_wrap_hidden_binding_cb, ai_head_wrap, inst);
        lv_obj_set_clickable(ai_head_wrap, false);
        lv_obj_set_scrollable(ai_head_wrap, false);
        lv_obj_add_style(ai_head_wrap, &style_clean, 0);
        lv_obj_t * lv_obj_0 = lv_obj_create(ai_head_wrap);
        lv_obj_set_x(lv_obj_0, 46);
        lv_obj_set_y(lv_obj_0, 4);
        lv_obj_set_width(lv_obj_0, 22);
        lv_obj_set_height(lv_obj_0, 52);
        lv_obj_set_style_bg_color(lv_obj_0, COL_SUBTLE_LIGHT, 0);
        lv_obj_set_style_border_color(lv_obj_0, COL_INK_LIGHT, 0);
        lv_obj_set_style_border_width(lv_obj_0, 2, 0);
        lv_obj_set_style_radius(lv_obj_0, 11, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(ai_head_wrap);
        lv_obj_set_x(lv_obj_1, 92);
        lv_obj_set_y(lv_obj_1, 4);
        lv_obj_set_width(lv_obj_1, 22);
        lv_obj_set_height(lv_obj_1, 52);
        lv_obj_set_style_bg_color(lv_obj_1, COL_SUBTLE_LIGHT, 0);
        lv_obj_set_style_border_color(lv_obj_1, COL_INK_LIGHT, 0);
        lv_obj_set_style_border_width(lv_obj_1, 2, 0);
        lv_obj_set_style_radius(lv_obj_1, 11, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(ai_head_wrap);
        lv_obj_set_x(lv_obj_2, 34);
        lv_obj_set_y(lv_obj_2, 46);
        lv_obj_set_width(lv_obj_2, 92);
        lv_obj_set_height(lv_obj_2, 68);
        lv_obj_set_style_bg_color(lv_obj_2, COL_SUBTLE_LIGHT, 0);
        lv_obj_set_style_border_color(lv_obj_2, COL_INK_LIGHT, 0);
        lv_obj_set_style_border_width(lv_obj_2, 2, 0);
        lv_obj_set_style_radius(lv_obj_2, 28, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(ai_head_wrap);
        lv_obj_set_x(lv_obj_3, 58);
        lv_obj_set_y(lv_obj_3, 70);
        lv_obj_set_width(lv_obj_3, 8);
        lv_obj_set_height(lv_obj_3, 8);
        lv_obj_set_style_bg_color(lv_obj_3, COL_INK_LIGHT, 0);
        lv_obj_set_style_radius(lv_obj_3, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(ai_head_wrap);
        lv_obj_set_x(lv_obj_4, 94);
        lv_obj_set_y(lv_obj_4, 70);
        lv_obj_set_width(lv_obj_4, 8);
        lv_obj_set_height(lv_obj_4, 8);
        lv_obj_set_style_bg_color(lv_obj_4, COL_INK_LIGHT, 0);
        lv_obj_set_style_radius(lv_obj_4, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);

        lv_obj_t * ai_mouth = lv_obj_create(ai_head_wrap);
        lv_obj_set_name(ai_mouth, "ai_mouth");
        lv_obj_set_x(ai_mouth, 72);
        lv_obj_set_y(ai_mouth, 88);
        lv_obj_set_width(ai_mouth, 16);
        lv_obj_set_height(ai_mouth, 8);
        lv_obj_set_style_bg_color(ai_mouth, COL_COBALT, 0);
        lv_obj_set_style_radius(ai_mouth, RADIUS_PILL, 0);
        lv_obj_set_style_border_width(ai_mouth, 0, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_subject_add_observer_obj(subject_ai_talking, ai_orb_stage_lv_label_0_text_binding_cb, lv_label_0, NULL);
        lv_obj_set_align(lv_label_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_0, -8);
        lv_obj_add_style(lv_label_0, &style_txt_cobalt, 0);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _AI_ORB_STAGE_TIMELINE_CNT);
        at_array[AI_ORB_STAGE_TIMELINE_TIMELINE_RABBIT_SPEAK] = timeline_timeline_rabbit_speak_create(lv_button_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_button_0, LV_EVENT_CLICKED, ai_orb_stage_get_timeline(lv_button_0, AI_ORB_STAGE_TIMELINE_TIMELINE_RABBIT_SPEAK), 0, false);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, ai_orb_stage_delete_cb, LV_EVENT_DELETE, inst);
    else ai_orb_stage_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void ai_orb_stage_set_skin(lv_obj_t * obj, ai_orb_stage_skin_t skin)
{
    ai_orb_stage_t * inst = ai_orb_stage_get_instance(obj);
    if(inst) lv_subject_set_int(inst->skin, skin);
}

ai_orb_stage_skin_t ai_orb_stage_get_skin(lv_obj_t * obj)
{
    ai_orb_stage_t * inst = ai_orb_stage_get_instance(obj);
    return inst ? (ai_orb_stage_skin_t)lv_subject_get_int(inst->skin) : (ai_orb_stage_skin_t)0;
}

lv_anim_timeline_t * ai_orb_stage_get_timeline(lv_obj_t * obj, ai_orb_stage_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _AI_ORB_STAGE_TIMELINE_CNT) {
        LV_LOG_WARN("ai_orb_stage has no timeline with %d ID", timeline_id);
        return NULL;
    }

    ai_orb_stage_t * inst = ai_orb_stage_get_instance(obj);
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

static lv_anim_timeline_t * timeline_timeline_rabbit_speak_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "ai_mouth"));
    lv_anim_set_values(&a, 6, 20);
    lv_anim_set_duration(&a, 160);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "ai_mouth"));
    lv_anim_set_values(&a, 20, 8);
    lv_anim_set_duration(&a, 160);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 160, &a);

    selector_and_prop = ((LV_STYLE_TRANSLATE_Y & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "ai_head_wrap"));
    lv_anim_set_values(&a, 0, -5);
    lv_anim_set_duration(&a, 180);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_TRANSLATE_Y & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "ai_head_wrap"));
    lv_anim_set_values(&a, -5, 0);
    lv_anim_set_duration(&a, 180);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in);
    lv_anim_timeline_add(at, 180, &a);

    return at;
}

static void ai_orb_stage_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static ai_orb_stage_t * ai_orb_stage_get_instance(lv_obj_t * obj)
{
    ai_orb_stage_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, ai_orb_stage_get_instance_event, &inst);
    }
    return inst;
}

static void ai_orb_stage_destroy_instance(ai_orb_stage_t * inst)
{
    lv_subject_delete(inst->skin);
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void ai_orb_stage_delete_cb(lv_event_t * e)
{
    ai_orb_stage_destroy_instance(lv_event_get_user_data(e));
}

static void ai_orb_stage_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, ai_orb_stage_style_card_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void ai_orb_stage_bayer_wallpaper_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    ai_orb_stage_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->skin) == AI_ORB_STAGE_SKIN_RABBIT);
}

static void ai_orb_stage_bayer_wallpaper_0_pattern_variant_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    ai_orb_stage_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bayer_wallpaper_set_pattern(obj, lv_subject_get_int(inst->skin) == AI_ORB_STAGE_SKIN_THERMAL ? BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN : lv_subject_get_int(inst->skin) == AI_ORB_STAGE_SKIN_GLOBE ? BAYER_WALLPAPER_PATTERN_TILE_GLOBE : BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE);
}

static void ai_orb_stage_ai_head_wrap_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    ai_orb_stage_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->skin) != AI_ORB_STAGE_SKIN_RABBIT);
}

static void ai_orb_stage_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_ai_talking) == 1 ? "SPEAKING" : "TAP TO TALK");
}

