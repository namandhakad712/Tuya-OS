/**
 * @file editorial_stat_card_gen.h
 */

#ifndef LVGL_PRO_EDITORIAL_STAT_CARD_GEN_H
#define LVGL_PRO_EDITORIAL_STAT_CARD_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * editorial_stat_card_create(lv_obj_t * parent, const char * kicker, const char * value_text, const char * footer, const char * accent);
/**
 * Set the `value_text` property of a editorial_stat_card, and notify everything bound to it.
 * @param obj       pointer to a editorial_stat_card, or to any widget inside one
 * @param value_text  the new value. It is copied, so it need not stay alive
 */
void editorial_stat_card_set_value_text(lv_obj_t * obj, const char * value_text);

/**
 * Get the current `value_text` property of a editorial_stat_card.
 * @param obj       pointer to a editorial_stat_card, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a editorial_stat_card
 */
const char * editorial_stat_card_get_value_text(lv_obj_t * obj);

/**
 * Set the `footer` property of a editorial_stat_card, and notify everything bound to it.
 * @param obj       pointer to a editorial_stat_card, or to any widget inside one
 * @param footer  the new value. It is copied, so it need not stay alive
 */
void editorial_stat_card_set_footer(lv_obj_t * obj, const char * footer);

/**
 * Get the current `footer` property of a editorial_stat_card.
 * @param obj       pointer to a editorial_stat_card, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a editorial_stat_card
 */
const char * editorial_stat_card_get_footer(lv_obj_t * obj);

/**
 * Set the `accent` property of a editorial_stat_card, and notify everything bound to it.
 * @param obj       pointer to a editorial_stat_card, or to any widget inside one
 * @param accent  the new value. It is copied, so it need not stay alive
 */
void editorial_stat_card_set_accent(lv_obj_t * obj, const char * accent);

/**
 * Get the current `accent` property of a editorial_stat_card.
 * @param obj       pointer to a editorial_stat_card, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a editorial_stat_card
 */
const char * editorial_stat_card_get_accent(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_EDITORIAL_STAT_CARD_GEN_H*/