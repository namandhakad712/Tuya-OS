/**
 * @file calc_key_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "calc_key_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * kind;
} calc_key_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t calc_key_get_instance_event;
static void calc_key_get_instance_cb(lv_event_t * e);
static calc_key_t * calc_key_get_instance(lv_obj_t * obj);
static void calc_key_destroy_instance(calc_key_t * inst);
static void calc_key_delete_cb(lv_event_t * e);
static lv_style_t * calc_key_style_card_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_style_card_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_style_pill_cobalt_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_style_pill_jet_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_style_pill_jet_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_key_label_num_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_key_label_op_ref; /* set in create(), read by a binding callback */
static lv_style_t * calc_key_key_label_eq_dark_ref; /* set in create(), read by a binding callback */
static void calc_key_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_button_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_button_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_button_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_button_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_label_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void calc_key_lv_label_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * calc_key_create(lv_obj_t * parent, const char * label)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t key_label_num;
    static lv_style_t key_label_num_dark;
    static lv_style_t key_label_op;
    static lv_style_t key_label_eq_dark;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&key_label_num);
        lv_style_init(&key_label_num_dark);
        lv_style_init(&key_label_op);
        lv_style_init(&key_label_eq_dark);

        lv_style_set_text_color(&key_label_num, lv_color_hex(0x111113));
        lv_style_set_text_color(&key_label_num_dark, lv_color_hex(0xF5F5F7));
        lv_style_set_text_color(&key_label_op, lv_color_hex(0xFFFFFF));
        lv_style_set_text_color(&key_label_eq_dark, lv_color_hex(0x09090B));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(calc_key_get_instance_event == 0) calc_key_get_instance_event = lv_event_register_id();
    calc_key_t * inst = lv_malloc(sizeof(calc_key_t));
    lv_memzero(inst, sizeof(calc_key_t));
    inst->kind = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->kind, CALC_KEY_KIND_NUM);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "calc_key_#");
        lv_obj_add_event_cb(lv_button_0, calc_key_get_instance_cb, calc_key_get_instance_event, inst);
        lv_obj_set_width(lv_button_0, 68);
        lv_obj_set_height(lv_button_0, 46);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_button_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_radius(lv_button_0, RADIUS_MD, 0);

        lv_obj_add_style(lv_button_0, &style_card, 0);
        calc_key_style_card_ref = &style_card;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_button_0_style_enabled_cb, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_card_dark, 0);
        calc_key_style_card_dark_ref = &style_card_dark;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_button_0_style_enabled_cb_2, lv_button_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, calc_key_lv_button_0_style_enabled_cb_2, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_cobalt, 0);
        calc_key_style_pill_cobalt_ref = &style_pill_cobalt;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_button_0_style_enabled_cb_3, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_jet, 0);
        calc_key_style_pill_jet_ref = &style_pill_jet;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_button_0_style_enabled_cb_4, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_jet_dark, 0);
        calc_key_style_pill_jet_dark_ref = &style_pill_jet_dark;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_button_0_style_enabled_cb_5, lv_button_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, calc_key_lv_button_0_style_enabled_cb_5, lv_button_0, inst);
        lv_obj_add_style(lv_button_0, &style_pill_pressed, LV_STATE_PRESSED);
        lv_obj_add_style(lv_button_0, &style_press, LV_STATE_PRESSED);
        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, label);
        lv_obj_set_style_text_font(lv_label_0, font_body_14, 0);
        lv_obj_add_style(lv_label_0, &key_label_num, 0);
        lv_obj_add_style(lv_label_0, &key_label_num_dark, 0);
        calc_key_key_label_num_dark_ref = &key_label_num_dark;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_label_0_style_enabled_cb, lv_label_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, calc_key_lv_label_0_style_enabled_cb, lv_label_0, inst);
        lv_obj_add_style(lv_label_0, &key_label_op, 0);
        calc_key_key_label_op_ref = &key_label_op;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_label_0_style_enabled_cb_2, lv_label_0, inst);
        lv_obj_add_style(lv_label_0, &key_label_eq_dark, 0);
        calc_key_key_label_eq_dark_ref = &key_label_eq_dark;
        lv_subject_add_observer_obj(inst->kind, calc_key_lv_label_0_style_enabled_cb_3, lv_label_0, inst);
        lv_subject_add_observer_obj(subject_theme_dark, calc_key_lv_label_0_style_enabled_cb_3, lv_label_0, inst);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, calc_key_delete_cb, LV_EVENT_DELETE, inst);
    else calc_key_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void calc_key_set_kind(lv_obj_t * obj, calc_key_kind_t kind)
{
    calc_key_t * inst = calc_key_get_instance(obj);
    if(inst) lv_subject_set_int(inst->kind, kind);
}

calc_key_kind_t calc_key_get_kind(lv_obj_t * obj)
{
    calc_key_t * inst = calc_key_get_instance(obj);
    return inst ? (calc_key_kind_t)lv_subject_get_int(inst->kind) : (calc_key_kind_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void calc_key_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static calc_key_t * calc_key_get_instance(lv_obj_t * obj)
{
    calc_key_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, calc_key_get_instance_event, &inst);
    }
    return inst;
}

static void calc_key_destroy_instance(calc_key_t * inst)
{
    lv_subject_delete(inst->kind);
    lv_free(inst);
}

static void calc_key_delete_cb(lv_event_t * e)
{
    calc_key_destroy_instance(lv_event_get_user_data(e));
}

static void calc_key_lv_button_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_style_card_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_NUM);
}

static void calc_key_lv_button_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_style_card_dark_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_NUM && lv_subject_get_int(subject_theme_dark) == 1);
}

static void calc_key_lv_button_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_style_pill_cobalt_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_OP);
}

static void calc_key_lv_button_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_style_pill_jet_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_EQ);
}

static void calc_key_lv_button_0_style_enabled_cb_5(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_style_pill_jet_dark_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_EQ && lv_subject_get_int(subject_theme_dark) == 1);
}

static void calc_key_lv_label_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_key_label_num_dark_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_NUM && lv_subject_get_int(subject_theme_dark) == 1);
}

static void calc_key_lv_label_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_key_label_op_ref, 0, lv_subject_get_int(inst->kind) != CALC_KEY_KIND_NUM);
}

static void calc_key_lv_label_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    calc_key_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, calc_key_key_label_eq_dark_ref, 0, lv_subject_get_int(inst->kind) == CALC_KEY_KIND_EQ && lv_subject_get_int(subject_theme_dark) == 1);
}

