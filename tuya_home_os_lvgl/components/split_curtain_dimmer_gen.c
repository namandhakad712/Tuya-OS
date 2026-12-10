/**
 * @file split_curtain_dimmer_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "split_curtain_dimmer_gen.h"
#include "../tuya_home_os.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * kelvin;
} split_curtain_dimmer_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t split_curtain_dimmer_get_instance_event;
static void split_curtain_dimmer_get_instance_cb(lv_event_t * e);
static split_curtain_dimmer_t * split_curtain_dimmer_get_instance(lv_obj_t * obj);
static void split_curtain_dimmer_destroy_instance(split_curtain_dimmer_t * inst);
static void split_curtain_dimmer_delete_cb(lv_event_t * e);
static lv_style_t * split_curtain_dimmer_kelvin_candle_ref; /* set in create(), read by a binding callback */
static lv_style_t * split_curtain_dimmer_kelvin_day_ref; /* set in create(), read by a binding callback */
static lv_style_t * split_curtain_dimmer_kelvin_crisp_ref; /* set in create(), read by a binding callback */
static void split_curtain_dimmer_lv_slider_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void split_curtain_dimmer_lv_slider_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void split_curtain_dimmer_lv_slider_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * split_curtain_dimmer_create(lv_obj_t * parent, lv_subject_t * level)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t kelvin_candle;
    static lv_style_t kelvin_warm;
    static lv_style_t kelvin_day;
    static lv_style_t kelvin_crisp;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&kelvin_candle);
        lv_style_init(&kelvin_warm);
        lv_style_init(&kelvin_day);
        lv_style_init(&kelvin_crisp);

        lv_style_set_bg_color(&kelvin_candle, lv_color_hex(0xF59E0B));
        lv_style_set_bg_color(&kelvin_warm, lv_color_hex(0xFBBF24));
        lv_style_set_bg_color(&kelvin_day, lv_color_hex(0x93C5FD));
        lv_style_set_bg_color(&kelvin_crisp, lv_color_hex(0x818CF8));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(split_curtain_dimmer_get_instance_event == 0) split_curtain_dimmer_get_instance_event = lv_event_register_id();
    split_curtain_dimmer_t * inst = lv_malloc(sizeof(split_curtain_dimmer_t));
    lv_memzero(inst, sizeof(split_curtain_dimmer_t));
    inst->kelvin = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->kelvin, SPLIT_CURTAIN_DIMMER_KELVIN_WARM);

    #if TUYA_HOME_OS_CHECK_COMPILE_TARGET(TUYA_HOME_OS_TARGET_ALL)
    if (tuya_home_os_check_target(TUYA_HOME_OS_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "split_curtain_dimmer_#");
        lv_obj_add_event_cb(lv_obj_0, split_curtain_dimmer_get_instance_cb, split_curtain_dimmer_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 168);
        lv_obj_set_style_radius(lv_obj_0, RADIUS_CARD, 0);
        lv_obj_set_style_clip_corner(lv_obj_0, true, 0);
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x141418), 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_0, 1, 0);
        lv_obj_set_style_border_color(lv_obj_0, COL_BORDER_DARK, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 140);
        lv_obj_set_height(lv_obj_1, 168);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_bg_opa(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_2, 48);
        lv_obj_set_y(lv_obj_2, 0);
        lv_obj_set_width(lv_obj_2, 9);
        lv_obj_set_height(lv_obj_2, 9);
        lv_obj_set_style_bg_color(lv_obj_2, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_2, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_2, 0, 0);
        lv_obj_set_style_radius(lv_obj_2, 1, 0);
        lv_obj_set_clickable(lv_obj_2, false);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_3, 72);
        lv_obj_set_y(lv_obj_3, 0);
        lv_obj_set_width(lv_obj_3, 9);
        lv_obj_set_height(lv_obj_3, 9);
        lv_obj_set_style_bg_color(lv_obj_3, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_3, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_3, 0, 0);
        lv_obj_set_style_radius(lv_obj_3, 1, 0);
        lv_obj_set_clickable(lv_obj_3, false);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_4, 60);
        lv_obj_set_y(lv_obj_4, 12);
        lv_obj_set_width(lv_obj_4, 9);
        lv_obj_set_height(lv_obj_4, 9);
        lv_obj_set_style_bg_color(lv_obj_4, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_4, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_4, 0, 0);
        lv_obj_set_style_radius(lv_obj_4, 1, 0);
        lv_obj_set_clickable(lv_obj_4, false);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_5, 24);
        lv_obj_set_y(lv_obj_5, 24);
        lv_obj_set_width(lv_obj_5, 9);
        lv_obj_set_height(lv_obj_5, 9);
        lv_obj_set_style_bg_color(lv_obj_5, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_5, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_5, 0, 0);
        lv_obj_set_style_radius(lv_obj_5, 1, 0);
        lv_obj_set_clickable(lv_obj_5, false);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_6, 48);
        lv_obj_set_y(lv_obj_6, 24);
        lv_obj_set_width(lv_obj_6, 9);
        lv_obj_set_height(lv_obj_6, 9);
        lv_obj_set_style_bg_color(lv_obj_6, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_6, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_6, 0, 0);
        lv_obj_set_style_radius(lv_obj_6, 1, 0);
        lv_obj_set_clickable(lv_obj_6, false);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_7, 72);
        lv_obj_set_y(lv_obj_7, 24);
        lv_obj_set_width(lv_obj_7, 9);
        lv_obj_set_height(lv_obj_7, 9);
        lv_obj_set_style_bg_color(lv_obj_7, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_7, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_7, 0, 0);
        lv_obj_set_style_radius(lv_obj_7, 1, 0);
        lv_obj_set_clickable(lv_obj_7, false);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_8, 96);
        lv_obj_set_y(lv_obj_8, 24);
        lv_obj_set_width(lv_obj_8, 9);
        lv_obj_set_height(lv_obj_8, 9);
        lv_obj_set_style_bg_color(lv_obj_8, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_8, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_8, 0, 0);
        lv_obj_set_style_radius(lv_obj_8, 1, 0);
        lv_obj_set_clickable(lv_obj_8, false);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_9, 84);
        lv_obj_set_y(lv_obj_9, 36);
        lv_obj_set_width(lv_obj_9, 9);
        lv_obj_set_height(lv_obj_9, 9);
        lv_obj_set_style_bg_color(lv_obj_9, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_9, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_9, 0, 0);
        lv_obj_set_style_radius(lv_obj_9, 1, 0);
        lv_obj_set_clickable(lv_obj_9, false);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_10, 24);
        lv_obj_set_y(lv_obj_10, 48);
        lv_obj_set_width(lv_obj_10, 9);
        lv_obj_set_height(lv_obj_10, 9);
        lv_obj_set_style_bg_color(lv_obj_10, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_10, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_10, 0, 0);
        lv_obj_set_style_radius(lv_obj_10, 1, 0);
        lv_obj_set_clickable(lv_obj_10, false);

        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_11, 48);
        lv_obj_set_y(lv_obj_11, 48);
        lv_obj_set_width(lv_obj_11, 9);
        lv_obj_set_height(lv_obj_11, 9);
        lv_obj_set_style_bg_color(lv_obj_11, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_11, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_11, 0, 0);
        lv_obj_set_style_radius(lv_obj_11, 1, 0);
        lv_obj_set_clickable(lv_obj_11, false);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_12, 72);
        lv_obj_set_y(lv_obj_12, 48);
        lv_obj_set_width(lv_obj_12, 9);
        lv_obj_set_height(lv_obj_12, 9);
        lv_obj_set_style_bg_color(lv_obj_12, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_12, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_12, 0, 0);
        lv_obj_set_style_radius(lv_obj_12, 1, 0);
        lv_obj_set_clickable(lv_obj_12, false);

        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_13, 96);
        lv_obj_set_y(lv_obj_13, 48);
        lv_obj_set_width(lv_obj_13, 9);
        lv_obj_set_height(lv_obj_13, 9);
        lv_obj_set_style_bg_color(lv_obj_13, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_13, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_13, 0, 0);
        lv_obj_set_style_radius(lv_obj_13, 1, 0);
        lv_obj_set_clickable(lv_obj_13, false);

        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_14, 120);
        lv_obj_set_y(lv_obj_14, 48);
        lv_obj_set_width(lv_obj_14, 9);
        lv_obj_set_height(lv_obj_14, 9);
        lv_obj_set_style_bg_color(lv_obj_14, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_14, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_14, 0, 0);
        lv_obj_set_style_radius(lv_obj_14, 1, 0);
        lv_obj_set_clickable(lv_obj_14, false);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_15, 84);
        lv_obj_set_y(lv_obj_15, 60);
        lv_obj_set_width(lv_obj_15, 9);
        lv_obj_set_height(lv_obj_15, 9);
        lv_obj_set_style_bg_color(lv_obj_15, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_15, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_15, 0, 0);
        lv_obj_set_style_radius(lv_obj_15, 1, 0);
        lv_obj_set_clickable(lv_obj_15, false);

        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_16, 108);
        lv_obj_set_y(lv_obj_16, 60);
        lv_obj_set_width(lv_obj_16, 9);
        lv_obj_set_height(lv_obj_16, 9);
        lv_obj_set_style_bg_color(lv_obj_16, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_16, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_16, 0, 0);
        lv_obj_set_style_radius(lv_obj_16, 1, 0);
        lv_obj_set_clickable(lv_obj_16, false);

        lv_obj_t * lv_obj_17 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_17, 24);
        lv_obj_set_y(lv_obj_17, 72);
        lv_obj_set_width(lv_obj_17, 9);
        lv_obj_set_height(lv_obj_17, 9);
        lv_obj_set_style_bg_color(lv_obj_17, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_17, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_17, 0, 0);
        lv_obj_set_style_radius(lv_obj_17, 1, 0);
        lv_obj_set_clickable(lv_obj_17, false);

        lv_obj_t * lv_obj_18 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_18, 96);
        lv_obj_set_y(lv_obj_18, 72);
        lv_obj_set_width(lv_obj_18, 9);
        lv_obj_set_height(lv_obj_18, 9);
        lv_obj_set_style_bg_color(lv_obj_18, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_18, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_18, 0, 0);
        lv_obj_set_style_radius(lv_obj_18, 1, 0);
        lv_obj_set_clickable(lv_obj_18, false);

        lv_obj_t * lv_obj_19 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_19, 120);
        lv_obj_set_y(lv_obj_19, 72);
        lv_obj_set_width(lv_obj_19, 9);
        lv_obj_set_height(lv_obj_19, 9);
        lv_obj_set_style_bg_color(lv_obj_19, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_19, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_19, 0, 0);
        lv_obj_set_style_radius(lv_obj_19, 1, 0);
        lv_obj_set_clickable(lv_obj_19, false);

        lv_obj_t * lv_obj_20 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_20, 36);
        lv_obj_set_y(lv_obj_20, 84);
        lv_obj_set_width(lv_obj_20, 9);
        lv_obj_set_height(lv_obj_20, 9);
        lv_obj_set_style_bg_color(lv_obj_20, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_20, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_20, 0, 0);
        lv_obj_set_style_radius(lv_obj_20, 1, 0);
        lv_obj_set_clickable(lv_obj_20, false);

        lv_obj_t * lv_obj_21 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_21, 24);
        lv_obj_set_y(lv_obj_21, 96);
        lv_obj_set_width(lv_obj_21, 9);
        lv_obj_set_height(lv_obj_21, 9);
        lv_obj_set_style_bg_color(lv_obj_21, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_21, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_21, 0, 0);
        lv_obj_set_style_radius(lv_obj_21, 1, 0);
        lv_obj_set_clickable(lv_obj_21, false);

        lv_obj_t * lv_obj_22 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_22, 96);
        lv_obj_set_y(lv_obj_22, 96);
        lv_obj_set_width(lv_obj_22, 9);
        lv_obj_set_height(lv_obj_22, 9);
        lv_obj_set_style_bg_color(lv_obj_22, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_22, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_22, 0, 0);
        lv_obj_set_style_radius(lv_obj_22, 1, 0);
        lv_obj_set_clickable(lv_obj_22, false);

        lv_obj_t * lv_obj_23 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_23, 120);
        lv_obj_set_y(lv_obj_23, 96);
        lv_obj_set_width(lv_obj_23, 9);
        lv_obj_set_height(lv_obj_23, 9);
        lv_obj_set_style_bg_color(lv_obj_23, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_23, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_23, 0, 0);
        lv_obj_set_style_radius(lv_obj_23, 1, 0);
        lv_obj_set_clickable(lv_obj_23, false);

        lv_obj_t * lv_obj_24 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_24, 36);
        lv_obj_set_y(lv_obj_24, 108);
        lv_obj_set_width(lv_obj_24, 9);
        lv_obj_set_height(lv_obj_24, 9);
        lv_obj_set_style_bg_color(lv_obj_24, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_24, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_24, 0, 0);
        lv_obj_set_style_radius(lv_obj_24, 1, 0);
        lv_obj_set_clickable(lv_obj_24, false);

        lv_obj_t * lv_obj_25 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_25, 108);
        lv_obj_set_y(lv_obj_25, 108);
        lv_obj_set_width(lv_obj_25, 9);
        lv_obj_set_height(lv_obj_25, 9);
        lv_obj_set_style_bg_color(lv_obj_25, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_25, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_25, 0, 0);
        lv_obj_set_style_radius(lv_obj_25, 1, 0);
        lv_obj_set_clickable(lv_obj_25, false);

        lv_obj_t * lv_obj_26 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_26, 24);
        lv_obj_set_y(lv_obj_26, 120);
        lv_obj_set_width(lv_obj_26, 9);
        lv_obj_set_height(lv_obj_26, 9);
        lv_obj_set_style_bg_color(lv_obj_26, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_26, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_26, 0, 0);
        lv_obj_set_style_radius(lv_obj_26, 1, 0);
        lv_obj_set_clickable(lv_obj_26, false);

        lv_obj_t * lv_obj_27 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_27, 48);
        lv_obj_set_y(lv_obj_27, 120);
        lv_obj_set_width(lv_obj_27, 9);
        lv_obj_set_height(lv_obj_27, 9);
        lv_obj_set_style_bg_color(lv_obj_27, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_27, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_27, 0, 0);
        lv_obj_set_style_radius(lv_obj_27, 1, 0);
        lv_obj_set_clickable(lv_obj_27, false);

        lv_obj_t * lv_obj_28 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_28, 96);
        lv_obj_set_y(lv_obj_28, 120);
        lv_obj_set_width(lv_obj_28, 9);
        lv_obj_set_height(lv_obj_28, 9);
        lv_obj_set_style_bg_color(lv_obj_28, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_28, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_28, 0, 0);
        lv_obj_set_style_radius(lv_obj_28, 1, 0);
        lv_obj_set_clickable(lv_obj_28, false);

        lv_obj_t * lv_obj_29 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_29, 120);
        lv_obj_set_y(lv_obj_29, 120);
        lv_obj_set_width(lv_obj_29, 9);
        lv_obj_set_height(lv_obj_29, 9);
        lv_obj_set_style_bg_color(lv_obj_29, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_29, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_29, 0, 0);
        lv_obj_set_style_radius(lv_obj_29, 1, 0);
        lv_obj_set_clickable(lv_obj_29, false);

        lv_obj_t * lv_obj_30 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_30, 36);
        lv_obj_set_y(lv_obj_30, 132);
        lv_obj_set_width(lv_obj_30, 9);
        lv_obj_set_height(lv_obj_30, 9);
        lv_obj_set_style_bg_color(lv_obj_30, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_30, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_30, 0, 0);
        lv_obj_set_style_radius(lv_obj_30, 1, 0);
        lv_obj_set_clickable(lv_obj_30, false);

        lv_obj_t * lv_obj_31 = lv_obj_create(lv_obj_1);
        lv_obj_set_x(lv_obj_31, 84);
        lv_obj_set_y(lv_obj_31, 132);
        lv_obj_set_width(lv_obj_31, 9);
        lv_obj_set_height(lv_obj_31, 9);
        lv_obj_set_style_bg_color(lv_obj_31, lv_color_hex(0xB47B2B), 0);
        lv_obj_set_style_bg_opa(lv_obj_31, (255 * 50 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_31, 0, 0);
        lv_obj_set_style_radius(lv_obj_31, 1, 0);
        lv_obj_set_clickable(lv_obj_31, false);

        lv_obj_t * lv_slider_0 = lv_slider_create(lv_obj_0);
        lv_obj_set_width(lv_slider_0, lv_pct(100));
        lv_obj_set_height(lv_slider_0, lv_pct(100));
        lv_slider_set_min_value(lv_slider_0, 5);
        lv_slider_set_max_value(lv_slider_0, 100);
        lv_slider_bind_value(lv_slider_0, level);
        lv_obj_set_style_radius(lv_slider_0, 0, 0);
        lv_obj_set_style_bg_opa(lv_slider_0, 0, 0);
        lv_obj_set_style_radius(lv_slider_0, 0, LV_PART_INDICATOR);
        lv_obj_set_style_bg_opa(lv_slider_0, (255 * 92 / 100), LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(lv_slider_0, lv_color_hex(0xFBBF24), LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(lv_slider_0, lv_color_hex(0xFFFFFF), LV_PART_KNOB);
        lv_obj_set_style_radius(lv_slider_0, RADIUS_PILL, LV_PART_KNOB);
        lv_obj_set_style_pad_all(lv_slider_0, 2, LV_PART_KNOB);
        lv_obj_add_style(lv_slider_0, &kelvin_candle, LV_PART_INDICATOR);
        split_curtain_dimmer_kelvin_candle_ref = &kelvin_candle;
        lv_subject_add_observer_obj(inst->kelvin, split_curtain_dimmer_lv_slider_0_style_enabled_cb, lv_slider_0, inst);
        lv_obj_add_style(lv_slider_0, &kelvin_warm, LV_PART_INDICATOR);
        lv_obj_add_style(lv_slider_0, &kelvin_day, LV_PART_INDICATOR);
        split_curtain_dimmer_kelvin_day_ref = &kelvin_day;
        lv_subject_add_observer_obj(inst->kelvin, split_curtain_dimmer_lv_slider_0_style_enabled_cb_2, lv_slider_0, inst);
        lv_obj_add_style(lv_slider_0, &kelvin_crisp, LV_PART_INDICATOR);
        split_curtain_dimmer_kelvin_crisp_ref = &kelvin_crisp;
        lv_subject_add_observer_obj(inst->kelvin, split_curtain_dimmer_lv_slider_0_style_enabled_cb_3, lv_slider_0, inst);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, split_curtain_dimmer_delete_cb, LV_EVENT_DELETE, inst);
    else split_curtain_dimmer_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void split_curtain_dimmer_set_kelvin(lv_obj_t * obj, split_curtain_dimmer_kelvin_t kelvin)
{
    split_curtain_dimmer_t * inst = split_curtain_dimmer_get_instance(obj);
    if(inst) lv_subject_set_int(inst->kelvin, kelvin);
}

split_curtain_dimmer_kelvin_t split_curtain_dimmer_get_kelvin(lv_obj_t * obj)
{
    split_curtain_dimmer_t * inst = split_curtain_dimmer_get_instance(obj);
    return inst ? (split_curtain_dimmer_kelvin_t)lv_subject_get_int(inst->kelvin) : (split_curtain_dimmer_kelvin_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void split_curtain_dimmer_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static split_curtain_dimmer_t * split_curtain_dimmer_get_instance(lv_obj_t * obj)
{
    split_curtain_dimmer_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, split_curtain_dimmer_get_instance_event, &inst);
    }
    return inst;
}

static void split_curtain_dimmer_destroy_instance(split_curtain_dimmer_t * inst)
{
    lv_subject_delete(inst->kelvin);
    lv_free(inst);
}

static void split_curtain_dimmer_delete_cb(lv_event_t * e)
{
    split_curtain_dimmer_destroy_instance(lv_event_get_user_data(e));
}

static void split_curtain_dimmer_lv_slider_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    split_curtain_dimmer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, split_curtain_dimmer_kelvin_candle_ref, LV_PART_INDICATOR, lv_subject_get_int(inst->kelvin) == SPLIT_CURTAIN_DIMMER_KELVIN_CANDLE);
}

static void split_curtain_dimmer_lv_slider_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    split_curtain_dimmer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, split_curtain_dimmer_kelvin_day_ref, LV_PART_INDICATOR, lv_subject_get_int(inst->kelvin) == SPLIT_CURTAIN_DIMMER_KELVIN_DAY);
}

static void split_curtain_dimmer_lv_slider_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    split_curtain_dimmer_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, split_curtain_dimmer_kelvin_crisp_ref, LV_PART_INDICATOR, lv_subject_get_int(inst->kelvin) == SPLIT_CURTAIN_DIMMER_KELVIN_CRISP);
}

