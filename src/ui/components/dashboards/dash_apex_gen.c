/**
 * @file dash_apex_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "dash_apex_gen.h"
#include "../../ui.h"

/*********************
 *      DEFINES
 *********************/

#define FORMAT ("%0.f")


/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * dash_apex_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t apex_hero_xl;
    static lv_style_t apex_hero;
    static lv_style_t apex_kw;
    static lv_style_t apex_kw_unit;
    static lv_style_t apex_unit;
    static lv_style_t apex_cap;
    static lv_style_t apex_val;
    static lv_style_t apex_blk_off;
    static lv_style_t apex_blk_g;
    static lv_style_t apex_blk_a;
    static lv_style_t apex_blk_r;
    static lv_style_t apex_blk_c;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&apex_hero_xl);
        lv_style_init(&apex_hero);
        lv_style_init(&apex_kw);
        lv_style_init(&apex_kw_unit);
        lv_style_init(&apex_unit);
        lv_style_init(&apex_cap);
        lv_style_init(&apex_val);
        lv_style_init(&apex_blk_off);
        lv_style_init(&apex_blk_g);
        lv_style_init(&apex_blk_a);
        lv_style_init(&apex_blk_r);
        lv_style_init(&apex_blk_c);

        lv_style_set_text_color(&apex_hero_xl, FG_MAIN);
        lv_style_set_text_font(&apex_hero_xl, hero_exo_xl);
        lv_style_set_pad_right(&apex_hero_xl, 14);
        lv_style_set_text_color(&apex_hero, FG_MAIN);
        lv_style_set_text_font(&apex_hero, hero_exo);
        lv_style_set_pad_right(&apex_hero, 14);
        lv_style_set_text_color(&apex_kw, FG_MAIN);
        lv_style_set_text_font(&apex_kw, exo2_black_30);
        lv_style_set_pad_right(&apex_kw, 8);
        lv_style_set_text_color(&apex_kw_unit, FG_DIMMED);
        lv_style_set_text_font(&apex_kw_unit, exo2_bold_16);
        lv_style_set_text_letter_space(&apex_kw_unit, 1);
        lv_style_set_pad_bottom(&apex_kw_unit, 3);
        lv_style_set_text_color(&apex_unit, FG_DIMMED);
        lv_style_set_text_font(&apex_unit, exo2_bold_18);
        lv_style_set_text_letter_space(&apex_unit, 1);
        lv_style_set_text_color(&apex_cap, FG_SOFT);
        lv_style_set_text_font(&apex_cap, exo2_bold_13);
        lv_style_set_text_letter_space(&apex_cap, 1);
        lv_style_set_text_color(&apex_val, FG_MAIN);
        lv_style_set_text_font(&apex_val, exo2_black_28);
        lv_style_set_pad_right(&apex_val, 6);
        lv_style_set_bg_color(&apex_blk_off, BG_CONTENT);
        lv_style_set_bg_opa(&apex_blk_off, 255);
        lv_style_set_border_width(&apex_blk_off, 0);
        lv_style_set_radius(&apex_blk_off, 0);
        lv_style_set_bg_color(&apex_blk_g, POWER_LOW);
        lv_style_set_bg_opa(&apex_blk_g, 255);
        lv_style_set_border_width(&apex_blk_g, 0);
        lv_style_set_radius(&apex_blk_g, 0);
        lv_style_set_bg_color(&apex_blk_a, POWER_MID);
        lv_style_set_bg_opa(&apex_blk_a, 255);
        lv_style_set_border_width(&apex_blk_a, 0);
        lv_style_set_radius(&apex_blk_a, 0);
        lv_style_set_bg_color(&apex_blk_r, POWER_HIGH);
        lv_style_set_bg_opa(&apex_blk_r, 255);
        lv_style_set_border_width(&apex_blk_r, 0);
        lv_style_set_radius(&apex_blk_r, 0);
        lv_style_set_bg_color(&apex_blk_c, REGEN);
        lv_style_set_bg_opa(&apex_blk_c, 255);
        lv_style_set_border_width(&apex_blk_c, 0);
        lv_style_set_radius(&apex_blk_c, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "dash_apex_#");
        lv_obj_set_width(lv_obj_0, 480);
        lv_obj_set_height(lv_obj_0, 480);
        lv_obj_set_flag(lv_obj_0, LV_OBJ_FLAG_SCROLLABLE, false);

        lv_obj_add_style(lv_obj_0, &bare, 0);
        lv_obj_add_style(lv_obj_0, &page, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 480);
        lv_obj_set_height(lv_obj_1, 44);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_obj_1, 38);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_1, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_END, 0);
        lv_obj_add_style(lv_obj_1, &bare, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_bind_text(lv_label_0, &esc_power_kw, "%+.1f");
        lv_obj_add_style(lv_label_0, &apex_kw, 0);
        lv_obj_bind_style(lv_label_0, &txt_warm, 0, &esc_power_state, 1);
        lv_obj_bind_style(lv_label_0, &txt_hot, 0, &esc_power_state, 2);
        lv_obj_bind_style(lv_label_0, &tc_regen, 0, &esc_power_state, -1);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "KW");
        lv_obj_add_style(lv_label_1, &apex_kw_unit, 0);
        lv_obj_bind_flag_if_eq(lv_label_1, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "KW REGEN");
        lv_obj_add_style(lv_label_2, &apex_kw_unit, 0);
        lv_obj_add_style(lv_label_2, &tc_regen, 0);
        lv_obj_bind_flag_if_not_eq(lv_label_2, &esc_power_state, LV_OBJ_FLAG_HIDDEN, -1);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 24);
        lv_obj_set_height(lv_obj_2, 16);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_2, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_2, 93);
        lv_obj_set_y(lv_obj_2, 92);
        lv_obj_add_style(lv_obj_2, &apex_blk_off, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 24);
        lv_obj_set_height(lv_obj_3, 16);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_3, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_3, 123);
        lv_obj_set_y(lv_obj_3, 92);
        lv_obj_add_style(lv_obj_3, &apex_blk_off, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_4, 24);
        lv_obj_set_height(lv_obj_4, 16);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_4, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_4, 153);
        lv_obj_set_y(lv_obj_4, 92);
        lv_obj_add_style(lv_obj_4, &apex_blk_off, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_5, 24);
        lv_obj_set_height(lv_obj_5, 16);
        lv_obj_set_flag(lv_obj_5, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_5, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_5, 183);
        lv_obj_set_y(lv_obj_5, 92);
        lv_obj_add_style(lv_obj_5, &apex_blk_off, 0);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_6, 24);
        lv_obj_set_height(lv_obj_6, 16);
        lv_obj_set_flag(lv_obj_6, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_6, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_6, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_6, 213);
        lv_obj_set_y(lv_obj_6, 92);
        lv_obj_add_style(lv_obj_6, &apex_blk_off, 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_7, 24);
        lv_obj_set_height(lv_obj_7, 16);
        lv_obj_set_flag(lv_obj_7, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_7, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_7, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_7, 243);
        lv_obj_set_y(lv_obj_7, 92);
        lv_obj_add_style(lv_obj_7, &apex_blk_off, 0);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_8, 24);
        lv_obj_set_height(lv_obj_8, 16);
        lv_obj_set_flag(lv_obj_8, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_8, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_8, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_8, 273);
        lv_obj_set_y(lv_obj_8, 92);
        lv_obj_add_style(lv_obj_8, &apex_blk_off, 0);

        lv_obj_t * lv_obj_9 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_9, 24);
        lv_obj_set_height(lv_obj_9, 16);
        lv_obj_set_flag(lv_obj_9, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_9, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_9, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_9, 303);
        lv_obj_set_y(lv_obj_9, 92);
        lv_obj_add_style(lv_obj_9, &apex_blk_off, 0);

        lv_obj_t * lv_obj_10 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_10, 24);
        lv_obj_set_height(lv_obj_10, 16);
        lv_obj_set_flag(lv_obj_10, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_10, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_10, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_10, 333);
        lv_obj_set_y(lv_obj_10, 92);
        lv_obj_add_style(lv_obj_10, &apex_blk_off, 0);

        lv_obj_t * lv_obj_11 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_11, 24);
        lv_obj_set_height(lv_obj_11, 16);
        lv_obj_set_flag(lv_obj_11, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_11, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_11, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_11, 363);
        lv_obj_set_y(lv_obj_11, 92);
        lv_obj_add_style(lv_obj_11, &apex_blk_off, 0);

        lv_obj_t * lv_obj_12 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_12, 24);
        lv_obj_set_height(lv_obj_12, 16);
        lv_obj_set_flag(lv_obj_12, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_12, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_12, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_12, 93);
        lv_obj_set_y(lv_obj_12, 92);
        lv_obj_add_style(lv_obj_12, &apex_blk_g, 0);
        lv_obj_bind_flag_if_lt(lv_obj_12, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_obj_13 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_13, 24);
        lv_obj_set_height(lv_obj_13, 16);
        lv_obj_set_flag(lv_obj_13, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_13, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_13, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_13, 123);
        lv_obj_set_y(lv_obj_13, 92);
        lv_obj_add_style(lv_obj_13, &apex_blk_g, 0);
        lv_obj_bind_flag_if_lt(lv_obj_13, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 15);

        lv_obj_t * lv_obj_14 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_14, 24);
        lv_obj_set_height(lv_obj_14, 16);
        lv_obj_set_flag(lv_obj_14, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_14, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_14, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_14, 153);
        lv_obj_set_y(lv_obj_14, 92);
        lv_obj_add_style(lv_obj_14, &apex_blk_g, 0);
        lv_obj_bind_flag_if_lt(lv_obj_14, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 25);

        lv_obj_t * lv_obj_15 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_15, 24);
        lv_obj_set_height(lv_obj_15, 16);
        lv_obj_set_flag(lv_obj_15, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_15, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_15, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_15, 183);
        lv_obj_set_y(lv_obj_15, 92);
        lv_obj_add_style(lv_obj_15, &apex_blk_g, 0);
        lv_obj_bind_flag_if_lt(lv_obj_15, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 35);

        lv_obj_t * lv_obj_16 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_16, 24);
        lv_obj_set_height(lv_obj_16, 16);
        lv_obj_set_flag(lv_obj_16, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_16, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_16, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_16, 213);
        lv_obj_set_y(lv_obj_16, 92);
        lv_obj_add_style(lv_obj_16, &apex_blk_g, 0);
        lv_obj_bind_flag_if_lt(lv_obj_16, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 45);

        lv_obj_t * lv_obj_17 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_17, 24);
        lv_obj_set_height(lv_obj_17, 16);
        lv_obj_set_flag(lv_obj_17, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_17, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_17, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_17, 243);
        lv_obj_set_y(lv_obj_17, 92);
        lv_obj_add_style(lv_obj_17, &apex_blk_a, 0);
        lv_obj_bind_flag_if_lt(lv_obj_17, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 55);

        lv_obj_t * lv_obj_18 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_18, 24);
        lv_obj_set_height(lv_obj_18, 16);
        lv_obj_set_flag(lv_obj_18, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_18, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_18, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_18, 273);
        lv_obj_set_y(lv_obj_18, 92);
        lv_obj_add_style(lv_obj_18, &apex_blk_a, 0);
        lv_obj_bind_flag_if_lt(lv_obj_18, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 65);

        lv_obj_t * lv_obj_19 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_19, 24);
        lv_obj_set_height(lv_obj_19, 16);
        lv_obj_set_flag(lv_obj_19, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_19, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_19, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_19, 303);
        lv_obj_set_y(lv_obj_19, 92);
        lv_obj_add_style(lv_obj_19, &apex_blk_a, 0);
        lv_obj_bind_flag_if_lt(lv_obj_19, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 75);

        lv_obj_t * lv_obj_20 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_20, 24);
        lv_obj_set_height(lv_obj_20, 16);
        lv_obj_set_flag(lv_obj_20, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_20, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_20, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_20, 333);
        lv_obj_set_y(lv_obj_20, 92);
        lv_obj_add_style(lv_obj_20, &apex_blk_r, 0);
        lv_obj_bind_flag_if_lt(lv_obj_20, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 85);

        lv_obj_t * lv_obj_21 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_21, 24);
        lv_obj_set_height(lv_obj_21, 16);
        lv_obj_set_flag(lv_obj_21, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_21, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_21, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_21, 363);
        lv_obj_set_y(lv_obj_21, 92);
        lv_obj_add_style(lv_obj_21, &apex_blk_r, 0);
        lv_obj_bind_flag_if_lt(lv_obj_21, &esc_power_percent, LV_OBJ_FLAG_HIDDEN, 95);

        lv_obj_t * lv_obj_22 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_22, 24);
        lv_obj_set_height(lv_obj_22, 16);
        lv_obj_set_flag(lv_obj_22, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_22, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_22, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_22, 93);
        lv_obj_set_y(lv_obj_22, 92);
        lv_obj_add_style(lv_obj_22, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_22, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 95);

        lv_obj_t * lv_obj_23 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_23, 24);
        lv_obj_set_height(lv_obj_23, 16);
        lv_obj_set_flag(lv_obj_23, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_23, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_23, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_23, 123);
        lv_obj_set_y(lv_obj_23, 92);
        lv_obj_add_style(lv_obj_23, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_23, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 85);

        lv_obj_t * lv_obj_24 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_24, 24);
        lv_obj_set_height(lv_obj_24, 16);
        lv_obj_set_flag(lv_obj_24, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_24, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_24, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_24, 153);
        lv_obj_set_y(lv_obj_24, 92);
        lv_obj_add_style(lv_obj_24, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_24, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 75);

        lv_obj_t * lv_obj_25 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_25, 24);
        lv_obj_set_height(lv_obj_25, 16);
        lv_obj_set_flag(lv_obj_25, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_25, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_25, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_25, 183);
        lv_obj_set_y(lv_obj_25, 92);
        lv_obj_add_style(lv_obj_25, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_25, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 65);

        lv_obj_t * lv_obj_26 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_26, 24);
        lv_obj_set_height(lv_obj_26, 16);
        lv_obj_set_flag(lv_obj_26, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_26, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_26, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_26, 213);
        lv_obj_set_y(lv_obj_26, 92);
        lv_obj_add_style(lv_obj_26, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_26, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 55);

        lv_obj_t * lv_obj_27 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_27, 24);
        lv_obj_set_height(lv_obj_27, 16);
        lv_obj_set_flag(lv_obj_27, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_27, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_27, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_27, 243);
        lv_obj_set_y(lv_obj_27, 92);
        lv_obj_add_style(lv_obj_27, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_27, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 45);

        lv_obj_t * lv_obj_28 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_28, 24);
        lv_obj_set_height(lv_obj_28, 16);
        lv_obj_set_flag(lv_obj_28, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_28, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_28, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_28, 273);
        lv_obj_set_y(lv_obj_28, 92);
        lv_obj_add_style(lv_obj_28, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_28, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 35);

        lv_obj_t * lv_obj_29 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_29, 24);
        lv_obj_set_height(lv_obj_29, 16);
        lv_obj_set_flag(lv_obj_29, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_29, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_29, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_29, 303);
        lv_obj_set_y(lv_obj_29, 92);
        lv_obj_add_style(lv_obj_29, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_29, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 25);

        lv_obj_t * lv_obj_30 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_30, 24);
        lv_obj_set_height(lv_obj_30, 16);
        lv_obj_set_flag(lv_obj_30, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_30, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_30, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_30, 333);
        lv_obj_set_y(lv_obj_30, 92);
        lv_obj_add_style(lv_obj_30, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_30, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 15);

        lv_obj_t * lv_obj_31 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_31, 24);
        lv_obj_set_height(lv_obj_31, 16);
        lv_obj_set_flag(lv_obj_31, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_31, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_set_align(lv_obj_31, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_31, 363);
        lv_obj_set_y(lv_obj_31, 92);
        lv_obj_add_style(lv_obj_31, &apex_blk_c, 0);
        lv_obj_bind_flag_if_lt(lv_obj_31, &esc_regen_percent, LV_OBJ_FLAG_HIDDEN, 5);

        lv_obj_t * lv_obj_32 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_32, 480);
        lv_obj_set_height(lv_obj_32, 340);
        lv_obj_set_align(lv_obj_32, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_obj_32, 40);
        lv_obj_set_flag(lv_obj_32, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_32, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_32, &bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_32, &ui_speed_unit, LV_OBJ_FLAG_HIDDEN, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_32);
        lv_label_bind_text(lv_label_3, &speed_ms, FORMAT);
        lv_obj_set_align(lv_label_3, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_3, 89);
        lv_obj_set_width(lv_label_3, 440);
        lv_obj_set_style_text_align(lv_label_3, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_3, &apex_hero_xl, 0);
        lv_obj_bind_flag_if_eq(lv_label_3, &speed_wide_ms, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_32);
        lv_label_bind_text(lv_label_4, &speed_ms, FORMAT);
        lv_obj_set_align(lv_label_4, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_4, 112);
        lv_obj_set_width(lv_label_4, 440);
        lv_obj_set_style_text_align(lv_label_4, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_4, &apex_hero, 0);
        lv_obj_bind_flag_if_eq(lv_label_4, &speed_wide_ms, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_obj_33 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_33, 480);
        lv_obj_set_height(lv_obj_33, 340);
        lv_obj_set_align(lv_obj_33, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_obj_33, 40);
        lv_obj_set_flag(lv_obj_33, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_33, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_33, &bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_33, &ui_speed_unit, LV_OBJ_FLAG_HIDDEN, 1);
        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_33);
        lv_label_bind_text(lv_label_5, &speed_kmh, FORMAT);
        lv_obj_set_align(lv_label_5, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_5, 89);
        lv_obj_set_width(lv_label_5, 440);
        lv_obj_set_style_text_align(lv_label_5, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_5, &apex_hero_xl, 0);
        lv_obj_bind_flag_if_eq(lv_label_5, &speed_wide_kmh, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_33);
        lv_label_bind_text(lv_label_6, &speed_kmh, FORMAT);
        lv_obj_set_align(lv_label_6, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_6, 112);
        lv_obj_set_width(lv_label_6, 440);
        lv_obj_set_style_text_align(lv_label_6, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_6, &apex_hero, 0);
        lv_obj_bind_flag_if_eq(lv_label_6, &speed_wide_kmh, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_obj_34 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_34, 480);
        lv_obj_set_height(lv_obj_34, 340);
        lv_obj_set_align(lv_obj_34, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_obj_34, 40);
        lv_obj_set_flag(lv_obj_34, LV_OBJ_FLAG_SCROLLABLE, false);
        lv_obj_set_flag(lv_obj_34, LV_OBJ_FLAG_CLICKABLE, false);
        lv_obj_add_style(lv_obj_34, &bare, 0);
        lv_obj_bind_flag_if_not_eq(lv_obj_34, &ui_speed_unit, LV_OBJ_FLAG_HIDDEN, 2);
        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_34);
        lv_label_bind_text(lv_label_7, &speed_mph, FORMAT);
        lv_obj_set_align(lv_label_7, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_7, 89);
        lv_obj_set_width(lv_label_7, 440);
        lv_obj_set_style_text_align(lv_label_7, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_7, &apex_hero_xl, 0);
        lv_obj_bind_flag_if_eq(lv_label_7, &speed_wide_mph, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_34);
        lv_label_bind_text(lv_label_8, &speed_mph, FORMAT);
        lv_obj_set_align(lv_label_8, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_label_8, 112);
        lv_obj_set_width(lv_label_8, 440);
        lv_obj_set_style_text_align(lv_label_8, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_style(lv_label_8, &apex_hero, 0);
        lv_obj_bind_flag_if_eq(lv_label_8, &speed_wide_mph, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_obj_35 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_35, 200);
        lv_obj_set_height(lv_obj_35, 2);
        lv_obj_set_align(lv_obj_35, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_35, 100);
        lv_obj_set_y(lv_obj_35, 348);
        lv_obj_add_style(lv_obj_35, &accent_bar, 0);

        lv_obj_t * speed_unit_label_0 = speed_unit_label_create(lv_obj_0);
        lv_obj_set_align(speed_unit_label_0, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(speed_unit_label_0, -100);
        lv_obj_set_y(speed_unit_label_0, 339);
        lv_obj_add_style(speed_unit_label_0, &apex_unit, 0);

        lv_obj_t * lv_obj_36 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_36, 4);
        lv_obj_set_height(lv_obj_36, 46);
        lv_obj_set_align(lv_obj_36, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_36, 112);
        lv_obj_set_y(lv_obj_36, 374);
        lv_obj_add_style(lv_obj_36, &accent_bar, 0);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_9, "MOT");
        lv_obj_set_align(lv_label_9, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_9, 124);
        lv_obj_set_y(lv_label_9, 376);
        lv_obj_add_style(lv_label_9, &apex_cap, 0);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_10, &temp_motor, "%d°");
        lv_obj_set_align(lv_label_10, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_10, 124);
        lv_obj_set_y(lv_label_10, 390);
        lv_obj_set_width(lv_label_10, 84);
        lv_obj_set_style_text_align(lv_label_10, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_add_style(lv_label_10, &apex_val, 0);
        lv_obj_bind_style(lv_label_10, &txt_warm, 0, &temp_motor_state, 1);
        lv_obj_bind_style(lv_label_10, &txt_hot, 0, &temp_motor_state, 2);

        lv_obj_t * lv_obj_37 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_37, 4);
        lv_obj_set_height(lv_obj_37, 46);
        lv_obj_set_align(lv_obj_37, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_37, 208);
        lv_obj_set_y(lv_obj_37, 374);
        lv_obj_add_style(lv_obj_37, &accent_bar, 0);

        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_11, "BAT");
        lv_obj_set_align(lv_label_11, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_11, 220);
        lv_obj_set_y(lv_label_11, 376);
        lv_obj_add_style(lv_label_11, &apex_cap, 0);

        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_12, &bat_soc_percent, "%d%%");
        lv_obj_set_align(lv_label_12, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_12, 220);
        lv_obj_set_y(lv_label_12, 390);
        lv_obj_set_width(lv_label_12, 84);
        lv_obj_set_style_text_align(lv_label_12, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_add_style(lv_label_12, &apex_val, 0);
        lv_obj_bind_style(lv_label_12, &txt_warm, 0, &bat_soc_state, 1);
        lv_obj_bind_style(lv_label_12, &txt_hot, 0, &bat_soc_state, 0);

        lv_obj_t * lv_obj_38 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_38, 4);
        lv_obj_set_height(lv_obj_38, 46);
        lv_obj_set_align(lv_obj_38, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_38, 304);
        lv_obj_set_y(lv_obj_38, 374);
        lv_obj_add_style(lv_obj_38, &accent_bar, 0);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_13, "ESC");
        lv_obj_set_align(lv_label_13, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_13, 316);
        lv_obj_set_y(lv_label_13, 376);
        lv_obj_add_style(lv_label_13, &apex_cap, 0);

        lv_obj_t * lv_label_14 = lv_label_create(lv_obj_0);
        lv_label_bind_text(lv_label_14, &temp_fet, "%d°");
        lv_obj_set_align(lv_label_14, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_14, 316);
        lv_obj_set_y(lv_label_14, 390);
        lv_obj_set_width(lv_label_14, 84);
        lv_obj_set_style_text_align(lv_label_14, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_add_style(lv_label_14, &apex_val, 0);
        lv_obj_bind_style(lv_label_14, &txt_warm, 0, &temp_fet_state, 1);
        lv_obj_bind_style(lv_label_14, &txt_hot, 0, &temp_fet_state, 2);

        lv_obj_t * thermal_alert_0 = thermal_alert_create(lv_obj_0);
        lv_obj_set_align(thermal_alert_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(thermal_alert_0, 372);
        lv_obj_set_width(thermal_alert_0, 296);

        lv_obj_t * fault_banner_0 = fault_banner_create(lv_obj_0);
        lv_obj_set_align(fault_banner_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(fault_banner_0, 376);
        lv_obj_set_width(fault_banner_0, 296);
        lv_obj_set_height(fault_banner_0, 50);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

