/**
 * @file ui_gen.h
 */

#ifndef LVGL_PRO_UI_GEN_H
#define LVGL_PRO_UI_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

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



/* Prototypes for target functions, needed by responsive const definitions */

void ui_set_target(uint32_t target);
uint32_t ui_get_target(void);
bool ui_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define UI_TARGET_UNDEFINED  (0 << 1)
#define UI_TARGET_MAIN       (1 << 1)
#define UI_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef UI_COMPILE_TARGET
#define UI_COMPILE_TARGET UI_TARGET_ALL
#endif

#define UI_CHECK_COMPILE_TARGET(target) (UI_COMPILE_TARGET & (target) ? 1 : 0)

#define FG_MAIN (lv_color_hex3(0xfff))
#define FG_DIMMED (lv_color_hex(0xc9c9c9))
#define FG_MUTED (lv_color_hex(0x6a6a6a))
#define FG_SOFT (lv_color_hex(0x9a9a9a))
#define LINE (lv_color_hex(0x333333))
#define BG_MAIN (lv_color_hex3(0x000))
#define BG_CONTENT (lv_color_hex3(0x222))
#define BG_ACCENT (lv_color_hex(0xb70202))
#define POWER_LOW (lv_color_hex(0x009a00))
#define POWER_MID (lv_color_hex(0xd39111))
#define POWER_HIGH (lv_color_hex(0xd02626))
#define REGEN (lv_color_hex(0x19c3d6))
#define WARN (lv_color_hex(0xd39111))
#define HOT (lv_color_hex(0xd02626))
#define ALERT (lv_color_hex(0xffb000))


#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t ui_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

