/**
 * @file bayer_wallpaper_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "bayer_wallpaper_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * pattern;

    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} bayer_wallpaper_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_breath_create(lv_obj_t * obj);

static uint32_t bayer_wallpaper_get_instance_event;
static void bayer_wallpaper_get_instance_cb(lv_event_t * e);
static bayer_wallpaper_t * bayer_wallpaper_get_instance(lv_obj_t * obj);
static void bayer_wallpaper_destroy_instance(bayer_wallpaper_t * inst);
static void bayer_wallpaper_delete_cb(lv_event_t * e);
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t bayer_wallpaper_play_timeline_event_trigger_code;
static void bayer_wallpaper_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bayer_wallpaper_lv_obj_74_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bayer_wallpaper_lv_obj_135_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bayer_wallpaper_lv_obj_190_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bayer_wallpaper_lv_obj_213_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bayer_wallpaper_lv_obj_264_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * bayer_wallpaper_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(bayer_wallpaper_get_instance_event == 0) bayer_wallpaper_get_instance_event = lv_event_register_id();
    bayer_wallpaper_t * inst = lv_malloc(sizeof(bayer_wallpaper_t));
    lv_memzero(inst, sizeof(bayer_wallpaper_t));
    inst->pattern = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->pattern, BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "bayer_wallpaper_#");
        lv_obj_add_event_cb(lv_obj_0, bayer_wallpaper_get_instance_cb, bayer_wallpaper_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_clickable(lv_obj_0, false);

        if(bayer_wallpaper_play_timeline_event_trigger_code == 0) bayer_wallpaper_play_timeline_event_trigger_code = lv_event_register_id();
        lv_obj_add_style(lv_obj_0, &style_clean, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_subject_add_observer_obj(inst->pattern, bayer_wallpaper_lv_obj_1_hidden_binding_cb, lv_obj_1, inst);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_2, 0);
        lv_obj_set_y(lv_obj_2, 0);
        lv_obj_set_width(lv_obj_2, 9);
        lv_obj_set_height(lv_obj_2, 9);
        lv_obj_set_style_bg_color(lv_obj_2, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);
        lv_obj_set_style_radius(lv_obj_2, 1, 0);
        lv_obj_set_clickable(lv_obj_2, false);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_3, 24);
        lv_obj_set_y(lv_obj_3, 0);
        lv_obj_set_width(lv_obj_3, 9);
        lv_obj_set_height(lv_obj_3, 9);
        lv_obj_set_style_bg_color(lv_obj_3, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_radius(lv_obj_3, 1, 0);
        lv_obj_set_clickable(lv_obj_3, false);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_4, 48);
        lv_obj_set_y(lv_obj_4, 0);
        lv_obj_set_width(lv_obj_4, 9);
        lv_obj_set_height(lv_obj_4, 9);
        lv_obj_set_style_bg_color(lv_obj_4, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_radius(lv_obj_4, 1, 0);
        lv_obj_set_clickable(lv_obj_4, false);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_5, 60);
        lv_obj_set_y(lv_obj_5, 0);
        lv_obj_set_width(lv_obj_5, 9);
        lv_obj_set_height(lv_obj_5, 9);
        lv_obj_set_style_bg_color(lv_obj_5, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_style_radius(lv_obj_5, 1, 0);
        lv_obj_set_clickable(lv_obj_5, false);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_6, 72);
        lv_obj_set_y(lv_obj_6, 0);
        lv_obj_set_width(lv_obj_6, 9);
        lv_obj_set_height(lv_obj_6, 9);
        lv_obj_set_style_bg_color(lv_obj_6, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_6, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_obj_set_style_radius(lv_obj_6, 1, 0);
        lv_obj_set_clickable(lv_obj_6, false);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_7, 84);
        lv_obj_set_y(lv_obj_7, 0);
        lv_obj_set_width(lv_obj_7, 9);
        lv_obj_set_height(lv_obj_7, 9);
        lv_obj_set_style_bg_color(lv_obj_7, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_7, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_7, 0, 0);
        lv_obj_set_style_radius(lv_obj_7, 1, 0);
        lv_obj_set_clickable(lv_obj_7, false);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_8, 96);
        lv_obj_set_y(lv_obj_8, 0);
        lv_obj_set_width(lv_obj_8, 9);
        lv_obj_set_height(lv_obj_8, 9);
        lv_obj_set_style_bg_color(lv_obj_8, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_8, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_8, 0, 0);
        lv_obj_set_style_radius(lv_obj_8, 1, 0);
        lv_obj_set_clickable(lv_obj_8, false);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_9, 108);
        lv_obj_set_y(lv_obj_9, 0);
        lv_obj_set_width(lv_obj_9, 9);
        lv_obj_set_height(lv_obj_9, 9);
        lv_obj_set_style_bg_color(lv_obj_9, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_9, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_9, 0, 0);
        lv_obj_set_style_radius(lv_obj_9, 1, 0);
        lv_obj_set_clickable(lv_obj_9, false);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_10, 120);
        lv_obj_set_y(lv_obj_10, 0);
        lv_obj_set_width(lv_obj_10, 9);
        lv_obj_set_height(lv_obj_10, 9);
        lv_obj_set_style_bg_color(lv_obj_10, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_10, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_10, 0, 0);
        lv_obj_set_style_radius(lv_obj_10, 1, 0);
        lv_obj_set_clickable(lv_obj_10, false);

        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_11, 144);
        lv_obj_set_y(lv_obj_11, 0);
        lv_obj_set_width(lv_obj_11, 9);
        lv_obj_set_height(lv_obj_11, 9);
        lv_obj_set_style_bg_color(lv_obj_11, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_11, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_11, 0, 0);
        lv_obj_set_style_radius(lv_obj_11, 1, 0);
        lv_obj_set_clickable(lv_obj_11, false);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_12, 168);
        lv_obj_set_y(lv_obj_12, 0);
        lv_obj_set_width(lv_obj_12, 9);
        lv_obj_set_height(lv_obj_12, 9);
        lv_obj_set_style_bg_color(lv_obj_12, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_12, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_12, 0, 0);
        lv_obj_set_style_radius(lv_obj_12, 1, 0);
        lv_obj_set_clickable(lv_obj_12, false);

        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_13, 192);
        lv_obj_set_y(lv_obj_13, 0);
        lv_obj_set_width(lv_obj_13, 9);
        lv_obj_set_height(lv_obj_13, 9);
        lv_obj_set_style_bg_color(lv_obj_13, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_13, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_13, 0, 0);
        lv_obj_set_style_radius(lv_obj_13, 1, 0);
        lv_obj_set_clickable(lv_obj_13, false);

        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_14, 12);
        lv_obj_set_y(lv_obj_14, 12);
        lv_obj_set_width(lv_obj_14, 9);
        lv_obj_set_height(lv_obj_14, 9);
        lv_obj_set_style_bg_color(lv_obj_14, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_14, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_14, 0, 0);
        lv_obj_set_style_radius(lv_obj_14, 1, 0);
        lv_obj_set_clickable(lv_obj_14, false);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_15, 36);
        lv_obj_set_y(lv_obj_15, 12);
        lv_obj_set_width(lv_obj_15, 9);
        lv_obj_set_height(lv_obj_15, 9);
        lv_obj_set_style_bg_color(lv_obj_15, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_15, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_15, 0, 0);
        lv_obj_set_style_radius(lv_obj_15, 1, 0);
        lv_obj_set_clickable(lv_obj_15, false);

        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_16, 60);
        lv_obj_set_y(lv_obj_16, 12);
        lv_obj_set_width(lv_obj_16, 9);
        lv_obj_set_height(lv_obj_16, 9);
        lv_obj_set_style_bg_color(lv_obj_16, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_16, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_16, 0, 0);
        lv_obj_set_style_radius(lv_obj_16, 1, 0);
        lv_obj_set_clickable(lv_obj_16, false);

        lv_obj_t * lv_obj_17 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_17, 84);
        lv_obj_set_y(lv_obj_17, 12);
        lv_obj_set_width(lv_obj_17, 9);
        lv_obj_set_height(lv_obj_17, 9);
        lv_obj_set_style_bg_color(lv_obj_17, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_17, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_17, 0, 0);
        lv_obj_set_style_radius(lv_obj_17, 1, 0);
        lv_obj_set_clickable(lv_obj_17, false);

        lv_obj_t * lv_obj_18 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_18, 108);
        lv_obj_set_y(lv_obj_18, 12);
        lv_obj_set_width(lv_obj_18, 9);
        lv_obj_set_height(lv_obj_18, 9);
        lv_obj_set_style_bg_color(lv_obj_18, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_18, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_18, 0, 0);
        lv_obj_set_style_radius(lv_obj_18, 1, 0);
        lv_obj_set_clickable(lv_obj_18, false);

        lv_obj_t * lv_obj_19 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_19, 132);
        lv_obj_set_y(lv_obj_19, 12);
        lv_obj_set_width(lv_obj_19, 9);
        lv_obj_set_height(lv_obj_19, 9);
        lv_obj_set_style_bg_color(lv_obj_19, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_19, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_19, 0, 0);
        lv_obj_set_style_radius(lv_obj_19, 1, 0);
        lv_obj_set_clickable(lv_obj_19, false);

        lv_obj_t * lv_obj_20 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_20, 156);
        lv_obj_set_y(lv_obj_20, 12);
        lv_obj_set_width(lv_obj_20, 9);
        lv_obj_set_height(lv_obj_20, 9);
        lv_obj_set_style_bg_color(lv_obj_20, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_20, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_20, 0, 0);
        lv_obj_set_style_radius(lv_obj_20, 1, 0);
        lv_obj_set_clickable(lv_obj_20, false);

        lv_obj_t * lv_obj_21 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_21, 0);
        lv_obj_set_y(lv_obj_21, 24);
        lv_obj_set_width(lv_obj_21, 9);
        lv_obj_set_height(lv_obj_21, 9);
        lv_obj_set_style_bg_color(lv_obj_21, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_21, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_21, 0, 0);
        lv_obj_set_style_radius(lv_obj_21, 1, 0);
        lv_obj_set_clickable(lv_obj_21, false);

        lv_obj_t * lv_obj_22 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_22, 24);
        lv_obj_set_y(lv_obj_22, 24);
        lv_obj_set_width(lv_obj_22, 9);
        lv_obj_set_height(lv_obj_22, 9);
        lv_obj_set_style_bg_color(lv_obj_22, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_22, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_22, 0, 0);
        lv_obj_set_style_radius(lv_obj_22, 1, 0);
        lv_obj_set_clickable(lv_obj_22, false);

        lv_obj_t * lv_obj_23 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_23, 48);
        lv_obj_set_y(lv_obj_23, 24);
        lv_obj_set_width(lv_obj_23, 9);
        lv_obj_set_height(lv_obj_23, 9);
        lv_obj_set_style_bg_color(lv_obj_23, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_23, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_23, 0, 0);
        lv_obj_set_style_radius(lv_obj_23, 1, 0);
        lv_obj_set_clickable(lv_obj_23, false);

        lv_obj_t * lv_obj_24 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_24, 72);
        lv_obj_set_y(lv_obj_24, 24);
        lv_obj_set_width(lv_obj_24, 9);
        lv_obj_set_height(lv_obj_24, 9);
        lv_obj_set_style_bg_color(lv_obj_24, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_24, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_24, 0, 0);
        lv_obj_set_style_radius(lv_obj_24, 1, 0);
        lv_obj_set_clickable(lv_obj_24, false);

        lv_obj_t * lv_obj_25 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_25, 96);
        lv_obj_set_y(lv_obj_25, 24);
        lv_obj_set_width(lv_obj_25, 9);
        lv_obj_set_height(lv_obj_25, 9);
        lv_obj_set_style_bg_color(lv_obj_25, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_25, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_25, 0, 0);
        lv_obj_set_style_radius(lv_obj_25, 1, 0);
        lv_obj_set_clickable(lv_obj_25, false);

        lv_obj_t * lv_obj_26 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_26, 120);
        lv_obj_set_y(lv_obj_26, 24);
        lv_obj_set_width(lv_obj_26, 9);
        lv_obj_set_height(lv_obj_26, 9);
        lv_obj_set_style_bg_color(lv_obj_26, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_26, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_26, 0, 0);
        lv_obj_set_style_radius(lv_obj_26, 1, 0);
        lv_obj_set_clickable(lv_obj_26, false);

        lv_obj_t * lv_obj_27 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_27, 144);
        lv_obj_set_y(lv_obj_27, 24);
        lv_obj_set_width(lv_obj_27, 9);
        lv_obj_set_height(lv_obj_27, 9);
        lv_obj_set_style_bg_color(lv_obj_27, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_27, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_27, 0, 0);
        lv_obj_set_style_radius(lv_obj_27, 1, 0);
        lv_obj_set_clickable(lv_obj_27, false);

        lv_obj_t * lv_obj_28 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_28, 168);
        lv_obj_set_y(lv_obj_28, 24);
        lv_obj_set_width(lv_obj_28, 9);
        lv_obj_set_height(lv_obj_28, 9);
        lv_obj_set_style_bg_color(lv_obj_28, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_28, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_28, 0, 0);
        lv_obj_set_style_radius(lv_obj_28, 1, 0);
        lv_obj_set_clickable(lv_obj_28, false);

        lv_obj_t * lv_obj_29 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_29, 192);
        lv_obj_set_y(lv_obj_29, 24);
        lv_obj_set_width(lv_obj_29, 9);
        lv_obj_set_height(lv_obj_29, 9);
        lv_obj_set_style_bg_color(lv_obj_29, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_29, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_29, 0, 0);
        lv_obj_set_style_radius(lv_obj_29, 1, 0);
        lv_obj_set_clickable(lv_obj_29, false);

        lv_obj_t * lv_obj_30 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_30, 216);
        lv_obj_set_y(lv_obj_30, 24);
        lv_obj_set_width(lv_obj_30, 9);
        lv_obj_set_height(lv_obj_30, 9);
        lv_obj_set_style_bg_color(lv_obj_30, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_30, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_30, 0, 0);
        lv_obj_set_style_radius(lv_obj_30, 1, 0);
        lv_obj_set_clickable(lv_obj_30, false);

        lv_obj_t * lv_obj_31 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_31, 36);
        lv_obj_set_y(lv_obj_31, 36);
        lv_obj_set_width(lv_obj_31, 9);
        lv_obj_set_height(lv_obj_31, 9);
        lv_obj_set_style_bg_color(lv_obj_31, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_31, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_31, 0, 0);
        lv_obj_set_style_radius(lv_obj_31, 1, 0);
        lv_obj_set_clickable(lv_obj_31, false);

        lv_obj_t * lv_obj_32 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_32, 84);
        lv_obj_set_y(lv_obj_32, 36);
        lv_obj_set_width(lv_obj_32, 9);
        lv_obj_set_height(lv_obj_32, 9);
        lv_obj_set_style_bg_color(lv_obj_32, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_32, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_32, 0, 0);
        lv_obj_set_style_radius(lv_obj_32, 1, 0);
        lv_obj_set_clickable(lv_obj_32, false);

        lv_obj_t * lv_obj_33 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_33, 132);
        lv_obj_set_y(lv_obj_33, 36);
        lv_obj_set_width(lv_obj_33, 9);
        lv_obj_set_height(lv_obj_33, 9);
        lv_obj_set_style_bg_color(lv_obj_33, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_33, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_33, 0, 0);
        lv_obj_set_style_radius(lv_obj_33, 1, 0);
        lv_obj_set_clickable(lv_obj_33, false);

        lv_obj_t * lv_obj_34 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_34, 0);
        lv_obj_set_y(lv_obj_34, 48);
        lv_obj_set_width(lv_obj_34, 9);
        lv_obj_set_height(lv_obj_34, 9);
        lv_obj_set_style_bg_color(lv_obj_34, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_34, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_34, 0, 0);
        lv_obj_set_style_radius(lv_obj_34, 1, 0);
        lv_obj_set_clickable(lv_obj_34, false);

        lv_obj_t * lv_obj_35 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_35, 24);
        lv_obj_set_y(lv_obj_35, 48);
        lv_obj_set_width(lv_obj_35, 9);
        lv_obj_set_height(lv_obj_35, 9);
        lv_obj_set_style_bg_color(lv_obj_35, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_35, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_35, 0, 0);
        lv_obj_set_style_radius(lv_obj_35, 1, 0);
        lv_obj_set_clickable(lv_obj_35, false);

        lv_obj_t * lv_obj_36 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_36, 48);
        lv_obj_set_y(lv_obj_36, 48);
        lv_obj_set_width(lv_obj_36, 9);
        lv_obj_set_height(lv_obj_36, 9);
        lv_obj_set_style_bg_color(lv_obj_36, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_36, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_36, 0, 0);
        lv_obj_set_style_radius(lv_obj_36, 1, 0);
        lv_obj_set_clickable(lv_obj_36, false);

        lv_obj_t * lv_obj_37 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_37, 72);
        lv_obj_set_y(lv_obj_37, 48);
        lv_obj_set_width(lv_obj_37, 9);
        lv_obj_set_height(lv_obj_37, 9);
        lv_obj_set_style_bg_color(lv_obj_37, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_37, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_37, 0, 0);
        lv_obj_set_style_radius(lv_obj_37, 1, 0);
        lv_obj_set_clickable(lv_obj_37, false);

        lv_obj_t * lv_obj_38 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_38, 96);
        lv_obj_set_y(lv_obj_38, 48);
        lv_obj_set_width(lv_obj_38, 9);
        lv_obj_set_height(lv_obj_38, 9);
        lv_obj_set_style_bg_color(lv_obj_38, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_38, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_38, 0, 0);
        lv_obj_set_style_radius(lv_obj_38, 1, 0);
        lv_obj_set_clickable(lv_obj_38, false);

        lv_obj_t * lv_obj_39 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_39, 120);
        lv_obj_set_y(lv_obj_39, 48);
        lv_obj_set_width(lv_obj_39, 9);
        lv_obj_set_height(lv_obj_39, 9);
        lv_obj_set_style_bg_color(lv_obj_39, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_39, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_39, 0, 0);
        lv_obj_set_style_radius(lv_obj_39, 1, 0);
        lv_obj_set_clickable(lv_obj_39, false);

        lv_obj_t * lv_obj_40 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_40, 144);
        lv_obj_set_y(lv_obj_40, 48);
        lv_obj_set_width(lv_obj_40, 9);
        lv_obj_set_height(lv_obj_40, 9);
        lv_obj_set_style_bg_color(lv_obj_40, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_40, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_40, 0, 0);
        lv_obj_set_style_radius(lv_obj_40, 1, 0);
        lv_obj_set_clickable(lv_obj_40, false);

        lv_obj_t * lv_obj_41 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_41, 168);
        lv_obj_set_y(lv_obj_41, 48);
        lv_obj_set_width(lv_obj_41, 9);
        lv_obj_set_height(lv_obj_41, 9);
        lv_obj_set_style_bg_color(lv_obj_41, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_41, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_41, 0, 0);
        lv_obj_set_style_radius(lv_obj_41, 1, 0);
        lv_obj_set_clickable(lv_obj_41, false);

        lv_obj_t * lv_obj_42 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_42, 192);
        lv_obj_set_y(lv_obj_42, 48);
        lv_obj_set_width(lv_obj_42, 9);
        lv_obj_set_height(lv_obj_42, 9);
        lv_obj_set_style_bg_color(lv_obj_42, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_42, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_42, 0, 0);
        lv_obj_set_style_radius(lv_obj_42, 1, 0);
        lv_obj_set_clickable(lv_obj_42, false);

        lv_obj_t * lv_obj_43 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_43, 216);
        lv_obj_set_y(lv_obj_43, 48);
        lv_obj_set_width(lv_obj_43, 9);
        lv_obj_set_height(lv_obj_43, 9);
        lv_obj_set_style_bg_color(lv_obj_43, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_43, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_43, 0, 0);
        lv_obj_set_style_radius(lv_obj_43, 1, 0);
        lv_obj_set_clickable(lv_obj_43, false);

        lv_obj_t * lv_obj_44 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_44, 240);
        lv_obj_set_y(lv_obj_44, 48);
        lv_obj_set_width(lv_obj_44, 9);
        lv_obj_set_height(lv_obj_44, 9);
        lv_obj_set_style_bg_color(lv_obj_44, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_44, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_44, 0, 0);
        lv_obj_set_style_radius(lv_obj_44, 1, 0);
        lv_obj_set_clickable(lv_obj_44, false);

        lv_obj_t * lv_obj_45 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_45, 264);
        lv_obj_set_y(lv_obj_45, 48);
        lv_obj_set_width(lv_obj_45, 9);
        lv_obj_set_height(lv_obj_45, 9);
        lv_obj_set_style_bg_color(lv_obj_45, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_45, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_45, 0, 0);
        lv_obj_set_style_radius(lv_obj_45, 1, 0);
        lv_obj_set_clickable(lv_obj_45, false);

        lv_obj_t * lv_obj_46 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_46, 204);
        lv_obj_set_y(lv_obj_46, 60);
        lv_obj_set_width(lv_obj_46, 9);
        lv_obj_set_height(lv_obj_46, 9);
        lv_obj_set_style_bg_color(lv_obj_46, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_46, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_46, 0, 0);
        lv_obj_set_style_radius(lv_obj_46, 1, 0);
        lv_obj_set_clickable(lv_obj_46, false);

        lv_obj_t * lv_obj_47 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_47, 228);
        lv_obj_set_y(lv_obj_47, 60);
        lv_obj_set_width(lv_obj_47, 9);
        lv_obj_set_height(lv_obj_47, 9);
        lv_obj_set_style_bg_color(lv_obj_47, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_47, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_47, 0, 0);
        lv_obj_set_style_radius(lv_obj_47, 1, 0);
        lv_obj_set_clickable(lv_obj_47, false);

        lv_obj_t * lv_obj_48 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_48, 252);
        lv_obj_set_y(lv_obj_48, 60);
        lv_obj_set_width(lv_obj_48, 9);
        lv_obj_set_height(lv_obj_48, 9);
        lv_obj_set_style_bg_color(lv_obj_48, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_48, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_48, 0, 0);
        lv_obj_set_style_radius(lv_obj_48, 1, 0);
        lv_obj_set_clickable(lv_obj_48, false);

        lv_obj_t * lv_obj_49 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_49, 276);
        lv_obj_set_y(lv_obj_49, 60);
        lv_obj_set_width(lv_obj_49, 9);
        lv_obj_set_height(lv_obj_49, 9);
        lv_obj_set_style_bg_color(lv_obj_49, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_49, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_49, 0, 0);
        lv_obj_set_style_radius(lv_obj_49, 1, 0);
        lv_obj_set_clickable(lv_obj_49, false);

        lv_obj_t * lv_obj_50 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_50, 0);
        lv_obj_set_y(lv_obj_50, 72);
        lv_obj_set_width(lv_obj_50, 9);
        lv_obj_set_height(lv_obj_50, 9);
        lv_obj_set_style_bg_color(lv_obj_50, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_50, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_50, 0, 0);
        lv_obj_set_style_radius(lv_obj_50, 1, 0);
        lv_obj_set_clickable(lv_obj_50, false);

        lv_obj_t * lv_obj_51 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_51, 24);
        lv_obj_set_y(lv_obj_51, 72);
        lv_obj_set_width(lv_obj_51, 9);
        lv_obj_set_height(lv_obj_51, 9);
        lv_obj_set_style_bg_color(lv_obj_51, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_51, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_51, 0, 0);
        lv_obj_set_style_radius(lv_obj_51, 1, 0);
        lv_obj_set_clickable(lv_obj_51, false);

        lv_obj_t * lv_obj_52 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_52, 168);
        lv_obj_set_y(lv_obj_52, 72);
        lv_obj_set_width(lv_obj_52, 9);
        lv_obj_set_height(lv_obj_52, 9);
        lv_obj_set_style_bg_color(lv_obj_52, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_52, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_52, 0, 0);
        lv_obj_set_style_radius(lv_obj_52, 1, 0);
        lv_obj_set_clickable(lv_obj_52, false);

        lv_obj_t * lv_obj_53 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_53, 192);
        lv_obj_set_y(lv_obj_53, 72);
        lv_obj_set_width(lv_obj_53, 9);
        lv_obj_set_height(lv_obj_53, 9);
        lv_obj_set_style_bg_color(lv_obj_53, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_53, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_53, 0, 0);
        lv_obj_set_style_radius(lv_obj_53, 1, 0);
        lv_obj_set_clickable(lv_obj_53, false);

        lv_obj_t * lv_obj_54 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_54, 216);
        lv_obj_set_y(lv_obj_54, 72);
        lv_obj_set_width(lv_obj_54, 9);
        lv_obj_set_height(lv_obj_54, 9);
        lv_obj_set_style_bg_color(lv_obj_54, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_54, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_54, 0, 0);
        lv_obj_set_style_radius(lv_obj_54, 1, 0);
        lv_obj_set_clickable(lv_obj_54, false);

        lv_obj_t * lv_obj_55 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_55, 228);
        lv_obj_set_y(lv_obj_55, 72);
        lv_obj_set_width(lv_obj_55, 9);
        lv_obj_set_height(lv_obj_55, 9);
        lv_obj_set_style_bg_color(lv_obj_55, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_55, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_55, 0, 0);
        lv_obj_set_style_radius(lv_obj_55, 1, 0);
        lv_obj_set_clickable(lv_obj_55, false);

        lv_obj_t * lv_obj_56 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_56, 240);
        lv_obj_set_y(lv_obj_56, 72);
        lv_obj_set_width(lv_obj_56, 9);
        lv_obj_set_height(lv_obj_56, 9);
        lv_obj_set_style_bg_color(lv_obj_56, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_56, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_56, 0, 0);
        lv_obj_set_style_radius(lv_obj_56, 1, 0);
        lv_obj_set_clickable(lv_obj_56, false);

        lv_obj_t * lv_obj_57 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_57, 264);
        lv_obj_set_y(lv_obj_57, 72);
        lv_obj_set_width(lv_obj_57, 9);
        lv_obj_set_height(lv_obj_57, 9);
        lv_obj_set_style_bg_color(lv_obj_57, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_57, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_57, 0, 0);
        lv_obj_set_style_radius(lv_obj_57, 1, 0);
        lv_obj_set_clickable(lv_obj_57, false);

        lv_obj_t * lv_obj_58 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_58, 276);
        lv_obj_set_y(lv_obj_58, 72);
        lv_obj_set_width(lv_obj_58, 9);
        lv_obj_set_height(lv_obj_58, 9);
        lv_obj_set_style_bg_color(lv_obj_58, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_58, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_58, 0, 0);
        lv_obj_set_style_radius(lv_obj_58, 1, 0);
        lv_obj_set_clickable(lv_obj_58, false);

        lv_obj_t * lv_obj_59 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_59, 180);
        lv_obj_set_y(lv_obj_59, 84);
        lv_obj_set_width(lv_obj_59, 9);
        lv_obj_set_height(lv_obj_59, 9);
        lv_obj_set_style_bg_color(lv_obj_59, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_59, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_59, 0, 0);
        lv_obj_set_style_radius(lv_obj_59, 1, 0);
        lv_obj_set_clickable(lv_obj_59, false);

        lv_obj_t * lv_obj_60 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_60, 204);
        lv_obj_set_y(lv_obj_60, 84);
        lv_obj_set_width(lv_obj_60, 9);
        lv_obj_set_height(lv_obj_60, 9);
        lv_obj_set_style_bg_color(lv_obj_60, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_60, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_60, 0, 0);
        lv_obj_set_style_radius(lv_obj_60, 1, 0);
        lv_obj_set_clickable(lv_obj_60, false);

        lv_obj_t * lv_obj_61 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_61, 228);
        lv_obj_set_y(lv_obj_61, 84);
        lv_obj_set_width(lv_obj_61, 9);
        lv_obj_set_height(lv_obj_61, 9);
        lv_obj_set_style_bg_color(lv_obj_61, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_61, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_61, 0, 0);
        lv_obj_set_style_radius(lv_obj_61, 1, 0);
        lv_obj_set_clickable(lv_obj_61, false);

        lv_obj_t * lv_obj_62 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_62, 252);
        lv_obj_set_y(lv_obj_62, 84);
        lv_obj_set_width(lv_obj_62, 9);
        lv_obj_set_height(lv_obj_62, 9);
        lv_obj_set_style_bg_color(lv_obj_62, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_62, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_62, 0, 0);
        lv_obj_set_style_radius(lv_obj_62, 1, 0);
        lv_obj_set_clickable(lv_obj_62, false);

        lv_obj_t * lv_obj_63 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_63, 276);
        lv_obj_set_y(lv_obj_63, 84);
        lv_obj_set_width(lv_obj_63, 9);
        lv_obj_set_height(lv_obj_63, 9);
        lv_obj_set_style_bg_color(lv_obj_63, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_63, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_63, 0, 0);
        lv_obj_set_style_radius(lv_obj_63, 1, 0);
        lv_obj_set_clickable(lv_obj_63, false);

        lv_obj_t * lv_obj_64 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_64, 0);
        lv_obj_set_y(lv_obj_64, 96);
        lv_obj_set_width(lv_obj_64, 9);
        lv_obj_set_height(lv_obj_64, 9);
        lv_obj_set_style_bg_color(lv_obj_64, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_64, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_64, 0, 0);
        lv_obj_set_style_radius(lv_obj_64, 1, 0);
        lv_obj_set_clickable(lv_obj_64, false);

        lv_obj_t * lv_obj_65 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_65, 24);
        lv_obj_set_y(lv_obj_65, 96);
        lv_obj_set_width(lv_obj_65, 9);
        lv_obj_set_height(lv_obj_65, 9);
        lv_obj_set_style_bg_color(lv_obj_65, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_65, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_65, 0, 0);
        lv_obj_set_style_radius(lv_obj_65, 1, 0);
        lv_obj_set_clickable(lv_obj_65, false);

        lv_obj_t * lv_obj_66 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_66, 48);
        lv_obj_set_y(lv_obj_66, 96);
        lv_obj_set_width(lv_obj_66, 9);
        lv_obj_set_height(lv_obj_66, 9);
        lv_obj_set_style_bg_color(lv_obj_66, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_66, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_66, 0, 0);
        lv_obj_set_style_radius(lv_obj_66, 1, 0);
        lv_obj_set_clickable(lv_obj_66, false);

        lv_obj_t * lv_obj_67 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_67, 144);
        lv_obj_set_y(lv_obj_67, 96);
        lv_obj_set_width(lv_obj_67, 9);
        lv_obj_set_height(lv_obj_67, 9);
        lv_obj_set_style_bg_color(lv_obj_67, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_67, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_67, 0, 0);
        lv_obj_set_style_radius(lv_obj_67, 1, 0);
        lv_obj_set_clickable(lv_obj_67, false);

        lv_obj_t * lv_obj_68 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_68, 168);
        lv_obj_set_y(lv_obj_68, 96);
        lv_obj_set_width(lv_obj_68, 9);
        lv_obj_set_height(lv_obj_68, 9);
        lv_obj_set_style_bg_color(lv_obj_68, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_68, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_68, 0, 0);
        lv_obj_set_style_radius(lv_obj_68, 1, 0);
        lv_obj_set_clickable(lv_obj_68, false);

        lv_obj_t * lv_obj_69 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_69, 192);
        lv_obj_set_y(lv_obj_69, 96);
        lv_obj_set_width(lv_obj_69, 9);
        lv_obj_set_height(lv_obj_69, 9);
        lv_obj_set_style_bg_color(lv_obj_69, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_69, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_69, 0, 0);
        lv_obj_set_style_radius(lv_obj_69, 1, 0);
        lv_obj_set_clickable(lv_obj_69, false);

        lv_obj_t * lv_obj_70 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_70, 216);
        lv_obj_set_y(lv_obj_70, 96);
        lv_obj_set_width(lv_obj_70, 9);
        lv_obj_set_height(lv_obj_70, 9);
        lv_obj_set_style_bg_color(lv_obj_70, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_70, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_70, 0, 0);
        lv_obj_set_style_radius(lv_obj_70, 1, 0);
        lv_obj_set_clickable(lv_obj_70, false);

        lv_obj_t * lv_obj_71 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_71, 240);
        lv_obj_set_y(lv_obj_71, 96);
        lv_obj_set_width(lv_obj_71, 9);
        lv_obj_set_height(lv_obj_71, 9);
        lv_obj_set_style_bg_color(lv_obj_71, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_71, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_71, 0, 0);
        lv_obj_set_style_radius(lv_obj_71, 1, 0);
        lv_obj_set_clickable(lv_obj_71, false);

        lv_obj_t * lv_obj_72 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_72, 252);
        lv_obj_set_y(lv_obj_72, 96);
        lv_obj_set_width(lv_obj_72, 9);
        lv_obj_set_height(lv_obj_72, 9);
        lv_obj_set_style_bg_color(lv_obj_72, lv_color_hex(0x9EA4FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_72, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_72, 0, 0);
        lv_obj_set_style_radius(lv_obj_72, 1, 0);
        lv_obj_set_clickable(lv_obj_72, false);

        lv_obj_t * lv_obj_73 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_73, 264);
        lv_obj_set_y(lv_obj_73, 96);
        lv_obj_set_width(lv_obj_73, 9);
        lv_obj_set_height(lv_obj_73, 9);
        lv_obj_set_style_bg_color(lv_obj_73, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_73, (255 * 38 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_73, 0, 0);
        lv_obj_set_style_radius(lv_obj_73, 1, 0);
        lv_obj_set_clickable(lv_obj_73, false);

        lv_obj_t * lv_obj_74 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_74, lv_pct(100));
        lv_obj_set_height(lv_obj_74, lv_pct(100));
        lv_subject_add_observer_obj(inst->pattern, bayer_wallpaper_lv_obj_74_hidden_binding_cb, lv_obj_74, inst);
        lv_obj_set_style_bg_color(lv_obj_74, lv_color_hex(0x050507), 0);
        lv_obj_set_style_bg_opa(lv_obj_74, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_74, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_74, 0, 0);
        lv_obj_set_scrollable(lv_obj_74, false);
        lv_obj_set_clickable(lv_obj_74, false);
        lv_obj_t * lv_obj_75 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_75, 24);
        lv_obj_set_y(lv_obj_75, 24);
        lv_obj_set_width(lv_obj_75, 9);
        lv_obj_set_height(lv_obj_75, 9);
        lv_obj_set_style_bg_color(lv_obj_75, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_75, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_75, 0, 0);
        lv_obj_set_style_radius(lv_obj_75, 1, 0);
        lv_obj_set_clickable(lv_obj_75, false);

        lv_obj_t * lv_obj_76 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_76, 48);
        lv_obj_set_y(lv_obj_76, 24);
        lv_obj_set_width(lv_obj_76, 9);
        lv_obj_set_height(lv_obj_76, 9);
        lv_obj_set_style_bg_color(lv_obj_76, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_76, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_76, 0, 0);
        lv_obj_set_style_radius(lv_obj_76, 1, 0);
        lv_obj_set_clickable(lv_obj_76, false);

        lv_obj_t * lv_obj_77 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_77, 72);
        lv_obj_set_y(lv_obj_77, 24);
        lv_obj_set_width(lv_obj_77, 9);
        lv_obj_set_height(lv_obj_77, 9);
        lv_obj_set_style_bg_color(lv_obj_77, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_77, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_77, 0, 0);
        lv_obj_set_style_radius(lv_obj_77, 1, 0);
        lv_obj_set_clickable(lv_obj_77, false);

        lv_obj_t * lv_obj_78 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_78, 96);
        lv_obj_set_y(lv_obj_78, 24);
        lv_obj_set_width(lv_obj_78, 9);
        lv_obj_set_height(lv_obj_78, 9);
        lv_obj_set_style_bg_color(lv_obj_78, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_78, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_78, 0, 0);
        lv_obj_set_style_radius(lv_obj_78, 1, 0);
        lv_obj_set_clickable(lv_obj_78, false);

        lv_obj_t * lv_obj_79 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_79, 120);
        lv_obj_set_y(lv_obj_79, 24);
        lv_obj_set_width(lv_obj_79, 9);
        lv_obj_set_height(lv_obj_79, 9);
        lv_obj_set_style_bg_color(lv_obj_79, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_79, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_79, 0, 0);
        lv_obj_set_style_radius(lv_obj_79, 1, 0);
        lv_obj_set_clickable(lv_obj_79, false);

        lv_obj_t * lv_obj_80 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_80, 144);
        lv_obj_set_y(lv_obj_80, 24);
        lv_obj_set_width(lv_obj_80, 9);
        lv_obj_set_height(lv_obj_80, 9);
        lv_obj_set_style_bg_color(lv_obj_80, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_80, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_80, 0, 0);
        lv_obj_set_style_radius(lv_obj_80, 1, 0);
        lv_obj_set_clickable(lv_obj_80, false);

        lv_obj_t * lv_obj_81 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_81, 168);
        lv_obj_set_y(lv_obj_81, 24);
        lv_obj_set_width(lv_obj_81, 9);
        lv_obj_set_height(lv_obj_81, 9);
        lv_obj_set_style_bg_color(lv_obj_81, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_81, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_81, 0, 0);
        lv_obj_set_style_radius(lv_obj_81, 1, 0);
        lv_obj_set_clickable(lv_obj_81, false);

        lv_obj_t * lv_obj_82 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_82, 216);
        lv_obj_set_y(lv_obj_82, 24);
        lv_obj_set_width(lv_obj_82, 9);
        lv_obj_set_height(lv_obj_82, 9);
        lv_obj_set_style_bg_color(lv_obj_82, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_82, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_82, 0, 0);
        lv_obj_set_style_radius(lv_obj_82, 1, 0);
        lv_obj_set_clickable(lv_obj_82, false);

        lv_obj_t * lv_obj_83 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_83, 60);
        lv_obj_set_y(lv_obj_83, 36);
        lv_obj_set_width(lv_obj_83, 9);
        lv_obj_set_height(lv_obj_83, 9);
        lv_obj_set_style_bg_color(lv_obj_83, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_83, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_83, 0, 0);
        lv_obj_set_style_radius(lv_obj_83, 1, 0);
        lv_obj_set_clickable(lv_obj_83, false);

        lv_obj_t * lv_obj_84 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_84, 84);
        lv_obj_set_y(lv_obj_84, 36);
        lv_obj_set_width(lv_obj_84, 9);
        lv_obj_set_height(lv_obj_84, 9);
        lv_obj_set_style_bg_color(lv_obj_84, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_84, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_84, 0, 0);
        lv_obj_set_style_radius(lv_obj_84, 1, 0);
        lv_obj_set_clickable(lv_obj_84, false);

        lv_obj_t * lv_obj_85 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_85, 108);
        lv_obj_set_y(lv_obj_85, 36);
        lv_obj_set_width(lv_obj_85, 9);
        lv_obj_set_height(lv_obj_85, 9);
        lv_obj_set_style_bg_color(lv_obj_85, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_85, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_85, 0, 0);
        lv_obj_set_style_radius(lv_obj_85, 1, 0);
        lv_obj_set_clickable(lv_obj_85, false);

        lv_obj_t * lv_obj_86 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_86, 132);
        lv_obj_set_y(lv_obj_86, 36);
        lv_obj_set_width(lv_obj_86, 9);
        lv_obj_set_height(lv_obj_86, 9);
        lv_obj_set_style_bg_color(lv_obj_86, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_86, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_86, 0, 0);
        lv_obj_set_style_radius(lv_obj_86, 1, 0);
        lv_obj_set_clickable(lv_obj_86, false);

        lv_obj_t * lv_obj_87 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_87, 180);
        lv_obj_set_y(lv_obj_87, 36);
        lv_obj_set_width(lv_obj_87, 9);
        lv_obj_set_height(lv_obj_87, 9);
        lv_obj_set_style_bg_color(lv_obj_87, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_87, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_87, 0, 0);
        lv_obj_set_style_radius(lv_obj_87, 1, 0);
        lv_obj_set_clickable(lv_obj_87, false);

        lv_obj_t * lv_obj_88 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_88, 0);
        lv_obj_set_y(lv_obj_88, 48);
        lv_obj_set_width(lv_obj_88, 9);
        lv_obj_set_height(lv_obj_88, 9);
        lv_obj_set_style_bg_color(lv_obj_88, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_88, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_88, 0, 0);
        lv_obj_set_style_radius(lv_obj_88, 1, 0);
        lv_obj_set_clickable(lv_obj_88, false);

        lv_obj_t * lv_obj_89 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_89, 24);
        lv_obj_set_y(lv_obj_89, 48);
        lv_obj_set_width(lv_obj_89, 9);
        lv_obj_set_height(lv_obj_89, 9);
        lv_obj_set_style_bg_color(lv_obj_89, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_89, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_89, 0, 0);
        lv_obj_set_style_radius(lv_obj_89, 1, 0);
        lv_obj_set_clickable(lv_obj_89, false);

        lv_obj_t * lv_obj_90 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_90, 48);
        lv_obj_set_y(lv_obj_90, 48);
        lv_obj_set_width(lv_obj_90, 9);
        lv_obj_set_height(lv_obj_90, 9);
        lv_obj_set_style_bg_color(lv_obj_90, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_90, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_90, 0, 0);
        lv_obj_set_style_radius(lv_obj_90, 1, 0);
        lv_obj_set_clickable(lv_obj_90, false);

        lv_obj_t * lv_obj_91 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_91, 60);
        lv_obj_set_y(lv_obj_91, 48);
        lv_obj_set_width(lv_obj_91, 9);
        lv_obj_set_height(lv_obj_91, 9);
        lv_obj_set_style_bg_color(lv_obj_91, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_91, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_91, 0, 0);
        lv_obj_set_style_radius(lv_obj_91, 1, 0);
        lv_obj_set_clickable(lv_obj_91, false);

        lv_obj_t * lv_obj_92 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_92, 72);
        lv_obj_set_y(lv_obj_92, 48);
        lv_obj_set_width(lv_obj_92, 9);
        lv_obj_set_height(lv_obj_92, 9);
        lv_obj_set_style_bg_color(lv_obj_92, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_92, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_92, 0, 0);
        lv_obj_set_style_radius(lv_obj_92, 1, 0);
        lv_obj_set_clickable(lv_obj_92, false);

        lv_obj_t * lv_obj_93 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_93, 84);
        lv_obj_set_y(lv_obj_93, 48);
        lv_obj_set_width(lv_obj_93, 9);
        lv_obj_set_height(lv_obj_93, 9);
        lv_obj_set_style_bg_color(lv_obj_93, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_93, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_93, 0, 0);
        lv_obj_set_style_radius(lv_obj_93, 1, 0);
        lv_obj_set_clickable(lv_obj_93, false);

        lv_obj_t * lv_obj_94 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_94, 96);
        lv_obj_set_y(lv_obj_94, 48);
        lv_obj_set_width(lv_obj_94, 9);
        lv_obj_set_height(lv_obj_94, 9);
        lv_obj_set_style_bg_color(lv_obj_94, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_94, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_94, 0, 0);
        lv_obj_set_style_radius(lv_obj_94, 1, 0);
        lv_obj_set_clickable(lv_obj_94, false);

        lv_obj_t * lv_obj_95 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_95, 108);
        lv_obj_set_y(lv_obj_95, 48);
        lv_obj_set_width(lv_obj_95, 9);
        lv_obj_set_height(lv_obj_95, 9);
        lv_obj_set_style_bg_color(lv_obj_95, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_95, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_95, 0, 0);
        lv_obj_set_style_radius(lv_obj_95, 1, 0);
        lv_obj_set_clickable(lv_obj_95, false);

        lv_obj_t * lv_obj_96 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_96, 120);
        lv_obj_set_y(lv_obj_96, 48);
        lv_obj_set_width(lv_obj_96, 9);
        lv_obj_set_height(lv_obj_96, 9);
        lv_obj_set_style_bg_color(lv_obj_96, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_96, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_96, 0, 0);
        lv_obj_set_style_radius(lv_obj_96, 1, 0);
        lv_obj_set_clickable(lv_obj_96, false);

        lv_obj_t * lv_obj_97 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_97, 132);
        lv_obj_set_y(lv_obj_97, 48);
        lv_obj_set_width(lv_obj_97, 9);
        lv_obj_set_height(lv_obj_97, 9);
        lv_obj_set_style_bg_color(lv_obj_97, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_97, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_97, 0, 0);
        lv_obj_set_style_radius(lv_obj_97, 1, 0);
        lv_obj_set_clickable(lv_obj_97, false);

        lv_obj_t * lv_obj_98 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_98, 144);
        lv_obj_set_y(lv_obj_98, 48);
        lv_obj_set_width(lv_obj_98, 9);
        lv_obj_set_height(lv_obj_98, 9);
        lv_obj_set_style_bg_color(lv_obj_98, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_98, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_98, 0, 0);
        lv_obj_set_style_radius(lv_obj_98, 1, 0);
        lv_obj_set_clickable(lv_obj_98, false);

        lv_obj_t * lv_obj_99 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_99, 156);
        lv_obj_set_y(lv_obj_99, 48);
        lv_obj_set_width(lv_obj_99, 9);
        lv_obj_set_height(lv_obj_99, 9);
        lv_obj_set_style_bg_color(lv_obj_99, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_99, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_99, 0, 0);
        lv_obj_set_style_radius(lv_obj_99, 1, 0);
        lv_obj_set_clickable(lv_obj_99, false);

        lv_obj_t * lv_obj_100 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_100, 168);
        lv_obj_set_y(lv_obj_100, 48);
        lv_obj_set_width(lv_obj_100, 9);
        lv_obj_set_height(lv_obj_100, 9);
        lv_obj_set_style_bg_color(lv_obj_100, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_100, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_100, 0, 0);
        lv_obj_set_style_radius(lv_obj_100, 1, 0);
        lv_obj_set_clickable(lv_obj_100, false);

        lv_obj_t * lv_obj_101 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_101, 192);
        lv_obj_set_y(lv_obj_101, 48);
        lv_obj_set_width(lv_obj_101, 9);
        lv_obj_set_height(lv_obj_101, 9);
        lv_obj_set_style_bg_color(lv_obj_101, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_101, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_101, 0, 0);
        lv_obj_set_style_radius(lv_obj_101, 1, 0);
        lv_obj_set_clickable(lv_obj_101, false);

        lv_obj_t * lv_obj_102 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_102, 204);
        lv_obj_set_y(lv_obj_102, 48);
        lv_obj_set_width(lv_obj_102, 9);
        lv_obj_set_height(lv_obj_102, 9);
        lv_obj_set_style_bg_color(lv_obj_102, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_102, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_102, 0, 0);
        lv_obj_set_style_radius(lv_obj_102, 1, 0);
        lv_obj_set_clickable(lv_obj_102, false);

        lv_obj_t * lv_obj_103 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_103, 216);
        lv_obj_set_y(lv_obj_103, 48);
        lv_obj_set_width(lv_obj_103, 9);
        lv_obj_set_height(lv_obj_103, 9);
        lv_obj_set_style_bg_color(lv_obj_103, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_103, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_103, 0, 0);
        lv_obj_set_style_radius(lv_obj_103, 1, 0);
        lv_obj_set_clickable(lv_obj_103, false);

        lv_obj_t * lv_obj_104 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_104, 240);
        lv_obj_set_y(lv_obj_104, 48);
        lv_obj_set_width(lv_obj_104, 9);
        lv_obj_set_height(lv_obj_104, 9);
        lv_obj_set_style_bg_color(lv_obj_104, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_104, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_104, 0, 0);
        lv_obj_set_style_radius(lv_obj_104, 1, 0);
        lv_obj_set_clickable(lv_obj_104, false);

        lv_obj_t * lv_obj_105 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_105, 264);
        lv_obj_set_y(lv_obj_105, 48);
        lv_obj_set_width(lv_obj_105, 9);
        lv_obj_set_height(lv_obj_105, 9);
        lv_obj_set_style_bg_color(lv_obj_105, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_105, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_105, 0, 0);
        lv_obj_set_style_radius(lv_obj_105, 1, 0);
        lv_obj_set_clickable(lv_obj_105, false);

        lv_obj_t * lv_obj_106 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_106, 60);
        lv_obj_set_y(lv_obj_106, 60);
        lv_obj_set_width(lv_obj_106, 9);
        lv_obj_set_height(lv_obj_106, 9);
        lv_obj_set_style_bg_color(lv_obj_106, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_106, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_106, 0, 0);
        lv_obj_set_style_radius(lv_obj_106, 1, 0);
        lv_obj_set_clickable(lv_obj_106, false);

        lv_obj_t * lv_obj_107 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_107, 84);
        lv_obj_set_y(lv_obj_107, 60);
        lv_obj_set_width(lv_obj_107, 9);
        lv_obj_set_height(lv_obj_107, 9);
        lv_obj_set_style_bg_color(lv_obj_107, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_107, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_107, 0, 0);
        lv_obj_set_style_radius(lv_obj_107, 1, 0);
        lv_obj_set_clickable(lv_obj_107, false);

        lv_obj_t * lv_obj_108 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_108, 108);
        lv_obj_set_y(lv_obj_108, 60);
        lv_obj_set_width(lv_obj_108, 9);
        lv_obj_set_height(lv_obj_108, 9);
        lv_obj_set_style_bg_color(lv_obj_108, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_108, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_108, 0, 0);
        lv_obj_set_style_radius(lv_obj_108, 1, 0);
        lv_obj_set_clickable(lv_obj_108, false);

        lv_obj_t * lv_obj_109 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_109, 132);
        lv_obj_set_y(lv_obj_109, 60);
        lv_obj_set_width(lv_obj_109, 9);
        lv_obj_set_height(lv_obj_109, 9);
        lv_obj_set_style_bg_color(lv_obj_109, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_109, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_109, 0, 0);
        lv_obj_set_style_radius(lv_obj_109, 1, 0);
        lv_obj_set_clickable(lv_obj_109, false);

        lv_obj_t * lv_obj_110 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_110, 156);
        lv_obj_set_y(lv_obj_110, 60);
        lv_obj_set_width(lv_obj_110, 9);
        lv_obj_set_height(lv_obj_110, 9);
        lv_obj_set_style_bg_color(lv_obj_110, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_110, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_110, 0, 0);
        lv_obj_set_style_radius(lv_obj_110, 1, 0);
        lv_obj_set_clickable(lv_obj_110, false);

        lv_obj_t * lv_obj_111 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_111, 180);
        lv_obj_set_y(lv_obj_111, 60);
        lv_obj_set_width(lv_obj_111, 9);
        lv_obj_set_height(lv_obj_111, 9);
        lv_obj_set_style_bg_color(lv_obj_111, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_111, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_111, 0, 0);
        lv_obj_set_style_radius(lv_obj_111, 1, 0);
        lv_obj_set_clickable(lv_obj_111, false);

        lv_obj_t * lv_obj_112 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_112, 192);
        lv_obj_set_y(lv_obj_112, 60);
        lv_obj_set_width(lv_obj_112, 9);
        lv_obj_set_height(lv_obj_112, 9);
        lv_obj_set_style_bg_color(lv_obj_112, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_112, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_112, 0, 0);
        lv_obj_set_style_radius(lv_obj_112, 1, 0);
        lv_obj_set_clickable(lv_obj_112, false);

        lv_obj_t * lv_obj_113 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_113, 204);
        lv_obj_set_y(lv_obj_113, 60);
        lv_obj_set_width(lv_obj_113, 9);
        lv_obj_set_height(lv_obj_113, 9);
        lv_obj_set_style_bg_color(lv_obj_113, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_113, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_113, 0, 0);
        lv_obj_set_style_radius(lv_obj_113, 1, 0);
        lv_obj_set_clickable(lv_obj_113, false);

        lv_obj_t * lv_obj_114 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_114, 228);
        lv_obj_set_y(lv_obj_114, 60);
        lv_obj_set_width(lv_obj_114, 9);
        lv_obj_set_height(lv_obj_114, 9);
        lv_obj_set_style_bg_color(lv_obj_114, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_114, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_114, 0, 0);
        lv_obj_set_style_radius(lv_obj_114, 1, 0);
        lv_obj_set_clickable(lv_obj_114, false);

        lv_obj_t * lv_obj_115 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_115, 252);
        lv_obj_set_y(lv_obj_115, 60);
        lv_obj_set_width(lv_obj_115, 9);
        lv_obj_set_height(lv_obj_115, 9);
        lv_obj_set_style_bg_color(lv_obj_115, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_115, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_115, 0, 0);
        lv_obj_set_style_radius(lv_obj_115, 1, 0);
        lv_obj_set_clickable(lv_obj_115, false);

        lv_obj_t * lv_obj_116 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_116, 24);
        lv_obj_set_y(lv_obj_116, 72);
        lv_obj_set_width(lv_obj_116, 9);
        lv_obj_set_height(lv_obj_116, 9);
        lv_obj_set_style_bg_color(lv_obj_116, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_116, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_116, 0, 0);
        lv_obj_set_style_radius(lv_obj_116, 1, 0);
        lv_obj_set_clickable(lv_obj_116, false);

        lv_obj_t * lv_obj_117 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_117, 48);
        lv_obj_set_y(lv_obj_117, 72);
        lv_obj_set_width(lv_obj_117, 9);
        lv_obj_set_height(lv_obj_117, 9);
        lv_obj_set_style_bg_color(lv_obj_117, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_117, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_117, 0, 0);
        lv_obj_set_style_radius(lv_obj_117, 1, 0);
        lv_obj_set_clickable(lv_obj_117, false);

        lv_obj_t * lv_obj_118 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_118, 72);
        lv_obj_set_y(lv_obj_118, 72);
        lv_obj_set_width(lv_obj_118, 9);
        lv_obj_set_height(lv_obj_118, 9);
        lv_obj_set_style_bg_color(lv_obj_118, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_118, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_118, 0, 0);
        lv_obj_set_style_radius(lv_obj_118, 1, 0);
        lv_obj_set_clickable(lv_obj_118, false);

        lv_obj_t * lv_obj_119 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_119, 96);
        lv_obj_set_y(lv_obj_119, 72);
        lv_obj_set_width(lv_obj_119, 9);
        lv_obj_set_height(lv_obj_119, 9);
        lv_obj_set_style_bg_color(lv_obj_119, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_119, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_119, 0, 0);
        lv_obj_set_style_radius(lv_obj_119, 1, 0);
        lv_obj_set_clickable(lv_obj_119, false);

        lv_obj_t * lv_obj_120 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_120, 120);
        lv_obj_set_y(lv_obj_120, 72);
        lv_obj_set_width(lv_obj_120, 9);
        lv_obj_set_height(lv_obj_120, 9);
        lv_obj_set_style_bg_color(lv_obj_120, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_120, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_120, 0, 0);
        lv_obj_set_style_radius(lv_obj_120, 1, 0);
        lv_obj_set_clickable(lv_obj_120, false);

        lv_obj_t * lv_obj_121 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_121, 144);
        lv_obj_set_y(lv_obj_121, 72);
        lv_obj_set_width(lv_obj_121, 9);
        lv_obj_set_height(lv_obj_121, 9);
        lv_obj_set_style_bg_color(lv_obj_121, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_121, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_121, 0, 0);
        lv_obj_set_style_radius(lv_obj_121, 1, 0);
        lv_obj_set_clickable(lv_obj_121, false);

        lv_obj_t * lv_obj_122 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_122, 168);
        lv_obj_set_y(lv_obj_122, 72);
        lv_obj_set_width(lv_obj_122, 9);
        lv_obj_set_height(lv_obj_122, 9);
        lv_obj_set_style_bg_color(lv_obj_122, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_122, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_122, 0, 0);
        lv_obj_set_style_radius(lv_obj_122, 1, 0);
        lv_obj_set_clickable(lv_obj_122, false);

        lv_obj_t * lv_obj_123 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_123, 180);
        lv_obj_set_y(lv_obj_123, 72);
        lv_obj_set_width(lv_obj_123, 9);
        lv_obj_set_height(lv_obj_123, 9);
        lv_obj_set_style_bg_color(lv_obj_123, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_123, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_123, 0, 0);
        lv_obj_set_style_radius(lv_obj_123, 1, 0);
        lv_obj_set_clickable(lv_obj_123, false);

        lv_obj_t * lv_obj_124 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_124, 192);
        lv_obj_set_y(lv_obj_124, 72);
        lv_obj_set_width(lv_obj_124, 9);
        lv_obj_set_height(lv_obj_124, 9);
        lv_obj_set_style_bg_color(lv_obj_124, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_124, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_124, 0, 0);
        lv_obj_set_style_radius(lv_obj_124, 1, 0);
        lv_obj_set_clickable(lv_obj_124, false);

        lv_obj_t * lv_obj_125 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_125, 216);
        lv_obj_set_y(lv_obj_125, 72);
        lv_obj_set_width(lv_obj_125, 9);
        lv_obj_set_height(lv_obj_125, 9);
        lv_obj_set_style_bg_color(lv_obj_125, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_125, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_125, 0, 0);
        lv_obj_set_style_radius(lv_obj_125, 1, 0);
        lv_obj_set_clickable(lv_obj_125, false);

        lv_obj_t * lv_obj_126 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_126, 240);
        lv_obj_set_y(lv_obj_126, 72);
        lv_obj_set_width(lv_obj_126, 9);
        lv_obj_set_height(lv_obj_126, 9);
        lv_obj_set_style_bg_color(lv_obj_126, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_126, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_126, 0, 0);
        lv_obj_set_style_radius(lv_obj_126, 1, 0);
        lv_obj_set_clickable(lv_obj_126, false);

        lv_obj_t * lv_obj_127 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_127, 264);
        lv_obj_set_y(lv_obj_127, 72);
        lv_obj_set_width(lv_obj_127, 9);
        lv_obj_set_height(lv_obj_127, 9);
        lv_obj_set_style_bg_color(lv_obj_127, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_127, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_127, 0, 0);
        lv_obj_set_style_radius(lv_obj_127, 1, 0);
        lv_obj_set_clickable(lv_obj_127, false);

        lv_obj_t * lv_obj_128 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_128, 180);
        lv_obj_set_y(lv_obj_128, 84);
        lv_obj_set_width(lv_obj_128, 9);
        lv_obj_set_height(lv_obj_128, 9);
        lv_obj_set_style_bg_color(lv_obj_128, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_128, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_128, 0, 0);
        lv_obj_set_style_radius(lv_obj_128, 1, 0);
        lv_obj_set_clickable(lv_obj_128, false);

        lv_obj_t * lv_obj_129 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_129, 228);
        lv_obj_set_y(lv_obj_129, 84);
        lv_obj_set_width(lv_obj_129, 9);
        lv_obj_set_height(lv_obj_129, 9);
        lv_obj_set_style_bg_color(lv_obj_129, lv_color_hex(0xC084FC), 0);
        lv_obj_set_style_bg_opa(lv_obj_129, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_129, 0, 0);
        lv_obj_set_style_radius(lv_obj_129, 1, 0);
        lv_obj_set_clickable(lv_obj_129, false);

        lv_obj_t * lv_obj_130 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_130, 144);
        lv_obj_set_y(lv_obj_130, 96);
        lv_obj_set_width(lv_obj_130, 9);
        lv_obj_set_height(lv_obj_130, 9);
        lv_obj_set_style_bg_color(lv_obj_130, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_130, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_130, 0, 0);
        lv_obj_set_style_radius(lv_obj_130, 1, 0);
        lv_obj_set_clickable(lv_obj_130, false);

        lv_obj_t * lv_obj_131 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_131, 168);
        lv_obj_set_y(lv_obj_131, 96);
        lv_obj_set_width(lv_obj_131, 9);
        lv_obj_set_height(lv_obj_131, 9);
        lv_obj_set_style_bg_color(lv_obj_131, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_131, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_131, 0, 0);
        lv_obj_set_style_radius(lv_obj_131, 1, 0);
        lv_obj_set_clickable(lv_obj_131, false);

        lv_obj_t * lv_obj_132 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_132, 192);
        lv_obj_set_y(lv_obj_132, 96);
        lv_obj_set_width(lv_obj_132, 9);
        lv_obj_set_height(lv_obj_132, 9);
        lv_obj_set_style_bg_color(lv_obj_132, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_132, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_132, 0, 0);
        lv_obj_set_style_radius(lv_obj_132, 1, 0);
        lv_obj_set_clickable(lv_obj_132, false);

        lv_obj_t * lv_obj_133 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_133, 216);
        lv_obj_set_y(lv_obj_133, 96);
        lv_obj_set_width(lv_obj_133, 9);
        lv_obj_set_height(lv_obj_133, 9);
        lv_obj_set_style_bg_color(lv_obj_133, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_133, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_133, 0, 0);
        lv_obj_set_style_radius(lv_obj_133, 1, 0);
        lv_obj_set_clickable(lv_obj_133, false);

        lv_obj_t * lv_obj_134 = lv_obj_create(lv_obj_74);
        lv_obj_set_x(lv_obj_134, 240);
        lv_obj_set_y(lv_obj_134, 96);
        lv_obj_set_width(lv_obj_134, 9);
        lv_obj_set_height(lv_obj_134, 9);
        lv_obj_set_style_bg_color(lv_obj_134, lv_color_hex(0x6E82FF), 0);
        lv_obj_set_style_bg_opa(lv_obj_134, (255 * 75 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_134, 0, 0);
        lv_obj_set_style_radius(lv_obj_134, 1, 0);
        lv_obj_set_clickable(lv_obj_134, false);

        lv_obj_t * lv_obj_135 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_135, lv_pct(100));
        lv_obj_set_height(lv_obj_135, lv_pct(100));
        lv_subject_add_observer_obj(inst->pattern, bayer_wallpaper_lv_obj_135_hidden_binding_cb, lv_obj_135, inst);
        lv_obj_set_style_bg_color(lv_obj_135, lv_color_hex(0x090A12), 0);
        lv_obj_set_style_bg_opa(lv_obj_135, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_135, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_135, 0, 0);
        lv_obj_set_scrollable(lv_obj_135, false);
        lv_obj_set_clickable(lv_obj_135, false);
        lv_obj_t * lv_obj_136 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_136, 84);
        lv_obj_set_y(lv_obj_136, 12);
        lv_obj_set_width(lv_obj_136, 9);
        lv_obj_set_height(lv_obj_136, 9);
        lv_obj_set_style_bg_color(lv_obj_136, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_136, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_136, 0, 0);
        lv_obj_set_style_radius(lv_obj_136, 1, 0);
        lv_obj_set_clickable(lv_obj_136, false);

        lv_obj_t * lv_obj_137 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_137, 108);
        lv_obj_set_y(lv_obj_137, 12);
        lv_obj_set_width(lv_obj_137, 9);
        lv_obj_set_height(lv_obj_137, 9);
        lv_obj_set_style_bg_color(lv_obj_137, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_137, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_137, 0, 0);
        lv_obj_set_style_radius(lv_obj_137, 1, 0);
        lv_obj_set_clickable(lv_obj_137, false);

        lv_obj_t * lv_obj_138 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_138, 132);
        lv_obj_set_y(lv_obj_138, 12);
        lv_obj_set_width(lv_obj_138, 9);
        lv_obj_set_height(lv_obj_138, 9);
        lv_obj_set_style_bg_color(lv_obj_138, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_138, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_138, 0, 0);
        lv_obj_set_style_radius(lv_obj_138, 1, 0);
        lv_obj_set_clickable(lv_obj_138, false);

        lv_obj_t * lv_obj_139 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_139, 48);
        lv_obj_set_y(lv_obj_139, 24);
        lv_obj_set_width(lv_obj_139, 9);
        lv_obj_set_height(lv_obj_139, 9);
        lv_obj_set_style_bg_color(lv_obj_139, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_139, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_139, 0, 0);
        lv_obj_set_style_radius(lv_obj_139, 1, 0);
        lv_obj_set_clickable(lv_obj_139, false);

        lv_obj_t * lv_obj_140 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_140, 72);
        lv_obj_set_y(lv_obj_140, 24);
        lv_obj_set_width(lv_obj_140, 9);
        lv_obj_set_height(lv_obj_140, 9);
        lv_obj_set_style_bg_color(lv_obj_140, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_140, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_140, 0, 0);
        lv_obj_set_style_radius(lv_obj_140, 1, 0);
        lv_obj_set_clickable(lv_obj_140, false);

        lv_obj_t * lv_obj_141 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_141, 84);
        lv_obj_set_y(lv_obj_141, 24);
        lv_obj_set_width(lv_obj_141, 9);
        lv_obj_set_height(lv_obj_141, 9);
        lv_obj_set_style_bg_color(lv_obj_141, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_141, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_141, 0, 0);
        lv_obj_set_style_radius(lv_obj_141, 1, 0);
        lv_obj_set_clickable(lv_obj_141, false);

        lv_obj_t * lv_obj_142 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_142, 96);
        lv_obj_set_y(lv_obj_142, 24);
        lv_obj_set_width(lv_obj_142, 9);
        lv_obj_set_height(lv_obj_142, 9);
        lv_obj_set_style_bg_color(lv_obj_142, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_142, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_142, 0, 0);
        lv_obj_set_style_radius(lv_obj_142, 1, 0);
        lv_obj_set_clickable(lv_obj_142, false);

        lv_obj_t * lv_obj_143 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_143, 120);
        lv_obj_set_y(lv_obj_143, 24);
        lv_obj_set_width(lv_obj_143, 9);
        lv_obj_set_height(lv_obj_143, 9);
        lv_obj_set_style_bg_color(lv_obj_143, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_143, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_143, 0, 0);
        lv_obj_set_style_radius(lv_obj_143, 1, 0);
        lv_obj_set_clickable(lv_obj_143, false);

        lv_obj_t * lv_obj_144 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_144, 132);
        lv_obj_set_y(lv_obj_144, 24);
        lv_obj_set_width(lv_obj_144, 9);
        lv_obj_set_height(lv_obj_144, 9);
        lv_obj_set_style_bg_color(lv_obj_144, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_144, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_144, 0, 0);
        lv_obj_set_style_radius(lv_obj_144, 1, 0);
        lv_obj_set_clickable(lv_obj_144, false);

        lv_obj_t * lv_obj_145 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_145, 144);
        lv_obj_set_y(lv_obj_145, 24);
        lv_obj_set_width(lv_obj_145, 9);
        lv_obj_set_height(lv_obj_145, 9);
        lv_obj_set_style_bg_color(lv_obj_145, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_145, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_145, 0, 0);
        lv_obj_set_style_radius(lv_obj_145, 1, 0);
        lv_obj_set_clickable(lv_obj_145, false);

        lv_obj_t * lv_obj_146 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_146, 168);
        lv_obj_set_y(lv_obj_146, 24);
        lv_obj_set_width(lv_obj_146, 9);
        lv_obj_set_height(lv_obj_146, 9);
        lv_obj_set_style_bg_color(lv_obj_146, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_146, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_146, 0, 0);
        lv_obj_set_style_radius(lv_obj_146, 1, 0);
        lv_obj_set_clickable(lv_obj_146, false);

        lv_obj_t * lv_obj_147 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_147, 240);
        lv_obj_set_y(lv_obj_147, 24);
        lv_obj_set_width(lv_obj_147, 9);
        lv_obj_set_height(lv_obj_147, 9);
        lv_obj_set_style_bg_color(lv_obj_147, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_147, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_147, 0, 0);
        lv_obj_set_style_radius(lv_obj_147, 1, 0);
        lv_obj_set_clickable(lv_obj_147, false);

        lv_obj_t * lv_obj_148 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_148, 156);
        lv_obj_set_y(lv_obj_148, 36);
        lv_obj_set_width(lv_obj_148, 9);
        lv_obj_set_height(lv_obj_148, 9);
        lv_obj_set_style_bg_color(lv_obj_148, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_148, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_148, 0, 0);
        lv_obj_set_style_radius(lv_obj_148, 1, 0);
        lv_obj_set_clickable(lv_obj_148, false);

        lv_obj_t * lv_obj_149 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_149, 180);
        lv_obj_set_y(lv_obj_149, 36);
        lv_obj_set_width(lv_obj_149, 9);
        lv_obj_set_height(lv_obj_149, 9);
        lv_obj_set_style_bg_color(lv_obj_149, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_149, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_149, 0, 0);
        lv_obj_set_style_radius(lv_obj_149, 1, 0);
        lv_obj_set_clickable(lv_obj_149, false);

        lv_obj_t * lv_obj_150 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_150, 204);
        lv_obj_set_y(lv_obj_150, 36);
        lv_obj_set_width(lv_obj_150, 9);
        lv_obj_set_height(lv_obj_150, 9);
        lv_obj_set_style_bg_color(lv_obj_150, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_150, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_150, 0, 0);
        lv_obj_set_style_radius(lv_obj_150, 1, 0);
        lv_obj_set_clickable(lv_obj_150, false);

        lv_obj_t * lv_obj_151 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_151, 228);
        lv_obj_set_y(lv_obj_151, 36);
        lv_obj_set_width(lv_obj_151, 9);
        lv_obj_set_height(lv_obj_151, 9);
        lv_obj_set_style_bg_color(lv_obj_151, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_151, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_151, 0, 0);
        lv_obj_set_style_radius(lv_obj_151, 1, 0);
        lv_obj_set_clickable(lv_obj_151, false);

        lv_obj_t * lv_obj_152 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_152, 252);
        lv_obj_set_y(lv_obj_152, 36);
        lv_obj_set_width(lv_obj_152, 9);
        lv_obj_set_height(lv_obj_152, 9);
        lv_obj_set_style_bg_color(lv_obj_152, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_152, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_152, 0, 0);
        lv_obj_set_style_radius(lv_obj_152, 1, 0);
        lv_obj_set_clickable(lv_obj_152, false);

        lv_obj_t * lv_obj_153 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_153, 24);
        lv_obj_set_y(lv_obj_153, 48);
        lv_obj_set_width(lv_obj_153, 9);
        lv_obj_set_height(lv_obj_153, 9);
        lv_obj_set_style_bg_color(lv_obj_153, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_153, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_153, 0, 0);
        lv_obj_set_style_radius(lv_obj_153, 1, 0);
        lv_obj_set_clickable(lv_obj_153, false);

        lv_obj_t * lv_obj_154 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_154, 144);
        lv_obj_set_y(lv_obj_154, 48);
        lv_obj_set_width(lv_obj_154, 9);
        lv_obj_set_height(lv_obj_154, 9);
        lv_obj_set_style_bg_color(lv_obj_154, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_154, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_154, 0, 0);
        lv_obj_set_style_radius(lv_obj_154, 1, 0);
        lv_obj_set_clickable(lv_obj_154, false);

        lv_obj_t * lv_obj_155 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_155, 156);
        lv_obj_set_y(lv_obj_155, 48);
        lv_obj_set_width(lv_obj_155, 9);
        lv_obj_set_height(lv_obj_155, 9);
        lv_obj_set_style_bg_color(lv_obj_155, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_155, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_155, 0, 0);
        lv_obj_set_style_radius(lv_obj_155, 1, 0);
        lv_obj_set_clickable(lv_obj_155, false);

        lv_obj_t * lv_obj_156 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_156, 168);
        lv_obj_set_y(lv_obj_156, 48);
        lv_obj_set_width(lv_obj_156, 9);
        lv_obj_set_height(lv_obj_156, 9);
        lv_obj_set_style_bg_color(lv_obj_156, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_156, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_156, 0, 0);
        lv_obj_set_style_radius(lv_obj_156, 1, 0);
        lv_obj_set_clickable(lv_obj_156, false);

        lv_obj_t * lv_obj_157 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_157, 180);
        lv_obj_set_y(lv_obj_157, 48);
        lv_obj_set_width(lv_obj_157, 9);
        lv_obj_set_height(lv_obj_157, 9);
        lv_obj_set_style_bg_color(lv_obj_157, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_157, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_157, 0, 0);
        lv_obj_set_style_radius(lv_obj_157, 1, 0);
        lv_obj_set_clickable(lv_obj_157, false);

        lv_obj_t * lv_obj_158 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_158, 192);
        lv_obj_set_y(lv_obj_158, 48);
        lv_obj_set_width(lv_obj_158, 9);
        lv_obj_set_height(lv_obj_158, 9);
        lv_obj_set_style_bg_color(lv_obj_158, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_158, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_158, 0, 0);
        lv_obj_set_style_radius(lv_obj_158, 1, 0);
        lv_obj_set_clickable(lv_obj_158, false);

        lv_obj_t * lv_obj_159 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_159, 204);
        lv_obj_set_y(lv_obj_159, 48);
        lv_obj_set_width(lv_obj_159, 9);
        lv_obj_set_height(lv_obj_159, 9);
        lv_obj_set_style_bg_color(lv_obj_159, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_159, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_159, 0, 0);
        lv_obj_set_style_radius(lv_obj_159, 1, 0);
        lv_obj_set_clickable(lv_obj_159, false);

        lv_obj_t * lv_obj_160 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_160, 216);
        lv_obj_set_y(lv_obj_160, 48);
        lv_obj_set_width(lv_obj_160, 9);
        lv_obj_set_height(lv_obj_160, 9);
        lv_obj_set_style_bg_color(lv_obj_160, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_160, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_160, 0, 0);
        lv_obj_set_style_radius(lv_obj_160, 1, 0);
        lv_obj_set_clickable(lv_obj_160, false);

        lv_obj_t * lv_obj_161 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_161, 228);
        lv_obj_set_y(lv_obj_161, 48);
        lv_obj_set_width(lv_obj_161, 9);
        lv_obj_set_height(lv_obj_161, 9);
        lv_obj_set_style_bg_color(lv_obj_161, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_161, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_161, 0, 0);
        lv_obj_set_style_radius(lv_obj_161, 1, 0);
        lv_obj_set_clickable(lv_obj_161, false);

        lv_obj_t * lv_obj_162 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_162, 240);
        lv_obj_set_y(lv_obj_162, 48);
        lv_obj_set_width(lv_obj_162, 9);
        lv_obj_set_height(lv_obj_162, 9);
        lv_obj_set_style_bg_color(lv_obj_162, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_162, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_162, 0, 0);
        lv_obj_set_style_radius(lv_obj_162, 1, 0);
        lv_obj_set_clickable(lv_obj_162, false);

        lv_obj_t * lv_obj_163 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_163, 252);
        lv_obj_set_y(lv_obj_163, 48);
        lv_obj_set_width(lv_obj_163, 9);
        lv_obj_set_height(lv_obj_163, 9);
        lv_obj_set_style_bg_color(lv_obj_163, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_163, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_163, 0, 0);
        lv_obj_set_style_radius(lv_obj_163, 1, 0);
        lv_obj_set_clickable(lv_obj_163, false);

        lv_obj_t * lv_obj_164 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_164, 264);
        lv_obj_set_y(lv_obj_164, 48);
        lv_obj_set_width(lv_obj_164, 9);
        lv_obj_set_height(lv_obj_164, 9);
        lv_obj_set_style_bg_color(lv_obj_164, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_164, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_164, 0, 0);
        lv_obj_set_style_radius(lv_obj_164, 1, 0);
        lv_obj_set_clickable(lv_obj_164, false);

        lv_obj_t * lv_obj_165 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_165, 144);
        lv_obj_set_y(lv_obj_165, 60);
        lv_obj_set_width(lv_obj_165, 9);
        lv_obj_set_height(lv_obj_165, 9);
        lv_obj_set_style_bg_color(lv_obj_165, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_165, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_165, 0, 0);
        lv_obj_set_style_radius(lv_obj_165, 1, 0);
        lv_obj_set_clickable(lv_obj_165, false);

        lv_obj_t * lv_obj_166 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_166, 156);
        lv_obj_set_y(lv_obj_166, 60);
        lv_obj_set_width(lv_obj_166, 9);
        lv_obj_set_height(lv_obj_166, 9);
        lv_obj_set_style_bg_color(lv_obj_166, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_166, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_166, 0, 0);
        lv_obj_set_style_radius(lv_obj_166, 1, 0);
        lv_obj_set_clickable(lv_obj_166, false);

        lv_obj_t * lv_obj_167 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_167, 180);
        lv_obj_set_y(lv_obj_167, 60);
        lv_obj_set_width(lv_obj_167, 9);
        lv_obj_set_height(lv_obj_167, 9);
        lv_obj_set_style_bg_color(lv_obj_167, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_167, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_167, 0, 0);
        lv_obj_set_style_radius(lv_obj_167, 1, 0);
        lv_obj_set_clickable(lv_obj_167, false);

        lv_obj_t * lv_obj_168 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_168, 204);
        lv_obj_set_y(lv_obj_168, 60);
        lv_obj_set_width(lv_obj_168, 9);
        lv_obj_set_height(lv_obj_168, 9);
        lv_obj_set_style_bg_color(lv_obj_168, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_168, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_168, 0, 0);
        lv_obj_set_style_radius(lv_obj_168, 1, 0);
        lv_obj_set_clickable(lv_obj_168, false);

        lv_obj_t * lv_obj_169 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_169, 228);
        lv_obj_set_y(lv_obj_169, 60);
        lv_obj_set_width(lv_obj_169, 9);
        lv_obj_set_height(lv_obj_169, 9);
        lv_obj_set_style_bg_color(lv_obj_169, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_169, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_169, 0, 0);
        lv_obj_set_style_radius(lv_obj_169, 1, 0);
        lv_obj_set_clickable(lv_obj_169, false);

        lv_obj_t * lv_obj_170 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_170, 252);
        lv_obj_set_y(lv_obj_170, 60);
        lv_obj_set_width(lv_obj_170, 9);
        lv_obj_set_height(lv_obj_170, 9);
        lv_obj_set_style_bg_color(lv_obj_170, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_170, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_170, 0, 0);
        lv_obj_set_style_radius(lv_obj_170, 1, 0);
        lv_obj_set_clickable(lv_obj_170, false);

        lv_obj_t * lv_obj_171 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_171, 24);
        lv_obj_set_y(lv_obj_171, 72);
        lv_obj_set_width(lv_obj_171, 9);
        lv_obj_set_height(lv_obj_171, 9);
        lv_obj_set_style_bg_color(lv_obj_171, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_171, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_171, 0, 0);
        lv_obj_set_style_radius(lv_obj_171, 1, 0);
        lv_obj_set_clickable(lv_obj_171, false);

        lv_obj_t * lv_obj_172 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_172, 144);
        lv_obj_set_y(lv_obj_172, 72);
        lv_obj_set_width(lv_obj_172, 9);
        lv_obj_set_height(lv_obj_172, 9);
        lv_obj_set_style_bg_color(lv_obj_172, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_172, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_172, 0, 0);
        lv_obj_set_style_radius(lv_obj_172, 1, 0);
        lv_obj_set_clickable(lv_obj_172, false);

        lv_obj_t * lv_obj_173 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_173, 156);
        lv_obj_set_y(lv_obj_173, 72);
        lv_obj_set_width(lv_obj_173, 9);
        lv_obj_set_height(lv_obj_173, 9);
        lv_obj_set_style_bg_color(lv_obj_173, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_173, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_173, 0, 0);
        lv_obj_set_style_radius(lv_obj_173, 1, 0);
        lv_obj_set_clickable(lv_obj_173, false);

        lv_obj_t * lv_obj_174 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_174, 168);
        lv_obj_set_y(lv_obj_174, 72);
        lv_obj_set_width(lv_obj_174, 9);
        lv_obj_set_height(lv_obj_174, 9);
        lv_obj_set_style_bg_color(lv_obj_174, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_174, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_174, 0, 0);
        lv_obj_set_style_radius(lv_obj_174, 1, 0);
        lv_obj_set_clickable(lv_obj_174, false);

        lv_obj_t * lv_obj_175 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_175, 180);
        lv_obj_set_y(lv_obj_175, 72);
        lv_obj_set_width(lv_obj_175, 9);
        lv_obj_set_height(lv_obj_175, 9);
        lv_obj_set_style_bg_color(lv_obj_175, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_175, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_175, 0, 0);
        lv_obj_set_style_radius(lv_obj_175, 1, 0);
        lv_obj_set_clickable(lv_obj_175, false);

        lv_obj_t * lv_obj_176 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_176, 192);
        lv_obj_set_y(lv_obj_176, 72);
        lv_obj_set_width(lv_obj_176, 9);
        lv_obj_set_height(lv_obj_176, 9);
        lv_obj_set_style_bg_color(lv_obj_176, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_176, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_176, 0, 0);
        lv_obj_set_style_radius(lv_obj_176, 1, 0);
        lv_obj_set_clickable(lv_obj_176, false);

        lv_obj_t * lv_obj_177 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_177, 204);
        lv_obj_set_y(lv_obj_177, 72);
        lv_obj_set_width(lv_obj_177, 9);
        lv_obj_set_height(lv_obj_177, 9);
        lv_obj_set_style_bg_color(lv_obj_177, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_177, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_177, 0, 0);
        lv_obj_set_style_radius(lv_obj_177, 1, 0);
        lv_obj_set_clickable(lv_obj_177, false);

        lv_obj_t * lv_obj_178 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_178, 216);
        lv_obj_set_y(lv_obj_178, 72);
        lv_obj_set_width(lv_obj_178, 9);
        lv_obj_set_height(lv_obj_178, 9);
        lv_obj_set_style_bg_color(lv_obj_178, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_178, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_178, 0, 0);
        lv_obj_set_style_radius(lv_obj_178, 1, 0);
        lv_obj_set_clickable(lv_obj_178, false);

        lv_obj_t * lv_obj_179 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_179, 228);
        lv_obj_set_y(lv_obj_179, 72);
        lv_obj_set_width(lv_obj_179, 9);
        lv_obj_set_height(lv_obj_179, 9);
        lv_obj_set_style_bg_color(lv_obj_179, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_179, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_179, 0, 0);
        lv_obj_set_style_radius(lv_obj_179, 1, 0);
        lv_obj_set_clickable(lv_obj_179, false);

        lv_obj_t * lv_obj_180 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_180, 240);
        lv_obj_set_y(lv_obj_180, 72);
        lv_obj_set_width(lv_obj_180, 9);
        lv_obj_set_height(lv_obj_180, 9);
        lv_obj_set_style_bg_color(lv_obj_180, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_180, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_180, 0, 0);
        lv_obj_set_style_radius(lv_obj_180, 1, 0);
        lv_obj_set_clickable(lv_obj_180, false);

        lv_obj_t * lv_obj_181 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_181, 60);
        lv_obj_set_y(lv_obj_181, 84);
        lv_obj_set_width(lv_obj_181, 9);
        lv_obj_set_height(lv_obj_181, 9);
        lv_obj_set_style_bg_color(lv_obj_181, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_181, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_181, 0, 0);
        lv_obj_set_style_radius(lv_obj_181, 1, 0);
        lv_obj_set_clickable(lv_obj_181, false);

        lv_obj_t * lv_obj_182 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_182, 84);
        lv_obj_set_y(lv_obj_182, 84);
        lv_obj_set_width(lv_obj_182, 9);
        lv_obj_set_height(lv_obj_182, 9);
        lv_obj_set_style_bg_color(lv_obj_182, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_182, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_182, 0, 0);
        lv_obj_set_style_radius(lv_obj_182, 1, 0);
        lv_obj_set_clickable(lv_obj_182, false);

        lv_obj_t * lv_obj_183 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_183, 108);
        lv_obj_set_y(lv_obj_183, 84);
        lv_obj_set_width(lv_obj_183, 9);
        lv_obj_set_height(lv_obj_183, 9);
        lv_obj_set_style_bg_color(lv_obj_183, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_183, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_183, 0, 0);
        lv_obj_set_style_radius(lv_obj_183, 1, 0);
        lv_obj_set_clickable(lv_obj_183, false);

        lv_obj_t * lv_obj_184 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_184, 132);
        lv_obj_set_y(lv_obj_184, 84);
        lv_obj_set_width(lv_obj_184, 9);
        lv_obj_set_height(lv_obj_184, 9);
        lv_obj_set_style_bg_color(lv_obj_184, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_184, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_184, 0, 0);
        lv_obj_set_style_radius(lv_obj_184, 1, 0);
        lv_obj_set_clickable(lv_obj_184, false);

        lv_obj_t * lv_obj_185 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_185, 156);
        lv_obj_set_y(lv_obj_185, 84);
        lv_obj_set_width(lv_obj_185, 9);
        lv_obj_set_height(lv_obj_185, 9);
        lv_obj_set_style_bg_color(lv_obj_185, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_185, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_185, 0, 0);
        lv_obj_set_style_radius(lv_obj_185, 1, 0);
        lv_obj_set_clickable(lv_obj_185, false);

        lv_obj_t * lv_obj_186 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_186, 228);
        lv_obj_set_y(lv_obj_186, 84);
        lv_obj_set_width(lv_obj_186, 9);
        lv_obj_set_height(lv_obj_186, 9);
        lv_obj_set_style_bg_color(lv_obj_186, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_186, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_186, 0, 0);
        lv_obj_set_style_radius(lv_obj_186, 1, 0);
        lv_obj_set_clickable(lv_obj_186, false);

        lv_obj_t * lv_obj_187 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_187, 96);
        lv_obj_set_y(lv_obj_187, 96);
        lv_obj_set_width(lv_obj_187, 9);
        lv_obj_set_height(lv_obj_187, 9);
        lv_obj_set_style_bg_color(lv_obj_187, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_187, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_187, 0, 0);
        lv_obj_set_style_radius(lv_obj_187, 1, 0);
        lv_obj_set_clickable(lv_obj_187, false);

        lv_obj_t * lv_obj_188 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_188, 120);
        lv_obj_set_y(lv_obj_188, 96);
        lv_obj_set_width(lv_obj_188, 9);
        lv_obj_set_height(lv_obj_188, 9);
        lv_obj_set_style_bg_color(lv_obj_188, lv_color_hex(0xFF6B35), 0);
        lv_obj_set_style_bg_opa(lv_obj_188, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_188, 0, 0);
        lv_obj_set_style_radius(lv_obj_188, 1, 0);
        lv_obj_set_clickable(lv_obj_188, false);

        lv_obj_t * lv_obj_189 = lv_obj_create(lv_obj_135);
        lv_obj_set_x(lv_obj_189, 144);
        lv_obj_set_y(lv_obj_189, 96);
        lv_obj_set_width(lv_obj_189, 9);
        lv_obj_set_height(lv_obj_189, 9);
        lv_obj_set_style_bg_color(lv_obj_189, lv_color_hex(0x7C7FF6), 0);
        lv_obj_set_style_bg_opa(lv_obj_189, (255 * 65 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_189, 0, 0);
        lv_obj_set_style_radius(lv_obj_189, 1, 0);
        lv_obj_set_clickable(lv_obj_189, false);

        lv_obj_t * lv_obj_190 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_190, lv_pct(100));
        lv_obj_set_height(lv_obj_190, lv_pct(100));
        lv_subject_add_observer_obj(inst->pattern, bayer_wallpaper_lv_obj_190_hidden_binding_cb, lv_obj_190, inst);
        lv_obj_set_style_bg_opa(lv_obj_190, 0, 0);
        lv_obj_set_style_border_width(lv_obj_190, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_190, 0, 0);
        lv_obj_set_scrollable(lv_obj_190, false);
        lv_obj_set_clickable(lv_obj_190, false);
        lv_obj_t * lv_obj_191 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_191, 168);
        lv_obj_set_y(lv_obj_191, 24);
        lv_obj_set_width(lv_obj_191, 9);
        lv_obj_set_height(lv_obj_191, 9);
        lv_obj_set_style_bg_color(lv_obj_191, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_191, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_191, 0, 0);
        lv_obj_set_style_radius(lv_obj_191, 1, 0);
        lv_obj_set_clickable(lv_obj_191, false);

        lv_obj_t * lv_obj_192 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_192, 180);
        lv_obj_set_y(lv_obj_192, 24);
        lv_obj_set_width(lv_obj_192, 9);
        lv_obj_set_height(lv_obj_192, 9);
        lv_obj_set_style_bg_color(lv_obj_192, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_192, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_192, 0, 0);
        lv_obj_set_style_radius(lv_obj_192, 1, 0);
        lv_obj_set_clickable(lv_obj_192, false);

        lv_obj_t * lv_obj_193 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_193, 192);
        lv_obj_set_y(lv_obj_193, 24);
        lv_obj_set_width(lv_obj_193, 9);
        lv_obj_set_height(lv_obj_193, 9);
        lv_obj_set_style_bg_color(lv_obj_193, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_193, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_193, 0, 0);
        lv_obj_set_style_radius(lv_obj_193, 1, 0);
        lv_obj_set_clickable(lv_obj_193, false);

        lv_obj_t * lv_obj_194 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_194, 156);
        lv_obj_set_y(lv_obj_194, 36);
        lv_obj_set_width(lv_obj_194, 9);
        lv_obj_set_height(lv_obj_194, 9);
        lv_obj_set_style_bg_color(lv_obj_194, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_194, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_194, 0, 0);
        lv_obj_set_style_radius(lv_obj_194, 1, 0);
        lv_obj_set_clickable(lv_obj_194, false);

        lv_obj_t * lv_obj_195 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_195, 180);
        lv_obj_set_y(lv_obj_195, 36);
        lv_obj_set_width(lv_obj_195, 9);
        lv_obj_set_height(lv_obj_195, 9);
        lv_obj_set_style_bg_color(lv_obj_195, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_195, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_195, 0, 0);
        lv_obj_set_style_radius(lv_obj_195, 1, 0);
        lv_obj_set_clickable(lv_obj_195, false);

        lv_obj_t * lv_obj_196 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_196, 120);
        lv_obj_set_y(lv_obj_196, 48);
        lv_obj_set_width(lv_obj_196, 9);
        lv_obj_set_height(lv_obj_196, 9);
        lv_obj_set_style_bg_color(lv_obj_196, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_196, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_196, 0, 0);
        lv_obj_set_style_radius(lv_obj_196, 1, 0);
        lv_obj_set_clickable(lv_obj_196, false);

        lv_obj_t * lv_obj_197 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_197, 144);
        lv_obj_set_y(lv_obj_197, 48);
        lv_obj_set_width(lv_obj_197, 9);
        lv_obj_set_height(lv_obj_197, 9);
        lv_obj_set_style_bg_color(lv_obj_197, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_197, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_197, 0, 0);
        lv_obj_set_style_radius(lv_obj_197, 1, 0);
        lv_obj_set_clickable(lv_obj_197, false);

        lv_obj_t * lv_obj_198 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_198, 168);
        lv_obj_set_y(lv_obj_198, 48);
        lv_obj_set_width(lv_obj_198, 9);
        lv_obj_set_height(lv_obj_198, 9);
        lv_obj_set_style_bg_color(lv_obj_198, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_198, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_198, 0, 0);
        lv_obj_set_style_radius(lv_obj_198, 1, 0);
        lv_obj_set_clickable(lv_obj_198, false);

        lv_obj_t * lv_obj_199 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_199, 180);
        lv_obj_set_y(lv_obj_199, 48);
        lv_obj_set_width(lv_obj_199, 9);
        lv_obj_set_height(lv_obj_199, 9);
        lv_obj_set_style_bg_color(lv_obj_199, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_199, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_199, 0, 0);
        lv_obj_set_style_radius(lv_obj_199, 1, 0);
        lv_obj_set_clickable(lv_obj_199, false);

        lv_obj_t * lv_obj_200 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_200, 192);
        lv_obj_set_y(lv_obj_200, 48);
        lv_obj_set_width(lv_obj_200, 9);
        lv_obj_set_height(lv_obj_200, 9);
        lv_obj_set_style_bg_color(lv_obj_200, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_200, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_200, 0, 0);
        lv_obj_set_style_radius(lv_obj_200, 1, 0);
        lv_obj_set_clickable(lv_obj_200, false);

        lv_obj_t * lv_obj_201 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_201, 108);
        lv_obj_set_y(lv_obj_201, 60);
        lv_obj_set_width(lv_obj_201, 9);
        lv_obj_set_height(lv_obj_201, 9);
        lv_obj_set_style_bg_color(lv_obj_201, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_201, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_201, 0, 0);
        lv_obj_set_style_radius(lv_obj_201, 1, 0);
        lv_obj_set_clickable(lv_obj_201, false);

        lv_obj_t * lv_obj_202 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_202, 132);
        lv_obj_set_y(lv_obj_202, 60);
        lv_obj_set_width(lv_obj_202, 9);
        lv_obj_set_height(lv_obj_202, 9);
        lv_obj_set_style_bg_color(lv_obj_202, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_202, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_202, 0, 0);
        lv_obj_set_style_radius(lv_obj_202, 1, 0);
        lv_obj_set_clickable(lv_obj_202, false);

        lv_obj_t * lv_obj_203 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_203, 156);
        lv_obj_set_y(lv_obj_203, 60);
        lv_obj_set_width(lv_obj_203, 9);
        lv_obj_set_height(lv_obj_203, 9);
        lv_obj_set_style_bg_color(lv_obj_203, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_203, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_203, 0, 0);
        lv_obj_set_style_radius(lv_obj_203, 1, 0);
        lv_obj_set_clickable(lv_obj_203, false);

        lv_obj_t * lv_obj_204 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_204, 180);
        lv_obj_set_y(lv_obj_204, 60);
        lv_obj_set_width(lv_obj_204, 9);
        lv_obj_set_height(lv_obj_204, 9);
        lv_obj_set_style_bg_color(lv_obj_204, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_204, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_204, 0, 0);
        lv_obj_set_style_radius(lv_obj_204, 1, 0);
        lv_obj_set_clickable(lv_obj_204, false);

        lv_obj_t * lv_obj_205 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_205, 120);
        lv_obj_set_y(lv_obj_205, 72);
        lv_obj_set_width(lv_obj_205, 9);
        lv_obj_set_height(lv_obj_205, 9);
        lv_obj_set_style_bg_color(lv_obj_205, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_205, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_205, 0, 0);
        lv_obj_set_style_radius(lv_obj_205, 1, 0);
        lv_obj_set_clickable(lv_obj_205, false);

        lv_obj_t * lv_obj_206 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_206, 144);
        lv_obj_set_y(lv_obj_206, 72);
        lv_obj_set_width(lv_obj_206, 9);
        lv_obj_set_height(lv_obj_206, 9);
        lv_obj_set_style_bg_color(lv_obj_206, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_206, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_206, 0, 0);
        lv_obj_set_style_radius(lv_obj_206, 1, 0);
        lv_obj_set_clickable(lv_obj_206, false);

        lv_obj_t * lv_obj_207 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_207, 168);
        lv_obj_set_y(lv_obj_207, 72);
        lv_obj_set_width(lv_obj_207, 9);
        lv_obj_set_height(lv_obj_207, 9);
        lv_obj_set_style_bg_color(lv_obj_207, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_207, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_207, 0, 0);
        lv_obj_set_style_radius(lv_obj_207, 1, 0);
        lv_obj_set_clickable(lv_obj_207, false);

        lv_obj_t * lv_obj_208 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_208, 180);
        lv_obj_set_y(lv_obj_208, 72);
        lv_obj_set_width(lv_obj_208, 9);
        lv_obj_set_height(lv_obj_208, 9);
        lv_obj_set_style_bg_color(lv_obj_208, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_208, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_208, 0, 0);
        lv_obj_set_style_radius(lv_obj_208, 1, 0);
        lv_obj_set_clickable(lv_obj_208, false);

        lv_obj_t * lv_obj_209 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_209, 156);
        lv_obj_set_y(lv_obj_209, 84);
        lv_obj_set_width(lv_obj_209, 9);
        lv_obj_set_height(lv_obj_209, 9);
        lv_obj_set_style_bg_color(lv_obj_209, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_209, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_209, 0, 0);
        lv_obj_set_style_radius(lv_obj_209, 1, 0);
        lv_obj_set_clickable(lv_obj_209, false);

        lv_obj_t * lv_obj_210 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_210, 180);
        lv_obj_set_y(lv_obj_210, 84);
        lv_obj_set_width(lv_obj_210, 9);
        lv_obj_set_height(lv_obj_210, 9);
        lv_obj_set_style_bg_color(lv_obj_210, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_210, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_210, 0, 0);
        lv_obj_set_style_radius(lv_obj_210, 1, 0);
        lv_obj_set_clickable(lv_obj_210, false);

        lv_obj_t * lv_obj_211 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_211, 156);
        lv_obj_set_y(lv_obj_211, 96);
        lv_obj_set_width(lv_obj_211, 9);
        lv_obj_set_height(lv_obj_211, 9);
        lv_obj_set_style_bg_color(lv_obj_211, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_211, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_211, 0, 0);
        lv_obj_set_style_radius(lv_obj_211, 1, 0);
        lv_obj_set_clickable(lv_obj_211, false);

        lv_obj_t * lv_obj_212 = lv_obj_create(lv_obj_190);
        lv_obj_set_x(lv_obj_212, 168);
        lv_obj_set_y(lv_obj_212, 96);
        lv_obj_set_width(lv_obj_212, 9);
        lv_obj_set_height(lv_obj_212, 9);
        lv_obj_set_style_bg_color(lv_obj_212, lv_color_hex(0x294BFF), 0);
        lv_obj_set_style_bg_opa(lv_obj_212, (255 * 55 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_212, 0, 0);
        lv_obj_set_style_radius(lv_obj_212, 1, 0);
        lv_obj_set_clickable(lv_obj_212, false);

        lv_obj_t * lv_obj_213 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_213, lv_pct(100));
        lv_obj_set_height(lv_obj_213, lv_pct(100));
        lv_subject_add_observer_obj(inst->pattern, bayer_wallpaper_lv_obj_213_hidden_binding_cb, lv_obj_213, inst);
        lv_obj_set_style_bg_color(lv_obj_213, lv_color_hex(0xF6F1E7), 0);
        lv_obj_set_style_bg_opa(lv_obj_213, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_213, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_213, 0, 0);
        lv_obj_set_scrollable(lv_obj_213, false);
        lv_obj_set_clickable(lv_obj_213, false);
        lv_obj_t * lv_obj_214 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_214, 96);
        lv_obj_set_y(lv_obj_214, 0);
        lv_obj_set_width(lv_obj_214, 9);
        lv_obj_set_height(lv_obj_214, 9);
        lv_obj_set_style_bg_color(lv_obj_214, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_214, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_214, 0, 0);
        lv_obj_set_style_radius(lv_obj_214, 1, 0);
        lv_obj_set_clickable(lv_obj_214, false);

        lv_obj_t * lv_obj_215 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_215, 120);
        lv_obj_set_y(lv_obj_215, 0);
        lv_obj_set_width(lv_obj_215, 9);
        lv_obj_set_height(lv_obj_215, 9);
        lv_obj_set_style_bg_color(lv_obj_215, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_215, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_215, 0, 0);
        lv_obj_set_style_radius(lv_obj_215, 1, 0);
        lv_obj_set_clickable(lv_obj_215, false);

        lv_obj_t * lv_obj_216 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_216, 144);
        lv_obj_set_y(lv_obj_216, 0);
        lv_obj_set_width(lv_obj_216, 9);
        lv_obj_set_height(lv_obj_216, 9);
        lv_obj_set_style_bg_color(lv_obj_216, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_216, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_216, 0, 0);
        lv_obj_set_style_radius(lv_obj_216, 1, 0);
        lv_obj_set_clickable(lv_obj_216, false);

        lv_obj_t * lv_obj_217 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_217, 168);
        lv_obj_set_y(lv_obj_217, 0);
        lv_obj_set_width(lv_obj_217, 9);
        lv_obj_set_height(lv_obj_217, 9);
        lv_obj_set_style_bg_color(lv_obj_217, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_217, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_217, 0, 0);
        lv_obj_set_style_radius(lv_obj_217, 1, 0);
        lv_obj_set_clickable(lv_obj_217, false);

        lv_obj_t * lv_obj_218 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_218, 192);
        lv_obj_set_y(lv_obj_218, 0);
        lv_obj_set_width(lv_obj_218, 9);
        lv_obj_set_height(lv_obj_218, 9);
        lv_obj_set_style_bg_color(lv_obj_218, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_218, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_218, 0, 0);
        lv_obj_set_style_radius(lv_obj_218, 1, 0);
        lv_obj_set_clickable(lv_obj_218, false);

        lv_obj_t * lv_obj_219 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_219, 108);
        lv_obj_set_y(lv_obj_219, 12);
        lv_obj_set_width(lv_obj_219, 9);
        lv_obj_set_height(lv_obj_219, 9);
        lv_obj_set_style_bg_color(lv_obj_219, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_219, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_219, 0, 0);
        lv_obj_set_style_radius(lv_obj_219, 1, 0);
        lv_obj_set_clickable(lv_obj_219, false);

        lv_obj_t * lv_obj_220 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_220, 156);
        lv_obj_set_y(lv_obj_220, 12);
        lv_obj_set_width(lv_obj_220, 9);
        lv_obj_set_height(lv_obj_220, 9);
        lv_obj_set_style_bg_color(lv_obj_220, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_220, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_220, 0, 0);
        lv_obj_set_style_radius(lv_obj_220, 1, 0);
        lv_obj_set_clickable(lv_obj_220, false);

        lv_obj_t * lv_obj_221 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_221, 48);
        lv_obj_set_y(lv_obj_221, 24);
        lv_obj_set_width(lv_obj_221, 9);
        lv_obj_set_height(lv_obj_221, 9);
        lv_obj_set_style_bg_color(lv_obj_221, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_221, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_221, 0, 0);
        lv_obj_set_style_radius(lv_obj_221, 1, 0);
        lv_obj_set_clickable(lv_obj_221, false);

        lv_obj_t * lv_obj_222 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_222, 72);
        lv_obj_set_y(lv_obj_222, 24);
        lv_obj_set_width(lv_obj_222, 9);
        lv_obj_set_height(lv_obj_222, 9);
        lv_obj_set_style_bg_color(lv_obj_222, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_222, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_222, 0, 0);
        lv_obj_set_style_radius(lv_obj_222, 1, 0);
        lv_obj_set_clickable(lv_obj_222, false);

        lv_obj_t * lv_obj_223 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_223, 96);
        lv_obj_set_y(lv_obj_223, 24);
        lv_obj_set_width(lv_obj_223, 9);
        lv_obj_set_height(lv_obj_223, 9);
        lv_obj_set_style_bg_color(lv_obj_223, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_223, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_223, 0, 0);
        lv_obj_set_style_radius(lv_obj_223, 1, 0);
        lv_obj_set_clickable(lv_obj_223, false);

        lv_obj_t * lv_obj_224 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_224, 120);
        lv_obj_set_y(lv_obj_224, 24);
        lv_obj_set_width(lv_obj_224, 9);
        lv_obj_set_height(lv_obj_224, 9);
        lv_obj_set_style_bg_color(lv_obj_224, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_224, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_224, 0, 0);
        lv_obj_set_style_radius(lv_obj_224, 1, 0);
        lv_obj_set_clickable(lv_obj_224, false);

        lv_obj_t * lv_obj_225 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_225, 144);
        lv_obj_set_y(lv_obj_225, 24);
        lv_obj_set_width(lv_obj_225, 9);
        lv_obj_set_height(lv_obj_225, 9);
        lv_obj_set_style_bg_color(lv_obj_225, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_225, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_225, 0, 0);
        lv_obj_set_style_radius(lv_obj_225, 1, 0);
        lv_obj_set_clickable(lv_obj_225, false);

        lv_obj_t * lv_obj_226 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_226, 168);
        lv_obj_set_y(lv_obj_226, 24);
        lv_obj_set_width(lv_obj_226, 9);
        lv_obj_set_height(lv_obj_226, 9);
        lv_obj_set_style_bg_color(lv_obj_226, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_226, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_226, 0, 0);
        lv_obj_set_style_radius(lv_obj_226, 1, 0);
        lv_obj_set_clickable(lv_obj_226, false);

        lv_obj_t * lv_obj_227 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_227, 192);
        lv_obj_set_y(lv_obj_227, 24);
        lv_obj_set_width(lv_obj_227, 9);
        lv_obj_set_height(lv_obj_227, 9);
        lv_obj_set_style_bg_color(lv_obj_227, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_227, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_227, 0, 0);
        lv_obj_set_style_radius(lv_obj_227, 1, 0);
        lv_obj_set_clickable(lv_obj_227, false);

        lv_obj_t * lv_obj_228 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_228, 216);
        lv_obj_set_y(lv_obj_228, 24);
        lv_obj_set_width(lv_obj_228, 9);
        lv_obj_set_height(lv_obj_228, 9);
        lv_obj_set_style_bg_color(lv_obj_228, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_228, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_228, 0, 0);
        lv_obj_set_style_radius(lv_obj_228, 1, 0);
        lv_obj_set_clickable(lv_obj_228, false);

        lv_obj_t * lv_obj_229 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_229, 240);
        lv_obj_set_y(lv_obj_229, 24);
        lv_obj_set_width(lv_obj_229, 9);
        lv_obj_set_height(lv_obj_229, 9);
        lv_obj_set_style_bg_color(lv_obj_229, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_229, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_229, 0, 0);
        lv_obj_set_style_radius(lv_obj_229, 1, 0);
        lv_obj_set_clickable(lv_obj_229, false);

        lv_obj_t * lv_obj_230 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_230, 84);
        lv_obj_set_y(lv_obj_230, 36);
        lv_obj_set_width(lv_obj_230, 9);
        lv_obj_set_height(lv_obj_230, 9);
        lv_obj_set_style_bg_color(lv_obj_230, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_230, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_230, 0, 0);
        lv_obj_set_style_radius(lv_obj_230, 1, 0);
        lv_obj_set_clickable(lv_obj_230, false);

        lv_obj_t * lv_obj_231 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_231, 132);
        lv_obj_set_y(lv_obj_231, 36);
        lv_obj_set_width(lv_obj_231, 9);
        lv_obj_set_height(lv_obj_231, 9);
        lv_obj_set_style_bg_color(lv_obj_231, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_231, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_231, 0, 0);
        lv_obj_set_style_radius(lv_obj_231, 1, 0);
        lv_obj_set_clickable(lv_obj_231, false);

        lv_obj_t * lv_obj_232 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_232, 180);
        lv_obj_set_y(lv_obj_232, 36);
        lv_obj_set_width(lv_obj_232, 9);
        lv_obj_set_height(lv_obj_232, 9);
        lv_obj_set_style_bg_color(lv_obj_232, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_232, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_232, 0, 0);
        lv_obj_set_style_radius(lv_obj_232, 1, 0);
        lv_obj_set_clickable(lv_obj_232, false);

        lv_obj_t * lv_obj_233 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_233, 24);
        lv_obj_set_y(lv_obj_233, 48);
        lv_obj_set_width(lv_obj_233, 9);
        lv_obj_set_height(lv_obj_233, 9);
        lv_obj_set_style_bg_color(lv_obj_233, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_233, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_233, 0, 0);
        lv_obj_set_style_radius(lv_obj_233, 1, 0);
        lv_obj_set_clickable(lv_obj_233, false);

        lv_obj_t * lv_obj_234 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_234, 48);
        lv_obj_set_y(lv_obj_234, 48);
        lv_obj_set_width(lv_obj_234, 9);
        lv_obj_set_height(lv_obj_234, 9);
        lv_obj_set_style_bg_color(lv_obj_234, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_234, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_234, 0, 0);
        lv_obj_set_style_radius(lv_obj_234, 1, 0);
        lv_obj_set_clickable(lv_obj_234, false);

        lv_obj_t * lv_obj_235 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_235, 72);
        lv_obj_set_y(lv_obj_235, 48);
        lv_obj_set_width(lv_obj_235, 9);
        lv_obj_set_height(lv_obj_235, 9);
        lv_obj_set_style_bg_color(lv_obj_235, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_235, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_235, 0, 0);
        lv_obj_set_style_radius(lv_obj_235, 1, 0);
        lv_obj_set_clickable(lv_obj_235, false);

        lv_obj_t * lv_obj_236 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_236, 96);
        lv_obj_set_y(lv_obj_236, 48);
        lv_obj_set_width(lv_obj_236, 9);
        lv_obj_set_height(lv_obj_236, 9);
        lv_obj_set_style_bg_color(lv_obj_236, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_236, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_236, 0, 0);
        lv_obj_set_style_radius(lv_obj_236, 1, 0);
        lv_obj_set_clickable(lv_obj_236, false);

        lv_obj_t * lv_obj_237 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_237, 192);
        lv_obj_set_y(lv_obj_237, 48);
        lv_obj_set_width(lv_obj_237, 9);
        lv_obj_set_height(lv_obj_237, 9);
        lv_obj_set_style_bg_color(lv_obj_237, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_237, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_237, 0, 0);
        lv_obj_set_style_radius(lv_obj_237, 1, 0);
        lv_obj_set_clickable(lv_obj_237, false);

        lv_obj_t * lv_obj_238 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_238, 216);
        lv_obj_set_y(lv_obj_238, 48);
        lv_obj_set_width(lv_obj_238, 9);
        lv_obj_set_height(lv_obj_238, 9);
        lv_obj_set_style_bg_color(lv_obj_238, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_238, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_238, 0, 0);
        lv_obj_set_style_radius(lv_obj_238, 1, 0);
        lv_obj_set_clickable(lv_obj_238, false);

        lv_obj_t * lv_obj_239 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_239, 240);
        lv_obj_set_y(lv_obj_239, 48);
        lv_obj_set_width(lv_obj_239, 9);
        lv_obj_set_height(lv_obj_239, 9);
        lv_obj_set_style_bg_color(lv_obj_239, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_239, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_239, 0, 0);
        lv_obj_set_style_radius(lv_obj_239, 1, 0);
        lv_obj_set_clickable(lv_obj_239, false);

        lv_obj_t * lv_obj_240 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_240, 264);
        lv_obj_set_y(lv_obj_240, 48);
        lv_obj_set_width(lv_obj_240, 9);
        lv_obj_set_height(lv_obj_240, 9);
        lv_obj_set_style_bg_color(lv_obj_240, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_240, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_240, 0, 0);
        lv_obj_set_style_radius(lv_obj_240, 1, 0);
        lv_obj_set_clickable(lv_obj_240, false);

        lv_obj_t * lv_obj_241 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_241, 60);
        lv_obj_set_y(lv_obj_241, 60);
        lv_obj_set_width(lv_obj_241, 9);
        lv_obj_set_height(lv_obj_241, 9);
        lv_obj_set_style_bg_color(lv_obj_241, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_241, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_241, 0, 0);
        lv_obj_set_style_radius(lv_obj_241, 1, 0);
        lv_obj_set_clickable(lv_obj_241, false);

        lv_obj_t * lv_obj_242 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_242, 84);
        lv_obj_set_y(lv_obj_242, 60);
        lv_obj_set_width(lv_obj_242, 9);
        lv_obj_set_height(lv_obj_242, 9);
        lv_obj_set_style_bg_color(lv_obj_242, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_242, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_242, 0, 0);
        lv_obj_set_style_radius(lv_obj_242, 1, 0);
        lv_obj_set_clickable(lv_obj_242, false);

        lv_obj_t * lv_obj_243 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_243, 204);
        lv_obj_set_y(lv_obj_243, 60);
        lv_obj_set_width(lv_obj_243, 9);
        lv_obj_set_height(lv_obj_243, 9);
        lv_obj_set_style_bg_color(lv_obj_243, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_243, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_243, 0, 0);
        lv_obj_set_style_radius(lv_obj_243, 1, 0);
        lv_obj_set_clickable(lv_obj_243, false);

        lv_obj_t * lv_obj_244 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_244, 252);
        lv_obj_set_y(lv_obj_244, 60);
        lv_obj_set_width(lv_obj_244, 9);
        lv_obj_set_height(lv_obj_244, 9);
        lv_obj_set_style_bg_color(lv_obj_244, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_244, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_244, 0, 0);
        lv_obj_set_style_radius(lv_obj_244, 1, 0);
        lv_obj_set_clickable(lv_obj_244, false);

        lv_obj_t * lv_obj_245 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_245, 24);
        lv_obj_set_y(lv_obj_245, 72);
        lv_obj_set_width(lv_obj_245, 9);
        lv_obj_set_height(lv_obj_245, 9);
        lv_obj_set_style_bg_color(lv_obj_245, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_245, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_245, 0, 0);
        lv_obj_set_style_radius(lv_obj_245, 1, 0);
        lv_obj_set_clickable(lv_obj_245, false);

        lv_obj_t * lv_obj_246 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_246, 48);
        lv_obj_set_y(lv_obj_246, 72);
        lv_obj_set_width(lv_obj_246, 9);
        lv_obj_set_height(lv_obj_246, 9);
        lv_obj_set_style_bg_color(lv_obj_246, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_246, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_246, 0, 0);
        lv_obj_set_style_radius(lv_obj_246, 1, 0);
        lv_obj_set_clickable(lv_obj_246, false);

        lv_obj_t * lv_obj_247 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_247, 72);
        lv_obj_set_y(lv_obj_247, 72);
        lv_obj_set_width(lv_obj_247, 9);
        lv_obj_set_height(lv_obj_247, 9);
        lv_obj_set_style_bg_color(lv_obj_247, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_247, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_247, 0, 0);
        lv_obj_set_style_radius(lv_obj_247, 1, 0);
        lv_obj_set_clickable(lv_obj_247, false);

        lv_obj_t * lv_obj_248 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_248, 216);
        lv_obj_set_y(lv_obj_248, 72);
        lv_obj_set_width(lv_obj_248, 9);
        lv_obj_set_height(lv_obj_248, 9);
        lv_obj_set_style_bg_color(lv_obj_248, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_248, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_248, 0, 0);
        lv_obj_set_style_radius(lv_obj_248, 1, 0);
        lv_obj_set_clickable(lv_obj_248, false);

        lv_obj_t * lv_obj_249 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_249, 240);
        lv_obj_set_y(lv_obj_249, 72);
        lv_obj_set_width(lv_obj_249, 9);
        lv_obj_set_height(lv_obj_249, 9);
        lv_obj_set_style_bg_color(lv_obj_249, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_249, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_249, 0, 0);
        lv_obj_set_style_radius(lv_obj_249, 1, 0);
        lv_obj_set_clickable(lv_obj_249, false);

        lv_obj_t * lv_obj_250 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_250, 264);
        lv_obj_set_y(lv_obj_250, 72);
        lv_obj_set_width(lv_obj_250, 9);
        lv_obj_set_height(lv_obj_250, 9);
        lv_obj_set_style_bg_color(lv_obj_250, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_250, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_250, 0, 0);
        lv_obj_set_style_radius(lv_obj_250, 1, 0);
        lv_obj_set_clickable(lv_obj_250, false);

        lv_obj_t * lv_obj_251 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_251, 84);
        lv_obj_set_y(lv_obj_251, 84);
        lv_obj_set_width(lv_obj_251, 9);
        lv_obj_set_height(lv_obj_251, 9);
        lv_obj_set_style_bg_color(lv_obj_251, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_251, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_251, 0, 0);
        lv_obj_set_style_radius(lv_obj_251, 1, 0);
        lv_obj_set_clickable(lv_obj_251, false);

        lv_obj_t * lv_obj_252 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_252, 228);
        lv_obj_set_y(lv_obj_252, 84);
        lv_obj_set_width(lv_obj_252, 9);
        lv_obj_set_height(lv_obj_252, 9);
        lv_obj_set_style_bg_color(lv_obj_252, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_252, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_252, 0, 0);
        lv_obj_set_style_radius(lv_obj_252, 1, 0);
        lv_obj_set_clickable(lv_obj_252, false);

        lv_obj_t * lv_obj_253 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_253, 24);
        lv_obj_set_y(lv_obj_253, 96);
        lv_obj_set_width(lv_obj_253, 9);
        lv_obj_set_height(lv_obj_253, 9);
        lv_obj_set_style_bg_color(lv_obj_253, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_253, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_253, 0, 0);
        lv_obj_set_style_radius(lv_obj_253, 1, 0);
        lv_obj_set_clickable(lv_obj_253, false);

        lv_obj_t * lv_obj_254 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_254, 48);
        lv_obj_set_y(lv_obj_254, 96);
        lv_obj_set_width(lv_obj_254, 9);
        lv_obj_set_height(lv_obj_254, 9);
        lv_obj_set_style_bg_color(lv_obj_254, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_254, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_254, 0, 0);
        lv_obj_set_style_radius(lv_obj_254, 1, 0);
        lv_obj_set_clickable(lv_obj_254, false);

        lv_obj_t * lv_obj_255 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_255, 72);
        lv_obj_set_y(lv_obj_255, 96);
        lv_obj_set_width(lv_obj_255, 9);
        lv_obj_set_height(lv_obj_255, 9);
        lv_obj_set_style_bg_color(lv_obj_255, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_255, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_255, 0, 0);
        lv_obj_set_style_radius(lv_obj_255, 1, 0);
        lv_obj_set_clickable(lv_obj_255, false);

        lv_obj_t * lv_obj_256 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_256, 96);
        lv_obj_set_y(lv_obj_256, 96);
        lv_obj_set_width(lv_obj_256, 9);
        lv_obj_set_height(lv_obj_256, 9);
        lv_obj_set_style_bg_color(lv_obj_256, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_256, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_256, 0, 0);
        lv_obj_set_style_radius(lv_obj_256, 1, 0);
        lv_obj_set_clickable(lv_obj_256, false);

        lv_obj_t * lv_obj_257 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_257, 120);
        lv_obj_set_y(lv_obj_257, 96);
        lv_obj_set_width(lv_obj_257, 9);
        lv_obj_set_height(lv_obj_257, 9);
        lv_obj_set_style_bg_color(lv_obj_257, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_257, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_257, 0, 0);
        lv_obj_set_style_radius(lv_obj_257, 1, 0);
        lv_obj_set_clickable(lv_obj_257, false);

        lv_obj_t * lv_obj_258 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_258, 144);
        lv_obj_set_y(lv_obj_258, 96);
        lv_obj_set_width(lv_obj_258, 9);
        lv_obj_set_height(lv_obj_258, 9);
        lv_obj_set_style_bg_color(lv_obj_258, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_258, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_258, 0, 0);
        lv_obj_set_style_radius(lv_obj_258, 1, 0);
        lv_obj_set_clickable(lv_obj_258, false);

        lv_obj_t * lv_obj_259 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_259, 168);
        lv_obj_set_y(lv_obj_259, 96);
        lv_obj_set_width(lv_obj_259, 9);
        lv_obj_set_height(lv_obj_259, 9);
        lv_obj_set_style_bg_color(lv_obj_259, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_259, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_259, 0, 0);
        lv_obj_set_style_radius(lv_obj_259, 1, 0);
        lv_obj_set_clickable(lv_obj_259, false);

        lv_obj_t * lv_obj_260 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_260, 192);
        lv_obj_set_y(lv_obj_260, 96);
        lv_obj_set_width(lv_obj_260, 9);
        lv_obj_set_height(lv_obj_260, 9);
        lv_obj_set_style_bg_color(lv_obj_260, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_260, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_260, 0, 0);
        lv_obj_set_style_radius(lv_obj_260, 1, 0);
        lv_obj_set_clickable(lv_obj_260, false);

        lv_obj_t * lv_obj_261 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_261, 216);
        lv_obj_set_y(lv_obj_261, 96);
        lv_obj_set_width(lv_obj_261, 9);
        lv_obj_set_height(lv_obj_261, 9);
        lv_obj_set_style_bg_color(lv_obj_261, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_261, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_261, 0, 0);
        lv_obj_set_style_radius(lv_obj_261, 1, 0);
        lv_obj_set_clickable(lv_obj_261, false);

        lv_obj_t * lv_obj_262 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_262, 240);
        lv_obj_set_y(lv_obj_262, 96);
        lv_obj_set_width(lv_obj_262, 9);
        lv_obj_set_height(lv_obj_262, 9);
        lv_obj_set_style_bg_color(lv_obj_262, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_262, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_262, 0, 0);
        lv_obj_set_style_radius(lv_obj_262, 1, 0);
        lv_obj_set_clickable(lv_obj_262, false);

        lv_obj_t * lv_obj_263 = lv_obj_create(lv_obj_213);
        lv_obj_set_x(lv_obj_263, 264);
        lv_obj_set_y(lv_obj_263, 96);
        lv_obj_set_width(lv_obj_263, 9);
        lv_obj_set_height(lv_obj_263, 9);
        lv_obj_set_style_bg_color(lv_obj_263, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_263, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_263, 0, 0);
        lv_obj_set_style_radius(lv_obj_263, 1, 0);
        lv_obj_set_clickable(lv_obj_263, false);

        lv_obj_t * lv_obj_264 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_264, lv_pct(100));
        lv_obj_set_height(lv_obj_264, lv_pct(100));
        lv_subject_add_observer_obj(inst->pattern, bayer_wallpaper_lv_obj_264_hidden_binding_cb, lv_obj_264, inst);
        lv_obj_set_style_bg_opa(lv_obj_264, 0, 0);
        lv_obj_set_style_border_width(lv_obj_264, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_264, 0, 0);
        lv_obj_set_scrollable(lv_obj_264, false);
        lv_obj_set_clickable(lv_obj_264, false);
        lv_obj_t * lv_obj_265 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_265, 0);
        lv_obj_set_y(lv_obj_265, 0);
        lv_obj_set_width(lv_obj_265, 9);
        lv_obj_set_height(lv_obj_265, 9);
        lv_obj_set_style_bg_color(lv_obj_265, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_265, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_265, 0, 0);
        lv_obj_set_style_radius(lv_obj_265, 1, 0);
        lv_obj_set_clickable(lv_obj_265, false);

        lv_obj_t * lv_obj_266 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_266, 24);
        lv_obj_set_y(lv_obj_266, 0);
        lv_obj_set_width(lv_obj_266, 9);
        lv_obj_set_height(lv_obj_266, 9);
        lv_obj_set_style_bg_color(lv_obj_266, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_266, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_266, 0, 0);
        lv_obj_set_style_radius(lv_obj_266, 1, 0);
        lv_obj_set_clickable(lv_obj_266, false);

        lv_obj_t * lv_obj_267 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_267, 48);
        lv_obj_set_y(lv_obj_267, 0);
        lv_obj_set_width(lv_obj_267, 9);
        lv_obj_set_height(lv_obj_267, 9);
        lv_obj_set_style_bg_color(lv_obj_267, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_267, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_267, 0, 0);
        lv_obj_set_style_radius(lv_obj_267, 1, 0);
        lv_obj_set_clickable(lv_obj_267, false);

        lv_obj_t * lv_obj_268 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_268, 60);
        lv_obj_set_y(lv_obj_268, 0);
        lv_obj_set_width(lv_obj_268, 9);
        lv_obj_set_height(lv_obj_268, 9);
        lv_obj_set_style_bg_color(lv_obj_268, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_268, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_268, 0, 0);
        lv_obj_set_style_radius(lv_obj_268, 1, 0);
        lv_obj_set_clickable(lv_obj_268, false);

        lv_obj_t * lv_obj_269 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_269, 72);
        lv_obj_set_y(lv_obj_269, 0);
        lv_obj_set_width(lv_obj_269, 9);
        lv_obj_set_height(lv_obj_269, 9);
        lv_obj_set_style_bg_color(lv_obj_269, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_269, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_269, 0, 0);
        lv_obj_set_style_radius(lv_obj_269, 1, 0);
        lv_obj_set_clickable(lv_obj_269, false);

        lv_obj_t * lv_obj_270 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_270, 84);
        lv_obj_set_y(lv_obj_270, 0);
        lv_obj_set_width(lv_obj_270, 9);
        lv_obj_set_height(lv_obj_270, 9);
        lv_obj_set_style_bg_color(lv_obj_270, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_270, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_270, 0, 0);
        lv_obj_set_style_radius(lv_obj_270, 1, 0);
        lv_obj_set_clickable(lv_obj_270, false);

        lv_obj_t * lv_obj_271 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_271, 96);
        lv_obj_set_y(lv_obj_271, 0);
        lv_obj_set_width(lv_obj_271, 9);
        lv_obj_set_height(lv_obj_271, 9);
        lv_obj_set_style_bg_color(lv_obj_271, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_271, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_271, 0, 0);
        lv_obj_set_style_radius(lv_obj_271, 1, 0);
        lv_obj_set_clickable(lv_obj_271, false);

        lv_obj_t * lv_obj_272 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_272, 108);
        lv_obj_set_y(lv_obj_272, 0);
        lv_obj_set_width(lv_obj_272, 9);
        lv_obj_set_height(lv_obj_272, 9);
        lv_obj_set_style_bg_color(lv_obj_272, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_272, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_272, 0, 0);
        lv_obj_set_style_radius(lv_obj_272, 1, 0);
        lv_obj_set_clickable(lv_obj_272, false);

        lv_obj_t * lv_obj_273 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_273, 120);
        lv_obj_set_y(lv_obj_273, 0);
        lv_obj_set_width(lv_obj_273, 9);
        lv_obj_set_height(lv_obj_273, 9);
        lv_obj_set_style_bg_color(lv_obj_273, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_273, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_273, 0, 0);
        lv_obj_set_style_radius(lv_obj_273, 1, 0);
        lv_obj_set_clickable(lv_obj_273, false);

        lv_obj_t * lv_obj_274 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_274, 144);
        lv_obj_set_y(lv_obj_274, 0);
        lv_obj_set_width(lv_obj_274, 9);
        lv_obj_set_height(lv_obj_274, 9);
        lv_obj_set_style_bg_color(lv_obj_274, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_274, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_274, 0, 0);
        lv_obj_set_style_radius(lv_obj_274, 1, 0);
        lv_obj_set_clickable(lv_obj_274, false);

        lv_obj_t * lv_obj_275 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_275, 168);
        lv_obj_set_y(lv_obj_275, 0);
        lv_obj_set_width(lv_obj_275, 9);
        lv_obj_set_height(lv_obj_275, 9);
        lv_obj_set_style_bg_color(lv_obj_275, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_275, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_275, 0, 0);
        lv_obj_set_style_radius(lv_obj_275, 1, 0);
        lv_obj_set_clickable(lv_obj_275, false);

        lv_obj_t * lv_obj_276 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_276, 12);
        lv_obj_set_y(lv_obj_276, 12);
        lv_obj_set_width(lv_obj_276, 9);
        lv_obj_set_height(lv_obj_276, 9);
        lv_obj_set_style_bg_color(lv_obj_276, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_276, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_276, 0, 0);
        lv_obj_set_style_radius(lv_obj_276, 1, 0);
        lv_obj_set_clickable(lv_obj_276, false);

        lv_obj_t * lv_obj_277 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_277, 36);
        lv_obj_set_y(lv_obj_277, 12);
        lv_obj_set_width(lv_obj_277, 9);
        lv_obj_set_height(lv_obj_277, 9);
        lv_obj_set_style_bg_color(lv_obj_277, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_277, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_277, 0, 0);
        lv_obj_set_style_radius(lv_obj_277, 1, 0);
        lv_obj_set_clickable(lv_obj_277, false);

        lv_obj_t * lv_obj_278 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_278, 60);
        lv_obj_set_y(lv_obj_278, 12);
        lv_obj_set_width(lv_obj_278, 9);
        lv_obj_set_height(lv_obj_278, 9);
        lv_obj_set_style_bg_color(lv_obj_278, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_278, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_278, 0, 0);
        lv_obj_set_style_radius(lv_obj_278, 1, 0);
        lv_obj_set_clickable(lv_obj_278, false);

        lv_obj_t * lv_obj_279 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_279, 84);
        lv_obj_set_y(lv_obj_279, 12);
        lv_obj_set_width(lv_obj_279, 9);
        lv_obj_set_height(lv_obj_279, 9);
        lv_obj_set_style_bg_color(lv_obj_279, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_279, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_279, 0, 0);
        lv_obj_set_style_radius(lv_obj_279, 1, 0);
        lv_obj_set_clickable(lv_obj_279, false);

        lv_obj_t * lv_obj_280 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_280, 108);
        lv_obj_set_y(lv_obj_280, 12);
        lv_obj_set_width(lv_obj_280, 9);
        lv_obj_set_height(lv_obj_280, 9);
        lv_obj_set_style_bg_color(lv_obj_280, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_280, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_280, 0, 0);
        lv_obj_set_style_radius(lv_obj_280, 1, 0);
        lv_obj_set_clickable(lv_obj_280, false);

        lv_obj_t * lv_obj_281 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_281, 0);
        lv_obj_set_y(lv_obj_281, 24);
        lv_obj_set_width(lv_obj_281, 9);
        lv_obj_set_height(lv_obj_281, 9);
        lv_obj_set_style_bg_color(lv_obj_281, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_281, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_281, 0, 0);
        lv_obj_set_style_radius(lv_obj_281, 1, 0);
        lv_obj_set_clickable(lv_obj_281, false);

        lv_obj_t * lv_obj_282 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_282, 24);
        lv_obj_set_y(lv_obj_282, 24);
        lv_obj_set_width(lv_obj_282, 9);
        lv_obj_set_height(lv_obj_282, 9);
        lv_obj_set_style_bg_color(lv_obj_282, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_282, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_282, 0, 0);
        lv_obj_set_style_radius(lv_obj_282, 1, 0);
        lv_obj_set_clickable(lv_obj_282, false);

        lv_obj_t * lv_obj_283 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_283, 36);
        lv_obj_set_y(lv_obj_283, 24);
        lv_obj_set_width(lv_obj_283, 9);
        lv_obj_set_height(lv_obj_283, 9);
        lv_obj_set_style_bg_color(lv_obj_283, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_283, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_283, 0, 0);
        lv_obj_set_style_radius(lv_obj_283, 1, 0);
        lv_obj_set_clickable(lv_obj_283, false);

        lv_obj_t * lv_obj_284 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_284, 48);
        lv_obj_set_y(lv_obj_284, 24);
        lv_obj_set_width(lv_obj_284, 9);
        lv_obj_set_height(lv_obj_284, 9);
        lv_obj_set_style_bg_color(lv_obj_284, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_284, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_284, 0, 0);
        lv_obj_set_style_radius(lv_obj_284, 1, 0);
        lv_obj_set_clickable(lv_obj_284, false);

        lv_obj_t * lv_obj_285 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_285, 72);
        lv_obj_set_y(lv_obj_285, 24);
        lv_obj_set_width(lv_obj_285, 9);
        lv_obj_set_height(lv_obj_285, 9);
        lv_obj_set_style_bg_color(lv_obj_285, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_285, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_285, 0, 0);
        lv_obj_set_style_radius(lv_obj_285, 1, 0);
        lv_obj_set_clickable(lv_obj_285, false);

        lv_obj_t * lv_obj_286 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_286, 96);
        lv_obj_set_y(lv_obj_286, 24);
        lv_obj_set_width(lv_obj_286, 9);
        lv_obj_set_height(lv_obj_286, 9);
        lv_obj_set_style_bg_color(lv_obj_286, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_286, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_286, 0, 0);
        lv_obj_set_style_radius(lv_obj_286, 1, 0);
        lv_obj_set_clickable(lv_obj_286, false);

        lv_obj_t * lv_obj_287 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_287, 120);
        lv_obj_set_y(lv_obj_287, 24);
        lv_obj_set_width(lv_obj_287, 9);
        lv_obj_set_height(lv_obj_287, 9);
        lv_obj_set_style_bg_color(lv_obj_287, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_287, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_287, 0, 0);
        lv_obj_set_style_radius(lv_obj_287, 1, 0);
        lv_obj_set_clickable(lv_obj_287, false);

        lv_obj_t * lv_obj_288 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_288, 264);
        lv_obj_set_y(lv_obj_288, 24);
        lv_obj_set_width(lv_obj_288, 9);
        lv_obj_set_height(lv_obj_288, 9);
        lv_obj_set_style_bg_color(lv_obj_288, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_288, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_288, 0, 0);
        lv_obj_set_style_radius(lv_obj_288, 1, 0);
        lv_obj_set_clickable(lv_obj_288, false);

        lv_obj_t * lv_obj_289 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_289, 12);
        lv_obj_set_y(lv_obj_289, 36);
        lv_obj_set_width(lv_obj_289, 9);
        lv_obj_set_height(lv_obj_289, 9);
        lv_obj_set_style_bg_color(lv_obj_289, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_289, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_289, 0, 0);
        lv_obj_set_style_radius(lv_obj_289, 1, 0);
        lv_obj_set_clickable(lv_obj_289, false);

        lv_obj_t * lv_obj_290 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_290, 36);
        lv_obj_set_y(lv_obj_290, 36);
        lv_obj_set_width(lv_obj_290, 9);
        lv_obj_set_height(lv_obj_290, 9);
        lv_obj_set_style_bg_color(lv_obj_290, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_290, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_290, 0, 0);
        lv_obj_set_style_radius(lv_obj_290, 1, 0);
        lv_obj_set_clickable(lv_obj_290, false);

        lv_obj_t * lv_obj_291 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_291, 60);
        lv_obj_set_y(lv_obj_291, 36);
        lv_obj_set_width(lv_obj_291, 9);
        lv_obj_set_height(lv_obj_291, 9);
        lv_obj_set_style_bg_color(lv_obj_291, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_291, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_291, 0, 0);
        lv_obj_set_style_radius(lv_obj_291, 1, 0);
        lv_obj_set_clickable(lv_obj_291, false);

        lv_obj_t * lv_obj_292 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_292, 84);
        lv_obj_set_y(lv_obj_292, 36);
        lv_obj_set_width(lv_obj_292, 9);
        lv_obj_set_height(lv_obj_292, 9);
        lv_obj_set_style_bg_color(lv_obj_292, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_292, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_292, 0, 0);
        lv_obj_set_style_radius(lv_obj_292, 1, 0);
        lv_obj_set_clickable(lv_obj_292, false);

        lv_obj_t * lv_obj_293 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_293, 276);
        lv_obj_set_y(lv_obj_293, 36);
        lv_obj_set_width(lv_obj_293, 9);
        lv_obj_set_height(lv_obj_293, 9);
        lv_obj_set_style_bg_color(lv_obj_293, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_293, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_293, 0, 0);
        lv_obj_set_style_radius(lv_obj_293, 1, 0);
        lv_obj_set_clickable(lv_obj_293, false);

        lv_obj_t * lv_obj_294 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_294, 0);
        lv_obj_set_y(lv_obj_294, 48);
        lv_obj_set_width(lv_obj_294, 9);
        lv_obj_set_height(lv_obj_294, 9);
        lv_obj_set_style_bg_color(lv_obj_294, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_294, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_294, 0, 0);
        lv_obj_set_style_radius(lv_obj_294, 1, 0);
        lv_obj_set_clickable(lv_obj_294, false);

        lv_obj_t * lv_obj_295 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_295, 12);
        lv_obj_set_y(lv_obj_295, 48);
        lv_obj_set_width(lv_obj_295, 9);
        lv_obj_set_height(lv_obj_295, 9);
        lv_obj_set_style_bg_color(lv_obj_295, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_295, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_295, 0, 0);
        lv_obj_set_style_radius(lv_obj_295, 1, 0);
        lv_obj_set_clickable(lv_obj_295, false);

        lv_obj_t * lv_obj_296 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_296, 24);
        lv_obj_set_y(lv_obj_296, 48);
        lv_obj_set_width(lv_obj_296, 9);
        lv_obj_set_height(lv_obj_296, 9);
        lv_obj_set_style_bg_color(lv_obj_296, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_296, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_296, 0, 0);
        lv_obj_set_style_radius(lv_obj_296, 1, 0);
        lv_obj_set_clickable(lv_obj_296, false);

        lv_obj_t * lv_obj_297 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_297, 48);
        lv_obj_set_y(lv_obj_297, 48);
        lv_obj_set_width(lv_obj_297, 9);
        lv_obj_set_height(lv_obj_297, 9);
        lv_obj_set_style_bg_color(lv_obj_297, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_297, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_297, 0, 0);
        lv_obj_set_style_radius(lv_obj_297, 1, 0);
        lv_obj_set_clickable(lv_obj_297, false);

        lv_obj_t * lv_obj_298 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_298, 72);
        lv_obj_set_y(lv_obj_298, 48);
        lv_obj_set_width(lv_obj_298, 9);
        lv_obj_set_height(lv_obj_298, 9);
        lv_obj_set_style_bg_color(lv_obj_298, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_298, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_298, 0, 0);
        lv_obj_set_style_radius(lv_obj_298, 1, 0);
        lv_obj_set_clickable(lv_obj_298, false);

        lv_obj_t * lv_obj_299 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_299, 96);
        lv_obj_set_y(lv_obj_299, 48);
        lv_obj_set_width(lv_obj_299, 9);
        lv_obj_set_height(lv_obj_299, 9);
        lv_obj_set_style_bg_color(lv_obj_299, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_299, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_299, 0, 0);
        lv_obj_set_style_radius(lv_obj_299, 1, 0);
        lv_obj_set_clickable(lv_obj_299, false);

        lv_obj_t * lv_obj_300 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_300, 240);
        lv_obj_set_y(lv_obj_300, 48);
        lv_obj_set_width(lv_obj_300, 9);
        lv_obj_set_height(lv_obj_300, 9);
        lv_obj_set_style_bg_color(lv_obj_300, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_300, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_300, 0, 0);
        lv_obj_set_style_radius(lv_obj_300, 1, 0);
        lv_obj_set_clickable(lv_obj_300, false);

        lv_obj_t * lv_obj_301 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_301, 264);
        lv_obj_set_y(lv_obj_301, 48);
        lv_obj_set_width(lv_obj_301, 9);
        lv_obj_set_height(lv_obj_301, 9);
        lv_obj_set_style_bg_color(lv_obj_301, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_301, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_301, 0, 0);
        lv_obj_set_style_radius(lv_obj_301, 1, 0);
        lv_obj_set_clickable(lv_obj_301, false);

        lv_obj_t * lv_obj_302 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_302, 12);
        lv_obj_set_y(lv_obj_302, 60);
        lv_obj_set_width(lv_obj_302, 9);
        lv_obj_set_height(lv_obj_302, 9);
        lv_obj_set_style_bg_color(lv_obj_302, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_302, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_302, 0, 0);
        lv_obj_set_style_radius(lv_obj_302, 1, 0);
        lv_obj_set_clickable(lv_obj_302, false);

        lv_obj_t * lv_obj_303 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_303, 36);
        lv_obj_set_y(lv_obj_303, 60);
        lv_obj_set_width(lv_obj_303, 9);
        lv_obj_set_height(lv_obj_303, 9);
        lv_obj_set_style_bg_color(lv_obj_303, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_303, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_303, 0, 0);
        lv_obj_set_style_radius(lv_obj_303, 1, 0);
        lv_obj_set_clickable(lv_obj_303, false);

        lv_obj_t * lv_obj_304 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_304, 60);
        lv_obj_set_y(lv_obj_304, 60);
        lv_obj_set_width(lv_obj_304, 9);
        lv_obj_set_height(lv_obj_304, 9);
        lv_obj_set_style_bg_color(lv_obj_304, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_304, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_304, 0, 0);
        lv_obj_set_style_radius(lv_obj_304, 1, 0);
        lv_obj_set_clickable(lv_obj_304, false);

        lv_obj_t * lv_obj_305 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_305, 252);
        lv_obj_set_y(lv_obj_305, 60);
        lv_obj_set_width(lv_obj_305, 9);
        lv_obj_set_height(lv_obj_305, 9);
        lv_obj_set_style_bg_color(lv_obj_305, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_305, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_305, 0, 0);
        lv_obj_set_style_radius(lv_obj_305, 1, 0);
        lv_obj_set_clickable(lv_obj_305, false);

        lv_obj_t * lv_obj_306 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_306, 276);
        lv_obj_set_y(lv_obj_306, 60);
        lv_obj_set_width(lv_obj_306, 9);
        lv_obj_set_height(lv_obj_306, 9);
        lv_obj_set_style_bg_color(lv_obj_306, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_306, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_306, 0, 0);
        lv_obj_set_style_radius(lv_obj_306, 1, 0);
        lv_obj_set_clickable(lv_obj_306, false);

        lv_obj_t * lv_obj_307 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_307, 0);
        lv_obj_set_y(lv_obj_307, 72);
        lv_obj_set_width(lv_obj_307, 9);
        lv_obj_set_height(lv_obj_307, 9);
        lv_obj_set_style_bg_color(lv_obj_307, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_307, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_307, 0, 0);
        lv_obj_set_style_radius(lv_obj_307, 1, 0);
        lv_obj_set_clickable(lv_obj_307, false);

        lv_obj_t * lv_obj_308 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_308, 24);
        lv_obj_set_y(lv_obj_308, 72);
        lv_obj_set_width(lv_obj_308, 9);
        lv_obj_set_height(lv_obj_308, 9);
        lv_obj_set_style_bg_color(lv_obj_308, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_308, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_308, 0, 0);
        lv_obj_set_style_radius(lv_obj_308, 1, 0);
        lv_obj_set_clickable(lv_obj_308, false);

        lv_obj_t * lv_obj_309 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_309, 48);
        lv_obj_set_y(lv_obj_309, 72);
        lv_obj_set_width(lv_obj_309, 9);
        lv_obj_set_height(lv_obj_309, 9);
        lv_obj_set_style_bg_color(lv_obj_309, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_309, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_309, 0, 0);
        lv_obj_set_style_radius(lv_obj_309, 1, 0);
        lv_obj_set_clickable(lv_obj_309, false);

        lv_obj_t * lv_obj_310 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_310, 72);
        lv_obj_set_y(lv_obj_310, 72);
        lv_obj_set_width(lv_obj_310, 9);
        lv_obj_set_height(lv_obj_310, 9);
        lv_obj_set_style_bg_color(lv_obj_310, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_310, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_310, 0, 0);
        lv_obj_set_style_radius(lv_obj_310, 1, 0);
        lv_obj_set_clickable(lv_obj_310, false);

        lv_obj_t * lv_obj_311 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_311, 216);
        lv_obj_set_y(lv_obj_311, 72);
        lv_obj_set_width(lv_obj_311, 9);
        lv_obj_set_height(lv_obj_311, 9);
        lv_obj_set_style_bg_color(lv_obj_311, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_311, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_311, 0, 0);
        lv_obj_set_style_radius(lv_obj_311, 1, 0);
        lv_obj_set_clickable(lv_obj_311, false);

        lv_obj_t * lv_obj_312 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_312, 240);
        lv_obj_set_y(lv_obj_312, 72);
        lv_obj_set_width(lv_obj_312, 9);
        lv_obj_set_height(lv_obj_312, 9);
        lv_obj_set_style_bg_color(lv_obj_312, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_312, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_312, 0, 0);
        lv_obj_set_style_radius(lv_obj_312, 1, 0);
        lv_obj_set_clickable(lv_obj_312, false);

        lv_obj_t * lv_obj_313 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_313, 264);
        lv_obj_set_y(lv_obj_313, 72);
        lv_obj_set_width(lv_obj_313, 9);
        lv_obj_set_height(lv_obj_313, 9);
        lv_obj_set_style_bg_color(lv_obj_313, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_313, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_313, 0, 0);
        lv_obj_set_style_radius(lv_obj_313, 1, 0);
        lv_obj_set_clickable(lv_obj_313, false);

        lv_obj_t * lv_obj_314 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_314, 276);
        lv_obj_set_y(lv_obj_314, 72);
        lv_obj_set_width(lv_obj_314, 9);
        lv_obj_set_height(lv_obj_314, 9);
        lv_obj_set_style_bg_color(lv_obj_314, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_314, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_314, 0, 0);
        lv_obj_set_style_radius(lv_obj_314, 1, 0);
        lv_obj_set_clickable(lv_obj_314, false);

        lv_obj_t * lv_obj_315 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_315, 12);
        lv_obj_set_y(lv_obj_315, 84);
        lv_obj_set_width(lv_obj_315, 9);
        lv_obj_set_height(lv_obj_315, 9);
        lv_obj_set_style_bg_color(lv_obj_315, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_315, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_315, 0, 0);
        lv_obj_set_style_radius(lv_obj_315, 1, 0);
        lv_obj_set_clickable(lv_obj_315, false);

        lv_obj_t * lv_obj_316 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_316, 228);
        lv_obj_set_y(lv_obj_316, 84);
        lv_obj_set_width(lv_obj_316, 9);
        lv_obj_set_height(lv_obj_316, 9);
        lv_obj_set_style_bg_color(lv_obj_316, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_316, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_316, 0, 0);
        lv_obj_set_style_radius(lv_obj_316, 1, 0);
        lv_obj_set_clickable(lv_obj_316, false);

        lv_obj_t * lv_obj_317 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_317, 252);
        lv_obj_set_y(lv_obj_317, 84);
        lv_obj_set_width(lv_obj_317, 9);
        lv_obj_set_height(lv_obj_317, 9);
        lv_obj_set_style_bg_color(lv_obj_317, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_317, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_317, 0, 0);
        lv_obj_set_style_radius(lv_obj_317, 1, 0);
        lv_obj_set_clickable(lv_obj_317, false);

        lv_obj_t * lv_obj_318 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_318, 276);
        lv_obj_set_y(lv_obj_318, 84);
        lv_obj_set_width(lv_obj_318, 9);
        lv_obj_set_height(lv_obj_318, 9);
        lv_obj_set_style_bg_color(lv_obj_318, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_318, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_318, 0, 0);
        lv_obj_set_style_radius(lv_obj_318, 1, 0);
        lv_obj_set_clickable(lv_obj_318, false);

        lv_obj_t * lv_obj_319 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_319, 0);
        lv_obj_set_y(lv_obj_319, 96);
        lv_obj_set_width(lv_obj_319, 9);
        lv_obj_set_height(lv_obj_319, 9);
        lv_obj_set_style_bg_color(lv_obj_319, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_319, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_319, 0, 0);
        lv_obj_set_style_radius(lv_obj_319, 1, 0);
        lv_obj_set_clickable(lv_obj_319, false);

        lv_obj_t * lv_obj_320 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_320, 24);
        lv_obj_set_y(lv_obj_320, 96);
        lv_obj_set_width(lv_obj_320, 9);
        lv_obj_set_height(lv_obj_320, 9);
        lv_obj_set_style_bg_color(lv_obj_320, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_320, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_320, 0, 0);
        lv_obj_set_style_radius(lv_obj_320, 1, 0);
        lv_obj_set_clickable(lv_obj_320, false);

        lv_obj_t * lv_obj_321 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_321, 48);
        lv_obj_set_y(lv_obj_321, 96);
        lv_obj_set_width(lv_obj_321, 9);
        lv_obj_set_height(lv_obj_321, 9);
        lv_obj_set_style_bg_color(lv_obj_321, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_321, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_321, 0, 0);
        lv_obj_set_style_radius(lv_obj_321, 1, 0);
        lv_obj_set_clickable(lv_obj_321, false);

        lv_obj_t * lv_obj_322 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_322, 144);
        lv_obj_set_y(lv_obj_322, 96);
        lv_obj_set_width(lv_obj_322, 9);
        lv_obj_set_height(lv_obj_322, 9);
        lv_obj_set_style_bg_color(lv_obj_322, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_322, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_322, 0, 0);
        lv_obj_set_style_radius(lv_obj_322, 1, 0);
        lv_obj_set_clickable(lv_obj_322, false);

        lv_obj_t * lv_obj_323 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_323, 168);
        lv_obj_set_y(lv_obj_323, 96);
        lv_obj_set_width(lv_obj_323, 9);
        lv_obj_set_height(lv_obj_323, 9);
        lv_obj_set_style_bg_color(lv_obj_323, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_323, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_323, 0, 0);
        lv_obj_set_style_radius(lv_obj_323, 1, 0);
        lv_obj_set_clickable(lv_obj_323, false);

        lv_obj_t * lv_obj_324 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_324, 192);
        lv_obj_set_y(lv_obj_324, 96);
        lv_obj_set_width(lv_obj_324, 9);
        lv_obj_set_height(lv_obj_324, 9);
        lv_obj_set_style_bg_color(lv_obj_324, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_324, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_324, 0, 0);
        lv_obj_set_style_radius(lv_obj_324, 1, 0);
        lv_obj_set_clickable(lv_obj_324, false);

        lv_obj_t * lv_obj_325 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_325, 216);
        lv_obj_set_y(lv_obj_325, 96);
        lv_obj_set_width(lv_obj_325, 9);
        lv_obj_set_height(lv_obj_325, 9);
        lv_obj_set_style_bg_color(lv_obj_325, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_325, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_325, 0, 0);
        lv_obj_set_style_radius(lv_obj_325, 1, 0);
        lv_obj_set_clickable(lv_obj_325, false);

        lv_obj_t * lv_obj_326 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_326, 240);
        lv_obj_set_y(lv_obj_326, 96);
        lv_obj_set_width(lv_obj_326, 9);
        lv_obj_set_height(lv_obj_326, 9);
        lv_obj_set_style_bg_color(lv_obj_326, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_326, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_326, 0, 0);
        lv_obj_set_style_radius(lv_obj_326, 1, 0);
        lv_obj_set_clickable(lv_obj_326, false);

        lv_obj_t * lv_obj_327 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_327, 252);
        lv_obj_set_y(lv_obj_327, 96);
        lv_obj_set_width(lv_obj_327, 9);
        lv_obj_set_height(lv_obj_327, 9);
        lv_obj_set_style_bg_color(lv_obj_327, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_327, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_327, 0, 0);
        lv_obj_set_style_radius(lv_obj_327, 1, 0);
        lv_obj_set_clickable(lv_obj_327, false);

        lv_obj_t * lv_obj_328 = lv_obj_create(lv_obj_264);
        lv_obj_set_x(lv_obj_328, 264);
        lv_obj_set_y(lv_obj_328, 96);
        lv_obj_set_width(lv_obj_328, 9);
        lv_obj_set_height(lv_obj_328, 9);
        lv_obj_set_style_bg_color(lv_obj_328, lv_color_hex(0x111113), 0);
        lv_obj_set_style_bg_opa(lv_obj_328, (255 * 28 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_328, 0, 0);
        lv_obj_set_style_radius(lv_obj_328, 1, 0);
        lv_obj_set_clickable(lv_obj_328, false);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _BAYER_WALLPAPER_TIMELINE_CNT);
        at_array[BAYER_WALLPAPER_TIMELINE_TIMELINE_BREATH] = timeline_timeline_breath_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_obj_0, bayer_wallpaper_play_timeline_event_trigger_code, bayer_wallpaper_get_timeline(lv_obj_0, BAYER_WALLPAPER_TIMELINE_TIMELINE_BREATH), 0, false);
        if(true) lv_obj_send_event(lv_obj_0, bayer_wallpaper_play_timeline_event_trigger_code, NULL);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, bayer_wallpaper_delete_cb, LV_EVENT_DELETE, inst);
    else bayer_wallpaper_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void bayer_wallpaper_set_pattern(lv_obj_t * obj, bayer_wallpaper_pattern_t pattern)
{
    bayer_wallpaper_t * inst = bayer_wallpaper_get_instance(obj);
    if(inst) lv_subject_set_int(inst->pattern, pattern);
}

bayer_wallpaper_pattern_t bayer_wallpaper_get_pattern(lv_obj_t * obj)
{
    bayer_wallpaper_t * inst = bayer_wallpaper_get_instance(obj);
    return inst ? (bayer_wallpaper_pattern_t)lv_subject_get_int(inst->pattern) : (bayer_wallpaper_pattern_t)0;
}

lv_anim_timeline_t * bayer_wallpaper_get_timeline(lv_obj_t * obj, bayer_wallpaper_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _BAYER_WALLPAPER_TIMELINE_CNT) {
        LV_LOG_WARN("bayer_wallpaper has no timeline with %d ID", timeline_id);
        return NULL;
    }

    bayer_wallpaper_t * inst = bayer_wallpaper_get_instance(obj);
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

static lv_anim_timeline_t * timeline_timeline_breath_create(lv_obj_t * obj)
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
    lv_anim_set_values(&a, 150, 255);
    lv_anim_set_duration(&a, 3200);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 255, 150);
    lv_anim_set_duration(&a, 3200);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_timeline_add(at, 3200, &a);

    return at;
}

static void bayer_wallpaper_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static bayer_wallpaper_t * bayer_wallpaper_get_instance(lv_obj_t * obj)
{
    bayer_wallpaper_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, bayer_wallpaper_get_instance_event, &inst);
    }
    return inst;
}

static void bayer_wallpaper_destroy_instance(bayer_wallpaper_t * inst)
{
    lv_subject_delete(inst->pattern);
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void bayer_wallpaper_delete_cb(lv_event_t * e)
{
    bayer_wallpaper_destroy_instance(lv_event_get_user_data(e));
}

static void bayer_wallpaper_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    bayer_wallpaper_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->pattern) != BAYER_WALLPAPER_PATTERN_PERIWINKLE_WAVE);
}

static void bayer_wallpaper_lv_obj_74_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    bayer_wallpaper_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->pattern) != BAYER_WALLPAPER_PATTERN_THERMAL_OBSIDIAN);
}

static void bayer_wallpaper_lv_obj_135_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    bayer_wallpaper_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->pattern) != BAYER_WALLPAPER_PATTERN_TILE_GLOBE);
}

static void bayer_wallpaper_lv_obj_190_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    bayer_wallpaper_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->pattern) != BAYER_WALLPAPER_PATTERN_BOTANICAL_STEM);
}

static void bayer_wallpaper_lv_obj_213_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    bayer_wallpaper_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->pattern) != BAYER_WALLPAPER_PATTERN_OCHRE_ARCH);
}

static void bayer_wallpaper_lv_obj_264_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    bayer_wallpaper_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->pattern) != BAYER_WALLPAPER_PATTERN_MONO_GRID);
}