extern lv_obj_t * dashboards;
extern lv_obj_t * settings_screen;
extern lv_obj_t * stats;

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t bare;
extern lv_style_t page;
extern lv_style_t txt_value;
extern lv_style_t txt_label;
extern lv_style_t txt_muted;
extern lv_style_t txt_warm;
extern lv_style_t txt_hot;
extern lv_style_t accent_bar;
extern lv_style_t gauge_arc_main;
extern lv_style_t gauge_arc_track;
extern lv_style_t gauge_arc_indicator;
extern lv_style_t gauge_arc_knob;
extern lv_style_t arc_power_low;
extern lv_style_t arc_power_mid;
extern lv_style_t arc_power_high;
extern lv_style_t arc_regen;
extern lv_style_t gauge_bar_main;
extern lv_style_t gauge_bar_indicator;
extern lv_style_t bar_warm;
extern lv_style_t bar_hot;
extern lv_style_t bar_ok;
extern lv_style_t bar_power_mid;
extern lv_style_t bar_power_high;
extern lv_style_t bar_regen;
extern lv_style_t tc_muted;
extern lv_style_t tc_main;
extern lv_style_t bg_white;
extern lv_style_t txt_mono_key;
extern lv_style_t txt_mono_val;
extern lv_style_t txt_jp;
extern lv_style_t txt_stamp;
extern lv_style_t tc_regen;
extern lv_style_t tc_accent;
extern lv_style_t alert_band;
extern lv_style_t alert_band_cut;
extern lv_style_t alert_ring;
extern lv_style_t alert_ring_cut;
extern lv_style_t txt_mono_sm;
extern lv_style_t txt_mono_dim;
extern lv_style_t rule;
extern lv_style_t set_bare;
extern lv_style_t set_rule;
extern lv_style_t set_title;
extern lv_style_t set_label;
extern lv_style_t set_caption;
extern lv_style_t set_value;
extern lv_style_t set_status;
extern lv_style_t set_hint;
extern lv_style_t set_btn;
extern lv_style_t set_btn_pressed;
extern lv_style_t set_head;
extern lv_style_t set_row_pressed;
extern lv_style_t set_seg;
extern lv_style_t set_seg_on;
extern lv_style_t set_switch;
extern lv_style_t set_switch_on;
extern lv_style_t set_marker;
extern lv_style_t set_knob;

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * manrope_l40;
extern lv_font_t * manrope_r28;
extern lv_font_t * manrope_r24;
extern lv_font_t * manrope_r20;
extern lv_font_t * manrope_r18;
extern lv_font_t * manrope_sb24;
extern lv_font_t * crixus_italic_md;
extern lv_font_t * crixus_italic_lg;
extern lv_font_t * crixus_italic_xxl;
extern lv_font_t * crixus_italic_3xl;
extern lv_font_t * chakra_bi_xl;
extern lv_font_t * chakra_bi_lg;
extern lv_font_t * chakra_sb_md;
extern lv_font_t * michroma_lg;
extern lv_font_t * michroma_md;
extern lv_font_t * mono_xl;
extern lv_font_t * mono_lg;
extern lv_font_t * mono_md;
extern lv_font_t * exo2_black_30;
extern lv_font_t * exo2_black_28;
extern lv_font_t * exo2_bold_18;
extern lv_font_t * exo2_bold_16;
extern lv_font_t * exo2_bold_13;
extern lv_font_t * mono_sm;
extern lv_font_t * jp_md;
extern lv_font_t * jp_lg;
extern lv_font_t * hero_crixus;
extern lv_font_t * hero_chakra;
extern lv_font_t * hero_michroma;
extern lv_font_t * hero_mono;
extern lv_font_t * hero_exo_xl;
extern lv_font_t * hero_exo;
extern lv_font_t * stamp_md;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * yaiba_logo;
extern const void * yaiba_logo_black;
extern const void * hazard_stripe;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t bat_voltage;
extern lv_subject_t bat_cells;
extern lv_subject_t bat_cell_voltage_min;
extern lv_subject_t bat_cell_voltage_max;
extern lv_subject_t bat_cell_voltage_diff;
extern lv_subject_t bat_soc_percent;
extern lv_subject_t bat_soc_state;
extern lv_subject_t bms_present;
extern lv_subject_t bms_min_state;
extern lv_subject_t bms_delta_state;
extern lv_subject_t bms_bal_state;
extern lv_subject_t bms_t_pack;
extern lv_subject_t bms_t_amps;
extern lv_subject_t bms_t_soc;
extern lv_subject_t bms_t_soh;
extern lv_subject_t bms_t_min;
extern lv_subject_t bms_t_max;
extern lv_subject_t bms_t_delta;
extern lv_subject_t bms_t_hot;
extern lv_subject_t bms_t_bal;
extern lv_subject_t bms_t_cells;
extern lv_subject_t bms_t_range;
extern lv_subject_t bms_t_temps;
extern lv_subject_t bms_t_status;
extern lv_subject_t speed_ms;
extern lv_subject_t speed_kmh;
extern lv_subject_t speed_mph;
extern lv_subject_t speed_percent;
extern lv_subject_t speed_wide_ms;
extern lv_subject_t speed_wide_kmh;
extern lv_subject_t speed_wide_mph;
extern lv_subject_t esc_power_watt;
extern lv_subject_t esc_power_kw;
extern lv_subject_t esc_power_percent;
extern lv_subject_t esc_regen_percent;
extern lv_subject_t esc_power_state;
extern lv_subject_t esc_duty_percent;
extern lv_subject_t esc_duty_state;
extern lv_subject_t esc_fault;
extern lv_subject_t temp_motor;
extern lv_subject_t temp_fet;
extern lv_subject_t temp_motor_percent;
extern lv_subject_t temp_fet_percent;
extern lv_subject_t temp_motor_state;
extern lv_subject_t temp_fet_state;
extern lv_subject_t temp_motor_power_percent;
extern lv_subject_t temp_fet_power_percent;
extern lv_subject_t thermal_state;
extern lv_subject_t thermal_power_percent;
extern lv_subject_t thermal_source;
extern lv_subject_t temp_limits_vesc;
extern lv_subject_t trip_km;
extern lv_subject_t trip_wh;
extern lv_subject_t trip_wh_regen;
extern lv_subject_t trip_wh_km;
extern lv_subject_t esc_motor_a;
extern lv_subject_t esc_battery_a;
extern lv_subject_t ses_time;
extern lv_subject_t ses_avg_kmh;
extern lv_subject_t ses_top_kmh;
extern lv_subject_t ses_peak_kw;
extern lv_subject_t ses_regen_kw;
extern lv_subject_t ses_max_motor;
extern lv_subject_t ses_max_fet;
extern lv_subject_t ses_min_volt;
extern lv_subject_t vesc_uptime;
extern lv_subject_t vesc_km;
extern lv_subject_t vesc_wh;
extern lv_subject_t vesc_wh_regen;
extern lv_subject_t vesc_wh_km;
extern lv_subject_t link_state;
extern lv_subject_t veh_moving;
extern lv_subject_t periph_headlight;
extern lv_subject_t periph_taillight;
extern lv_subject_t periph_breaklight;
extern lv_subject_t periph_turnsignal;
extern lv_subject_t periph_lights_enabled;
extern lv_subject_t periph_breaklight_enabled;
extern lv_subject_t ui_speed_unit;
extern lv_subject_t ui_page;
extern lv_subject_t ui_stats_page;
extern lv_subject_t ui_set_page;
extern lv_subject_t ui_set_look;
extern lv_subject_t set_speed_scale;
extern lv_subject_t set_power_scale;
extern lv_subject_t set_regen_scale;
extern lv_subject_t set_motor_warn;
extern lv_subject_t set_motor_max;
extern lv_subject_t set_fet_warn;
extern lv_subject_t set_fet_max;
extern lv_subject_t set_vesc_can_id;
extern lv_subject_t set_prof0_motor;
extern lv_subject_t set_prof0_brake;
extern lv_subject_t set_prof1_motor;
extern lv_subject_t set_prof1_brake;
extern lv_subject_t set_prof2_motor;
extern lv_subject_t set_prof2_brake;
extern lv_subject_t set_prof3_motor;
extern lv_subject_t set_prof3_brake;
extern lv_subject_t set_prof_default;
extern lv_subject_t ui_prof_sel;
extern lv_subject_t vesc_prof_active;
extern lv_subject_t vesc_prof_cmd;
extern lv_subject_t vesc_prof_set_state;
extern lv_subject_t vesc_prof_def_state;
extern lv_subject_t set_wled_enabled;
extern lv_subject_t set_wled_channel;
extern lv_subject_t set_auto_enabled;
extern lv_subject_t set_auto_fast_kmh;
extern lv_subject_t set_auto_regen_w;
extern lv_subject_t set_auto_idle_s;
extern lv_subject_t set_auto_speed_bri;
extern lv_subject_t set_auto_idle_en;
extern lv_subject_t set_auto_idle_preset;
extern lv_subject_t set_auto_idle_bri;
extern lv_subject_t set_auto_riding_en;
extern lv_subject_t set_auto_riding_preset;
extern lv_subject_t set_auto_riding_bri;
extern lv_subject_t set_auto_fast_en;
extern lv_subject_t set_auto_fast_preset;
extern lv_subject_t set_auto_fast_bri;
extern lv_subject_t set_auto_regen_en;
extern lv_subject_t set_auto_regen_preset;
extern lv_subject_t set_auto_regen_bri;
extern lv_subject_t set_auto_hot_en;
extern lv_subject_t set_auto_hot_preset;
extern lv_subject_t set_auto_hot_bri;
extern lv_subject_t set_auto_lost_en;
extern lv_subject_t set_auto_lost_preset;
extern lv_subject_t set_auto_lost_bri;
extern lv_subject_t set_auto_fault_en;
extern lv_subject_t set_auto_fault_preset;
extern lv_subject_t set_auto_fault_bri;
extern lv_subject_t wled_mac;
extern lv_subject_t wled_state;
extern lv_subject_t wled_power;
extern lv_subject_t wled_bri;
extern lv_subject_t wled_test;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void ui_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/dashboards/dash_apex_gen.h"
#include "components/dashboards/dash_hud_gen.h"
#include "components/dashboards/dash_pocket_gen.h"
#include "components/dashboards/dash_ring_gen.h"
#include "components/dashboards/dash_terminal_gen.h"
#include "components/gauge_atoms/fault_banner_gen.h"
#include "components/gauge_atoms/speed_label_gen.h"
#include "components/gauge_atoms/speed_unit_label_gen.h"
#include "components/gauge_atoms/stat_cell_flag_gen.h"
#include "components/gauge_atoms/stat_cell_gen.h"
#include "components/gauge_atoms/stat_readout_gen.h"
#include "components/gauge_atoms/thermal_alert_gen.h"
#include "components/settings/set_action_gen.h"
#include "components/settings/set_info_gen.h"
#include "components/settings/set_look_gen.h"
#include "components/settings/set_menu_row_gen.h"
#include "components/settings/set_page_auto_gen.h"
#include "components/settings/set_page_head_gen.h"
#include "components/settings/set_page_looks_gen.h"
#include "components/settings/set_page_scales_gen.h"
#include "components/settings/set_page_vesc_gen.h"
#include "components/settings/set_page_wled_gen.h"
#include "components/settings/set_pick_gen.h"
#include "components/settings/set_stepper_gen.h"
#include "components/settings/set_toggle_gen.h"
#include "components/stats/stats_bms_gen.h"
#include "components/stats/stats_live_gen.h"
#include "components/stats/stats_session_gen.h"
#include "screens/boot_gen.h"
#include "screens/boot_red_gen.h"
#include "screens/dashboards_gen.h"
#include "screens/settings_screen_gen.h"
#include "screens/stats_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_UI_GEN_H*/