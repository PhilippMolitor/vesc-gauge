/**
 * @file ui_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "ui.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t ui_target = UI_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

lv_obj_t * dashboards = NULL;
lv_obj_t * settings_screen = NULL;
lv_obj_t * stats = NULL;

/*----------------
 * Fonts
 *----------------*/

lv_font_t * manrope_l40;
extern uint8_t manrope_light_ttf_data[];
extern size_t manrope_light_ttf_data_size;
lv_font_t * manrope_r28;
extern uint8_t manrope_regular_ttf_data[];
extern size_t manrope_regular_ttf_data_size;
lv_font_t * manrope_r24;
lv_font_t * manrope_r20;
lv_font_t * manrope_r18;
lv_font_t * manrope_sb24;
extern uint8_t manrope_semibold_ttf_data[];
extern size_t manrope_semibold_ttf_data_size;
lv_font_t * crixus_italic_md;
extern uint8_t crixus_expanded_italic_ttf_data[];
extern size_t crixus_expanded_italic_ttf_data_size;
lv_font_t * crixus_italic_lg;
lv_font_t * crixus_italic_xxl;
lv_font_t * crixus_italic_3xl;
lv_font_t * chakra_bi_xl;
extern uint8_t chakra_petch_bold_italic_ttf_data[];
extern size_t chakra_petch_bold_italic_ttf_data_size;
lv_font_t * chakra_bi_lg;
lv_font_t * chakra_sb_md;
extern uint8_t chakra_petch_semibold_ttf_data[];
extern size_t chakra_petch_semibold_ttf_data_size;
lv_font_t * michroma_lg;
extern uint8_t michroma_ttf_data[];
extern size_t michroma_ttf_data_size;
lv_font_t * michroma_md;
lv_font_t * mono_xl;
extern uint8_t share_tech_mono_ttf_data[];
extern size_t share_tech_mono_ttf_data_size;
lv_font_t * mono_lg;
lv_font_t * mono_md;
lv_font_t * exo2_black_30;
extern uint8_t exo2_black_italic_ttf_data[];
extern size_t exo2_black_italic_ttf_data_size;
lv_font_t * exo2_black_28;
lv_font_t * exo2_bold_18;
extern uint8_t exo2_bold_italic_ttf_data[];
extern size_t exo2_bold_italic_ttf_data_size;
lv_font_t * exo2_bold_16;
lv_font_t * exo2_bold_13;
lv_font_t * mono_sm;
lv_font_t * jp_md;
extern uint8_t dotgothic16_jp_ttf_data[];
extern size_t dotgothic16_jp_ttf_data_size;
lv_font_t * jp_lg;
lv_font_t * hero_crixus;
extern lv_font_t hero_crixus_data;
lv_font_t * hero_chakra;
extern lv_font_t hero_chakra_data;
lv_font_t * hero_michroma;
extern lv_font_t hero_michroma_data;
lv_font_t * hero_mono;
extern lv_font_t hero_mono_data;
lv_font_t * hero_exo_xl;
extern lv_font_t hero_exo_xl_data;
lv_font_t * hero_exo;
extern lv_font_t hero_exo_data;
lv_font_t * stamp_md;
extern lv_font_t stamp_md_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * yaiba_logo = NULL;
extern const void * yaiba_logo_data;
const void * yaiba_logo_black = NULL;
extern const void * yaiba_logo_black_data;
const void * hazard_stripe = NULL;
extern const void * hazard_stripe_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t bare;
lv_style_t page;
lv_style_t txt_value;
lv_style_t txt_label;
lv_style_t txt_muted;
lv_style_t txt_warm;
lv_style_t txt_hot;
lv_style_t accent_bar;
lv_style_t gauge_arc_main;
lv_style_t gauge_arc_track;
lv_style_t gauge_arc_indicator;
lv_style_t gauge_arc_knob;
lv_style_t arc_power_low;
lv_style_t arc_power_mid;
lv_style_t arc_power_high;
lv_style_t arc_regen;
lv_style_t gauge_bar_main;
lv_style_t gauge_bar_indicator;
lv_style_t bar_warm;
lv_style_t bar_hot;
lv_style_t bar_ok;
lv_style_t bar_power_mid;
lv_style_t bar_power_high;
lv_style_t bar_regen;
lv_style_t tc_muted;
lv_style_t tc_main;
lv_style_t bg_white;
lv_style_t txt_mono_key;
lv_style_t txt_mono_val;
lv_style_t txt_jp;
lv_style_t txt_stamp;
lv_style_t tc_regen;
lv_style_t tc_accent;
lv_style_t alert_band;
lv_style_t alert_band_cut;
lv_style_t alert_ring;
lv_style_t alert_ring_cut;
lv_style_t txt_mono_sm;
lv_style_t txt_mono_dim;
lv_style_t rule;
lv_style_t set_bare;
lv_style_t set_rule;
lv_style_t set_title;
lv_style_t set_label;
lv_style_t set_caption;
lv_style_t set_value;
lv_style_t set_status;
lv_style_t set_hint;
lv_style_t set_btn;
lv_style_t set_btn_pressed;
lv_style_t set_head;
lv_style_t set_row_pressed;
lv_style_t set_seg;
lv_style_t set_seg_on;
lv_style_t set_switch;
lv_style_t set_switch_on;
lv_style_t set_marker;
lv_style_t set_knob;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t bat_voltage;
lv_subject_t bat_cells;
lv_subject_t bat_cell_voltage_min;
lv_subject_t bat_cell_voltage_max;
lv_subject_t bat_cell_voltage_diff;
lv_subject_t bat_soc_percent;
lv_subject_t bat_soc_state;
lv_subject_t bms_present;
lv_subject_t bms_min_state;
lv_subject_t bms_delta_state;
lv_subject_t bms_bal_state;
lv_subject_t bms_t_pack;
lv_subject_t bms_t_amps;
lv_subject_t bms_t_soc;
lv_subject_t bms_t_soh;
lv_subject_t bms_t_min;
lv_subject_t bms_t_max;
lv_subject_t bms_t_delta;
lv_subject_t bms_t_hot;
lv_subject_t bms_t_bal;
lv_subject_t bms_t_cells;
lv_subject_t bms_t_range;
lv_subject_t bms_t_temps;
lv_subject_t bms_t_status;
lv_subject_t speed_ms;
lv_subject_t speed_kmh;
lv_subject_t speed_mph;
lv_subject_t speed_percent;
lv_subject_t speed_wide_ms;
lv_subject_t speed_wide_kmh;
lv_subject_t speed_wide_mph;
lv_subject_t esc_power_watt;
lv_subject_t esc_power_kw;
lv_subject_t esc_power_percent;
lv_subject_t esc_regen_percent;
lv_subject_t esc_power_state;
lv_subject_t esc_duty_percent;
lv_subject_t esc_duty_state;
lv_subject_t esc_fault;
lv_subject_t temp_motor;
lv_subject_t temp_fet;
lv_subject_t temp_motor_percent;
lv_subject_t temp_fet_percent;
lv_subject_t temp_motor_state;
lv_subject_t temp_fet_state;
lv_subject_t temp_motor_power_percent;
lv_subject_t temp_fet_power_percent;
lv_subject_t thermal_state;
lv_subject_t thermal_power_percent;
lv_subject_t thermal_source;
lv_subject_t temp_limits_vesc;
lv_subject_t trip_km;
lv_subject_t trip_wh;
lv_subject_t trip_wh_regen;
lv_subject_t trip_wh_km;
lv_subject_t esc_motor_a;
lv_subject_t esc_battery_a;
lv_subject_t ses_time;
lv_subject_t ses_avg_kmh;
lv_subject_t ses_top_kmh;
lv_subject_t ses_peak_kw;
lv_subject_t ses_regen_kw;
lv_subject_t ses_max_motor;
lv_subject_t ses_max_fet;
lv_subject_t ses_min_volt;
lv_subject_t vesc_uptime;
lv_subject_t vesc_km;
lv_subject_t vesc_wh;
lv_subject_t vesc_wh_regen;
lv_subject_t vesc_wh_km;
lv_subject_t link_state;
lv_subject_t veh_moving;
lv_subject_t periph_headlight;
lv_subject_t periph_taillight;
lv_subject_t periph_breaklight;
lv_subject_t periph_turnsignal;
lv_subject_t periph_lights_enabled;
lv_subject_t periph_breaklight_enabled;
lv_subject_t ui_speed_unit;
lv_subject_t ui_page;
lv_subject_t ui_stats_page;
lv_subject_t ui_set_page;
lv_subject_t ui_set_look;
lv_subject_t set_speed_scale;
lv_subject_t set_power_scale;
lv_subject_t set_regen_scale;
lv_subject_t set_motor_warn;
lv_subject_t set_motor_max;
lv_subject_t set_fet_warn;
lv_subject_t set_fet_max;
lv_subject_t set_vesc_can_id;
lv_subject_t set_prof0_motor;
lv_subject_t set_prof0_brake;
lv_subject_t set_prof1_motor;
lv_subject_t set_prof1_brake;
lv_subject_t set_prof2_motor;
lv_subject_t set_prof2_brake;
lv_subject_t set_prof3_motor;
lv_subject_t set_prof3_brake;
lv_subject_t set_prof_default;
lv_subject_t ui_prof_sel;
lv_subject_t vesc_prof_active;
lv_subject_t vesc_prof_cmd;
lv_subject_t vesc_prof_set_state;
lv_subject_t vesc_prof_def_state;
lv_subject_t set_wled_enabled;
lv_subject_t set_wled_channel;
lv_subject_t set_auto_enabled;
lv_subject_t set_auto_fast_kmh;
lv_subject_t set_auto_regen_w;
lv_subject_t set_auto_idle_s;
lv_subject_t set_auto_speed_bri;
lv_subject_t set_auto_idle_en;
lv_subject_t set_auto_idle_preset;
lv_subject_t set_auto_idle_bri;
lv_subject_t set_auto_riding_en;
lv_subject_t set_auto_riding_preset;
lv_subject_t set_auto_riding_bri;
lv_subject_t set_auto_fast_en;
lv_subject_t set_auto_fast_preset;
lv_subject_t set_auto_fast_bri;
lv_subject_t set_auto_regen_en;
lv_subject_t set_auto_regen_preset;
lv_subject_t set_auto_regen_bri;
lv_subject_t set_auto_hot_en;
lv_subject_t set_auto_hot_preset;
lv_subject_t set_auto_hot_bri;
lv_subject_t set_auto_lost_en;
lv_subject_t set_auto_lost_preset;
lv_subject_t set_auto_lost_bri;
lv_subject_t set_auto_fault_en;
lv_subject_t set_auto_fault_preset;
lv_subject_t set_auto_fault_bri;
lv_subject_t wled_mac;
lv_subject_t wled_state;
lv_subject_t wled_power;
lv_subject_t wled_bri;
lv_subject_t wled_test;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void ui_init_gen(const char * asset_path)
{

    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        if (!manrope_l40) {
            /* manrope_l40 */
            /* create tiny ttf font 'manrope_l40' from C array */
            manrope_l40 = lv_tiny_ttf_create_data(manrope_light_ttf_data, manrope_light_ttf_data_size, 40);

        }
        if (!manrope_r28) {
            /* manrope_r28 */
            /* create tiny ttf font 'manrope_r28' from C array */
            manrope_r28 = lv_tiny_ttf_create_data(manrope_regular_ttf_data, manrope_regular_ttf_data_size, 28);

        }
        if (!manrope_r24) {
            /* manrope_r24 */
            /* create tiny ttf font 'manrope_r24' from C array */
            manrope_r24 = lv_tiny_ttf_create_data(manrope_regular_ttf_data, manrope_regular_ttf_data_size, 24);

        }
        if (!manrope_r20) {
            /* manrope_r20 */
            /* create tiny ttf font 'manrope_r20' from C array */
            manrope_r20 = lv_tiny_ttf_create_data(manrope_regular_ttf_data, manrope_regular_ttf_data_size, 20);

        }
        if (!manrope_r18) {
            /* manrope_r18 */
            /* create tiny ttf font 'manrope_r18' from C array */
            manrope_r18 = lv_tiny_ttf_create_data(manrope_regular_ttf_data, manrope_regular_ttf_data_size, 18);

        }
        if (!manrope_sb24) {
            /* manrope_sb24 */
            /* create tiny ttf font 'manrope_sb24' from C array */
            manrope_sb24 = lv_tiny_ttf_create_data(manrope_semibold_ttf_data, manrope_semibold_ttf_data_size, 24);

        }
        if (!crixus_italic_md) {
            /* crixus_italic_md */
            /* create tiny ttf font 'crixus_italic_md' from C array */
            crixus_italic_md = lv_tiny_ttf_create_data(crixus_expanded_italic_ttf_data, crixus_expanded_italic_ttf_data_size, 16);

        }
        if (!crixus_italic_lg) {
            /* crixus_italic_lg */
            /* create tiny ttf font 'crixus_italic_lg' from C array */
            crixus_italic_lg = lv_tiny_ttf_create_data(crixus_expanded_italic_ttf_data, crixus_expanded_italic_ttf_data_size, 24);

        }
        if (!crixus_italic_xxl) {
            /* crixus_italic_xxl */
            /* create tiny ttf font 'crixus_italic_xxl' from C array */
            crixus_italic_xxl = lv_tiny_ttf_create_data(crixus_expanded_italic_ttf_data, crixus_expanded_italic_ttf_data_size, 32);

        }
        if (!crixus_italic_3xl) {
            /* crixus_italic_3xl */
            /* create tiny ttf font 'crixus_italic_3xl' from C array */
            crixus_italic_3xl = lv_tiny_ttf_create_data(crixus_expanded_italic_ttf_data, crixus_expanded_italic_ttf_data_size, 56);

        }
        if (!chakra_bi_xl) {
            /* chakra_bi_xl */
            /* create tiny ttf font 'chakra_bi_xl' from C array */
            chakra_bi_xl = lv_tiny_ttf_create_data(chakra_petch_bold_italic_ttf_data, chakra_petch_bold_italic_ttf_data_size, 38);

        }
        if (!chakra_bi_lg) {
            /* chakra_bi_lg */
            /* create tiny ttf font 'chakra_bi_lg' from C array */
            chakra_bi_lg = lv_tiny_ttf_create_data(chakra_petch_bold_italic_ttf_data, chakra_petch_bold_italic_ttf_data_size, 28);

        }
        if (!chakra_sb_md) {
            /* chakra_sb_md */
            /* create tiny ttf font 'chakra_sb_md' from C array */
            chakra_sb_md = lv_tiny_ttf_create_data(chakra_petch_semibold_ttf_data, chakra_petch_semibold_ttf_data_size, 18);

        }
        if (!michroma_lg) {
            /* michroma_lg */
            /* create tiny ttf font 'michroma_lg' from C array */
            michroma_lg = lv_tiny_ttf_create_data(michroma_ttf_data, michroma_ttf_data_size, 26);

        }
        if (!michroma_md) {
            /* michroma_md */
            /* create tiny ttf font 'michroma_md' from C array */
            michroma_md = lv_tiny_ttf_create_data(michroma_ttf_data, michroma_ttf_data_size, 16);

        }
        if (!mono_xl) {
            /* mono_xl */
            /* create tiny ttf font 'mono_xl' from C array */
            mono_xl = lv_tiny_ttf_create_data(share_tech_mono_ttf_data, share_tech_mono_ttf_data_size, 32);

        }
        if (!mono_lg) {
            /* mono_lg */
            /* create tiny ttf font 'mono_lg' from C array */
            mono_lg = lv_tiny_ttf_create_data(share_tech_mono_ttf_data, share_tech_mono_ttf_data_size, 26);

        }
        if (!mono_md) {
            /* mono_md */
            /* create tiny ttf font 'mono_md' from C array */
            mono_md = lv_tiny_ttf_create_data(share_tech_mono_ttf_data, share_tech_mono_ttf_data_size, 20);

        }
        if (!exo2_black_30) {
            /* exo2_black_30 */
            /* create tiny ttf font 'exo2_black_30' from C array */
            exo2_black_30 = lv_tiny_ttf_create_data(exo2_black_italic_ttf_data, exo2_black_italic_ttf_data_size, 30);

        }
        if (!exo2_black_28) {
            /* exo2_black_28 */
            /* create tiny ttf font 'exo2_black_28' from C array */
            exo2_black_28 = lv_tiny_ttf_create_data(exo2_black_italic_ttf_data, exo2_black_italic_ttf_data_size, 28);

        }
        if (!exo2_bold_18) {
            /* exo2_bold_18 */
            /* create tiny ttf font 'exo2_bold_18' from C array */
            exo2_bold_18 = lv_tiny_ttf_create_data(exo2_bold_italic_ttf_data, exo2_bold_italic_ttf_data_size, 18);

        }
        if (!exo2_bold_16) {
            /* exo2_bold_16 */
            /* create tiny ttf font 'exo2_bold_16' from C array */
            exo2_bold_16 = lv_tiny_ttf_create_data(exo2_bold_italic_ttf_data, exo2_bold_italic_ttf_data_size, 16);

        }
        if (!exo2_bold_13) {
            /* exo2_bold_13 */
            /* create tiny ttf font 'exo2_bold_13' from C array */
            exo2_bold_13 = lv_tiny_ttf_create_data(exo2_bold_italic_ttf_data, exo2_bold_italic_ttf_data_size, 13);

        }
        if (!mono_sm) {
            /* mono_sm */
            /* create tiny ttf font 'mono_sm' from C array */
            mono_sm = lv_tiny_ttf_create_data(share_tech_mono_ttf_data, share_tech_mono_ttf_data_size, 16);

        }
        if (!jp_md) {
            /* jp_md */
            /* create tiny ttf font 'jp_md' from C array */
            jp_md = lv_tiny_ttf_create_data(dotgothic16_jp_ttf_data, dotgothic16_jp_ttf_data_size, 16);

        }
        if (!jp_lg) {
            /* jp_lg */
            /* create tiny ttf font 'jp_lg' from C array */
            jp_lg = lv_tiny_ttf_create_data(dotgothic16_jp_ttf_data, dotgothic16_jp_ttf_data_size, 32);

        }
        if (!hero_crixus) {
            /* hero_crixus */
            /* get font 'hero_crixus' from a C array */
            hero_crixus = &hero_crixus_data;

        }
        if (!hero_chakra) {
            /* hero_chakra */
            /* get font 'hero_chakra' from a C array */
            hero_chakra = &hero_chakra_data;

        }
        if (!hero_michroma) {
            /* hero_michroma */
            /* get font 'hero_michroma' from a C array */
            hero_michroma = &hero_michroma_data;

        }
        if (!hero_mono) {
            /* hero_mono */
            /* get font 'hero_mono' from a C array */
            hero_mono = &hero_mono_data;

        }
        if (!hero_exo_xl) {
            /* hero_exo_xl */
            /* get font 'hero_exo_xl' from a C array */
            hero_exo_xl = &hero_exo_xl_data;

        }
        if (!hero_exo) {
            /* hero_exo */
            /* get font 'hero_exo' from a C array */
            hero_exo = &hero_exo_data;

        }
        if (!stamp_md) {
            /* stamp_md */
            /* get font 'stamp_md' from a C array */
            stamp_md = &stamp_md_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if UI_CHECK_COMPILE_TARGET(UI_TARGET_ALL)
    if (ui_check_target(UI_TARGET_ALL)) {
        /* yaiba_logo */
        if (!yaiba_logo) {
            yaiba_logo = &yaiba_logo_data;
        }
        /* yaiba_logo_black */
        if (!yaiba_logo_black) {
            yaiba_logo_black = &yaiba_logo_black_data;
        }
        /* hazard_stripe */
        if (!hazard_stripe) {
            hazard_stripe = &hazard_stripe_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&bare);
        lv_style_init(&page);
        lv_style_init(&txt_value);
        lv_style_init(&txt_label);
        lv_style_init(&txt_muted);
        lv_style_init(&txt_warm);
        lv_style_init(&txt_hot);
        lv_style_init(&accent_bar);
        lv_style_init(&gauge_arc_main);
        lv_style_init(&gauge_arc_track);
        lv_style_init(&gauge_arc_indicator);
        lv_style_init(&gauge_arc_knob);
        lv_style_init(&arc_power_low);
        lv_style_init(&arc_power_mid);
        lv_style_init(&arc_power_high);
        lv_style_init(&arc_regen);
        lv_style_init(&gauge_bar_main);
        lv_style_init(&gauge_bar_indicator);
        lv_style_init(&bar_warm);
        lv_style_init(&bar_hot);
        lv_style_init(&bar_ok);
        lv_style_init(&bar_power_mid);
        lv_style_init(&bar_power_high);
        lv_style_init(&bar_regen);
        lv_style_init(&tc_muted);
        lv_style_init(&tc_main);
        lv_style_init(&bg_white);
        lv_style_init(&txt_mono_key);
        lv_style_init(&txt_mono_val);
        lv_style_init(&txt_jp);
        lv_style_init(&txt_stamp);
        lv_style_init(&tc_regen);
        lv_style_init(&tc_accent);
        lv_style_init(&alert_band);
        lv_style_init(&alert_band_cut);
        lv_style_init(&alert_ring);
        lv_style_init(&alert_ring_cut);
        lv_style_init(&txt_mono_sm);
        lv_style_init(&txt_mono_dim);
        lv_style_init(&rule);
        lv_style_init(&set_bare);
        lv_style_init(&set_rule);
        lv_style_init(&set_title);
        lv_style_init(&set_label);
        lv_style_init(&set_caption);
        lv_style_init(&set_value);
        lv_style_init(&set_status);
        lv_style_init(&set_hint);
        lv_style_init(&set_btn);
        lv_style_init(&set_btn_pressed);
        lv_style_init(&set_head);
        lv_style_init(&set_row_pressed);
        lv_style_init(&set_seg);
        lv_style_init(&set_seg_on);
        lv_style_init(&set_switch);
        lv_style_init(&set_switch_on);
        lv_style_init(&set_marker);
        lv_style_init(&set_knob);

        lv_style_set_bg_opa(&bare, 0);
        lv_style_set_border_width(&bare, 0);
        lv_style_set_pad_all(&bare, 0);
        lv_style_set_radius(&bare, 0);
        lv_style_set_bg_color(&page, BG_MAIN);
        lv_style_set_bg_opa(&page, 255);
        lv_style_set_text_color(&txt_value, FG_MAIN);
        lv_style_set_text_font(&txt_value, crixus_italic_lg);
        lv_style_set_text_color(&txt_label, FG_DIMMED);
        lv_style_set_text_font(&txt_label, crixus_italic_md);
        lv_style_set_text_color(&txt_muted, FG_MUTED);
        lv_style_set_text_font(&txt_muted, crixus_italic_md);
        lv_style_set_text_color(&txt_warm, WARN);
        lv_style_set_text_color(&txt_hot, HOT);
        lv_style_set_bg_color(&accent_bar, BG_ACCENT);
        lv_style_set_bg_opa(&accent_bar, 255);
        lv_style_set_border_width(&accent_bar, 0);
        lv_style_set_radius(&accent_bar, 0);
        lv_style_set_radius(&gauge_arc_main, 0);
        lv_style_set_arc_opa(&gauge_arc_main, 0);
        lv_style_set_arc_rounded(&gauge_arc_main, false);
        lv_style_set_pad_all(&gauge_arc_main, 0);
        lv_style_set_arc_color(&gauge_arc_track, BG_CONTENT);
        lv_style_set_arc_opa(&gauge_arc_track, 255);
        lv_style_set_arc_rounded(&gauge_arc_track, false);
        lv_style_set_arc_rounded(&gauge_arc_indicator, false);
        lv_style_set_bg_opa(&gauge_arc_knob, 0);
        lv_style_set_pad_all(&gauge_arc_knob, 0);
        lv_style_set_arc_color(&arc_power_low, POWER_LOW);
        lv_style_set_arc_color(&arc_power_mid, POWER_MID);
        lv_style_set_arc_color(&arc_power_high, POWER_HIGH);
        lv_style_set_arc_color(&arc_regen, REGEN);
        lv_style_set_bg_color(&gauge_bar_main, BG_CONTENT);
        lv_style_set_bg_opa(&gauge_bar_main, 255);
        lv_style_set_radius(&gauge_bar_main, 0);
        lv_style_set_border_width(&gauge_bar_main, 0);
        lv_style_set_pad_all(&gauge_bar_main, 0);
        lv_style_set_bg_color(&gauge_bar_indicator, FG_MAIN);
        lv_style_set_bg_opa(&gauge_bar_indicator, 255);
        lv_style_set_radius(&gauge_bar_indicator, 0);
        lv_style_set_bg_color(&bar_warm, WARN);
        lv_style_set_bg_color(&bar_hot, HOT);
        lv_style_set_bg_color(&bar_ok, POWER_LOW);
        lv_style_set_bg_color(&bar_power_mid, POWER_MID);
        lv_style_set_bg_color(&bar_power_high, POWER_HIGH);
        lv_style_set_bg_color(&bar_regen, REGEN);
        lv_style_set_text_color(&tc_muted, FG_MUTED);
        lv_style_set_text_color(&tc_main, FG_MAIN);
        lv_style_set_bg_color(&bg_white, FG_MAIN);
        lv_style_set_text_color(&txt_mono_key, FG_MUTED);
        lv_style_set_text_font(&txt_mono_key, mono_md);
        lv_style_set_text_color(&txt_mono_val, FG_MAIN);
        lv_style_set_text_font(&txt_mono_val, mono_lg);
        lv_style_set_text_color(&txt_jp, FG_MUTED);
        lv_style_set_text_font(&txt_jp, jp_md);
        lv_style_set_text_color(&txt_stamp, FG_MUTED);
        lv_style_set_text_font(&txt_stamp, stamp_md);
        lv_style_set_text_color(&tc_regen, REGEN);
        lv_style_set_text_color(&tc_accent, BG_ACCENT);
        lv_style_set_bg_color(&alert_band, ALERT);
        lv_style_set_bg_opa(&alert_band, 255);
        lv_style_set_border_width(&alert_band, 0);
        lv_style_set_radius(&alert_band, 0);
        lv_style_set_pad_all(&alert_band, 0);
        lv_style_set_text_color(&alert_band, BG_MAIN);
        lv_style_set_bg_color(&alert_band_cut, HOT);
        lv_style_set_text_color(&alert_band_cut, FG_MAIN);
        lv_style_set_bg_opa(&alert_ring, 0);
        lv_style_set_border_width(&alert_ring, 9);
        lv_style_set_border_color(&alert_ring, ALERT);
        lv_style_set_border_opa(&alert_ring, 255);
        lv_style_set_radius(&alert_ring, 240);
        lv_style_set_pad_all(&alert_ring, 0);
        lv_style_set_border_color(&alert_ring_cut, HOT);
        lv_style_set_text_color(&txt_mono_sm, FG_MUTED);
        lv_style_set_text_font(&txt_mono_sm, mono_sm);
        lv_style_set_text_color(&txt_mono_dim, FG_DIMMED);
        lv_style_set_text_font(&txt_mono_dim, mono_md);
        lv_style_set_bg_color(&rule, FG_MUTED);
        lv_style_set_bg_opa(&rule, 255);
        lv_style_set_border_width(&rule, 0);
        lv_style_set_radius(&rule, 0);
        lv_style_set_bg_opa(&set_bare, 0);
        lv_style_set_border_width(&set_bare, 0);
        lv_style_set_pad_all(&set_bare, 0);
        lv_style_set_radius(&set_bare, 0);
        lv_style_set_shadow_width(&set_bare, 0);
        lv_style_set_outline_width(&set_bare, 0);
        lv_style_set_bg_color(&set_rule, LINE);
        lv_style_set_bg_opa(&set_rule, 255);
        lv_style_set_border_width(&set_rule, 0);
        lv_style_set_radius(&set_rule, 0);
        lv_style_set_text_color(&set_title, FG_MAIN);
        lv_style_set_text_font(&set_title, manrope_r28);
        lv_style_set_text_color(&set_label, FG_MAIN);
        lv_style_set_text_font(&set_label, manrope_r24);
        lv_style_set_text_color(&set_caption, FG_SOFT);
        lv_style_set_text_font(&set_caption, manrope_r20);
        lv_style_set_text_color(&set_value, FG_MAIN);
        lv_style_set_text_font(&set_value, manrope_l40);
        lv_style_set_text_color(&set_status, FG_SOFT);
        lv_style_set_text_font(&set_status, manrope_r24);
        lv_style_set_text_color(&set_hint, FG_SOFT);
        lv_style_set_text_font(&set_hint, manrope_r18);
        lv_style_set_bg_color(&set_btn, BG_CONTENT);
        lv_style_set_bg_opa(&set_btn, 255);
        lv_style_set_border_width(&set_btn, 0);
        lv_style_set_radius(&set_btn, 0);
        lv_style_set_shadow_width(&set_btn, 0);
        lv_style_set_text_color(&set_btn, FG_MAIN);
        lv_style_set_text_font(&set_btn, manrope_r24);
        lv_style_set_bg_color(&set_btn_pressed, BG_ACCENT);
        lv_style_set_bg_color(&set_head, BG_MAIN);
        lv_style_set_bg_opa(&set_head, 255);
        lv_style_set_border_width(&set_head, 0);
        lv_style_set_radius(&set_head, 0);
        lv_style_set_pad_all(&set_head, 0);
        lv_style_set_bg_color(&set_row_pressed, BG_CONTENT);
        lv_style_set_bg_opa(&set_row_pressed, 255);
        lv_style_set_bg_color(&set_seg, BG_CONTENT);
        lv_style_set_bg_opa(&set_seg, 255);
        lv_style_set_border_width(&set_seg, 0);
        lv_style_set_radius(&set_seg, 0);
        lv_style_set_shadow_width(&set_seg, 0);
        lv_style_set_text_color(&set_seg, FG_SOFT);
        lv_style_set_text_font(&set_seg, manrope_r24);
        lv_style_set_bg_color(&set_seg_on, BG_ACCENT);
        lv_style_set_text_color(&set_seg_on, FG_MAIN);
        lv_style_set_text_font(&set_seg_on, manrope_sb24);
        lv_style_set_bg_color(&set_switch, BG_CONTENT);
        lv_style_set_bg_opa(&set_switch, 255);
        lv_style_set_radius(&set_switch, 0);
        lv_style_set_bg_color(&set_switch_on, BG_ACCENT);
        lv_style_set_bg_opa(&set_switch_on, 255);
        lv_style_set_radius(&set_switch_on, 0);
        lv_style_set_bg_color(&set_marker, FG_MAIN);
        lv_style_set_bg_opa(&set_marker, 255);
        lv_style_set_border_width(&set_marker, 0);
        lv_style_set_radius(&set_marker, 0);
        lv_style_set_bg_color(&set_knob, FG_MAIN);
        lv_style_set_radius(&set_knob, 0);
        lv_style_set_pad_all(&set_knob, -4);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    lv_subject_init_float(&bat_voltage, 0);
    lv_subject_init_float(&bat_cells, 0);
    lv_subject_init_float(&bat_cell_voltage_min, 0);
    lv_subject_init_float(&bat_cell_voltage_max, 0);
    lv_subject_init_float(&bat_cell_voltage_diff, 0);
    lv_subject_init_int(&bat_soc_percent, 0);
    lv_subject_set_min_value_int(&bat_soc_percent, 0);
    lv_subject_set_max_value_int(&bat_soc_percent, 100);
    lv_subject_init_int(&bat_soc_state, 0);
    lv_subject_init_int(&bms_present, 0);
    lv_subject_set_min_value_int(&bms_present, 0);
    lv_subject_set_max_value_int(&bms_present, 1);
    lv_subject_init_int(&bms_min_state, 0);
    lv_subject_set_min_value_int(&bms_min_state, 0);
    lv_subject_set_max_value_int(&bms_min_state, 3);
    lv_subject_init_int(&bms_delta_state, 0);
    lv_subject_set_min_value_int(&bms_delta_state, 0);
    lv_subject_set_max_value_int(&bms_delta_state, 3);
    lv_subject_init_int(&bms_bal_state, 0);
    lv_subject_set_min_value_int(&bms_bal_state, 0);
    lv_subject_set_max_value_int(&bms_bal_state, 3);
    static char bms_t_pack_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_pack_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_pack, bms_t_pack_buf, bms_t_pack_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_amps_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_amps_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_amps, bms_t_amps_buf, bms_t_amps_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_soc_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_soc_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_soc, bms_t_soc_buf, bms_t_soc_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_soh_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_soh_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_soh, bms_t_soh_buf, bms_t_soh_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_min_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_min_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_min, bms_t_min_buf, bms_t_min_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_max_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_max_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_max, bms_t_max_buf, bms_t_max_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_delta_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_delta_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_delta, bms_t_delta_buf, bms_t_delta_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_hot_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_hot_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_hot, bms_t_hot_buf, bms_t_hot_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_bal_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_bal_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_bal, bms_t_bal_buf, bms_t_bal_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "0");
    static char bms_t_cells_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_cells_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_cells, bms_t_cells_buf, bms_t_cells_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "0");
    static char bms_t_range_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_range_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_range, bms_t_range_buf, bms_t_range_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--");
    static char bms_t_temps_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_temps_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_temps, bms_t_temps_buf, bms_t_temps_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "");
    static char bms_t_status_buf[UI_SUBJECT_STRING_LENGTH];
    static char bms_t_status_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&bms_t_status, bms_t_status_buf, bms_t_status_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "");
    lv_subject_init_float(&speed_ms, 0);
    lv_subject_init_float(&speed_kmh, 0);
    lv_subject_init_float(&speed_mph, 0);
    lv_subject_init_int(&speed_percent, 0);
    lv_subject_set_min_value_int(&speed_percent, 0);
    lv_subject_set_max_value_int(&speed_percent, 100);
    lv_subject_init_int(&speed_wide_ms, 0);
    lv_subject_set_min_value_int(&speed_wide_ms, 0);
    lv_subject_set_max_value_int(&speed_wide_ms, 1);
    lv_subject_init_int(&speed_wide_kmh, 0);
    lv_subject_set_min_value_int(&speed_wide_kmh, 0);
    lv_subject_set_max_value_int(&speed_wide_kmh, 1);
    lv_subject_init_int(&speed_wide_mph, 0);
    lv_subject_set_min_value_int(&speed_wide_mph, 0);
    lv_subject_set_max_value_int(&speed_wide_mph, 1);
    lv_subject_init_int(&esc_power_watt, 0);
    lv_subject_init_float(&esc_power_kw, 0);
    lv_subject_init_int(&esc_power_percent, 0);
    lv_subject_set_min_value_int(&esc_power_percent, 0);
    lv_subject_set_max_value_int(&esc_power_percent, 100);
    lv_subject_init_int(&esc_regen_percent, 0);
    lv_subject_set_min_value_int(&esc_regen_percent, 0);
    lv_subject_set_max_value_int(&esc_regen_percent, 100);
    lv_subject_init_int(&esc_power_state, 0);
    lv_subject_set_min_value_int(&esc_power_state, -1);
    lv_subject_set_max_value_int(&esc_power_state, 2);
    lv_subject_init_int(&esc_duty_percent, 0);
    lv_subject_set_min_value_int(&esc_duty_percent, 0);
    lv_subject_set_max_value_int(&esc_duty_percent, 100);
    lv_subject_init_int(&esc_duty_state, 0);
    lv_subject_set_min_value_int(&esc_duty_state, 0);
    lv_subject_set_max_value_int(&esc_duty_state, 2);
    lv_subject_init_int(&esc_fault, 0);
    lv_subject_init_int(&temp_motor, 0);
    lv_subject_init_int(&temp_fet, 0);
    lv_subject_init_int(&temp_motor_percent, 0);
    lv_subject_set_min_value_int(&temp_motor_percent, 0);
    lv_subject_set_max_value_int(&temp_motor_percent, 100);
    lv_subject_init_int(&temp_fet_percent, 0);
    lv_subject_set_min_value_int(&temp_fet_percent, 0);
    lv_subject_set_max_value_int(&temp_fet_percent, 100);
    lv_subject_init_int(&temp_motor_state, 0);
    lv_subject_set_min_value_int(&temp_motor_state, 0);
    lv_subject_set_max_value_int(&temp_motor_state, 2);
    lv_subject_init_int(&temp_fet_state, 0);
    lv_subject_set_min_value_int(&temp_fet_state, 0);
    lv_subject_set_max_value_int(&temp_fet_state, 2);
    lv_subject_init_int(&temp_motor_power_percent, 100);
    lv_subject_set_min_value_int(&temp_motor_power_percent, 0);
    lv_subject_set_max_value_int(&temp_motor_power_percent, 100);
    lv_subject_init_int(&temp_fet_power_percent, 100);
    lv_subject_set_min_value_int(&temp_fet_power_percent, 0);
    lv_subject_set_max_value_int(&temp_fet_power_percent, 100);
    lv_subject_init_int(&thermal_state, 0);
    lv_subject_set_min_value_int(&thermal_state, 0);
    lv_subject_set_max_value_int(&thermal_state, 2);
    lv_subject_init_int(&thermal_power_percent, 100);
    lv_subject_set_min_value_int(&thermal_power_percent, 0);
    lv_subject_set_max_value_int(&thermal_power_percent, 100);
    lv_subject_init_int(&thermal_source, 0);
    lv_subject_set_min_value_int(&thermal_source, 0);
    lv_subject_set_max_value_int(&thermal_source, 2);
    lv_subject_init_int(&temp_limits_vesc, 0);
    lv_subject_set_min_value_int(&temp_limits_vesc, 0);
    lv_subject_set_max_value_int(&temp_limits_vesc, 1);
    lv_subject_init_float(&trip_km, 0);
    lv_subject_init_float(&trip_wh, 0);
    lv_subject_init_float(&trip_wh_regen, 0);
    lv_subject_init_float(&trip_wh_km, 0);
    lv_subject_init_int(&esc_motor_a, 0);
    lv_subject_init_int(&esc_battery_a, 0);
    static char ses_time_buf[UI_SUBJECT_STRING_LENGTH];
    static char ses_time_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&ses_time, ses_time_buf, ses_time_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "0:00:00");
    lv_subject_init_float(&ses_avg_kmh, 0);
    lv_subject_init_float(&ses_top_kmh, 0);
    lv_subject_init_float(&ses_peak_kw, 0);
    lv_subject_init_float(&ses_regen_kw, 0);
    lv_subject_init_int(&ses_max_motor, 0);
    lv_subject_init_int(&ses_max_fet, 0);
    lv_subject_init_float(&ses_min_volt, 0);
    static char vesc_uptime_buf[UI_SUBJECT_STRING_LENGTH];
    static char vesc_uptime_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&vesc_uptime, vesc_uptime_buf, vesc_uptime_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "0:00:00");
    lv_subject_init_float(&vesc_km, 0);
    lv_subject_init_float(&vesc_wh, 0);
    lv_subject_init_float(&vesc_wh_regen, 0);
    lv_subject_init_float(&vesc_wh_km, 0);
    lv_subject_init_int(&link_state, 0);
    lv_subject_set_min_value_int(&link_state, 0);
    lv_subject_set_max_value_int(&link_state, 3);
    lv_subject_init_int(&veh_moving, 0);
    lv_subject_set_min_value_int(&veh_moving, 0);
    lv_subject_set_max_value_int(&veh_moving, 1);
    lv_subject_init_int(&periph_headlight, 0);
    lv_subject_set_min_value_int(&periph_headlight, 0);
    lv_subject_set_max_value_int(&periph_headlight, 1);
    lv_subject_init_int(&periph_taillight, 0);
    lv_subject_set_min_value_int(&periph_taillight, 0);
    lv_subject_set_max_value_int(&periph_taillight, 1);
    lv_subject_init_int(&periph_breaklight, 0);
    lv_subject_set_min_value_int(&periph_breaklight, 0);
    lv_subject_set_max_value_int(&periph_breaklight, 1);
    lv_subject_init_int(&periph_turnsignal, 0);
    lv_subject_set_min_value_int(&periph_turnsignal, -1);
    lv_subject_set_max_value_int(&periph_turnsignal, 2);
    lv_subject_init_int(&periph_lights_enabled, 0);
    lv_subject_set_min_value_int(&periph_lights_enabled, 0);
    lv_subject_set_max_value_int(&periph_lights_enabled, 1);
    lv_subject_init_int(&periph_breaklight_enabled, 0);
    lv_subject_set_min_value_int(&periph_breaklight_enabled, 0);
    lv_subject_set_max_value_int(&periph_breaklight_enabled, 1);
    lv_subject_init_int(&ui_speed_unit, 1);
    lv_subject_init_int(&ui_page, 0);
    lv_subject_set_min_value_int(&ui_page, 0);
    lv_subject_set_max_value_int(&ui_page, 4);
    lv_subject_init_int(&ui_stats_page, 0);
    lv_subject_set_min_value_int(&ui_stats_page, 0);
    lv_subject_set_max_value_int(&ui_stats_page, 2);
    lv_subject_init_int(&ui_set_page, 0);
    lv_subject_set_min_value_int(&ui_set_page, 0);
    lv_subject_set_max_value_int(&ui_set_page, 5);
    lv_subject_init_int(&ui_set_look, 0);
    lv_subject_set_min_value_int(&ui_set_look, 0);
    lv_subject_set_max_value_int(&ui_set_look, 6);
    lv_subject_init_int(&set_speed_scale, 80);
    lv_subject_set_min_value_int(&set_speed_scale, 10);
    lv_subject_set_max_value_int(&set_speed_scale, 200);
    lv_subject_init_int(&set_power_scale, 6000);
    lv_subject_set_min_value_int(&set_power_scale, 500);
    lv_subject_set_max_value_int(&set_power_scale, 30000);
    lv_subject_init_int(&set_regen_scale, 2000);
    lv_subject_set_min_value_int(&set_regen_scale, 100);
    lv_subject_set_max_value_int(&set_regen_scale, 10000);
    lv_subject_init_int(&set_motor_warn, 80);
    lv_subject_set_min_value_int(&set_motor_warn, 40);
    lv_subject_set_max_value_int(&set_motor_warn, 150);
    lv_subject_init_int(&set_motor_max, 100);
    lv_subject_set_min_value_int(&set_motor_max, 40);
    lv_subject_set_max_value_int(&set_motor_max, 150);
    lv_subject_init_int(&set_fet_warn, 70);
    lv_subject_set_min_value_int(&set_fet_warn, 40);
    lv_subject_set_max_value_int(&set_fet_warn, 110);
    lv_subject_init_int(&set_fet_max, 85);
    lv_subject_set_min_value_int(&set_fet_max, 40);
    lv_subject_set_max_value_int(&set_fet_max, 110);
    lv_subject_init_int(&set_vesc_can_id, 0);
    lv_subject_set_min_value_int(&set_vesc_can_id, 0);
    lv_subject_set_max_value_int(&set_vesc_can_id, 253);
    lv_subject_init_int(&set_prof0_motor, 35);
    lv_subject_set_min_value_int(&set_prof0_motor, 10);
    lv_subject_set_max_value_int(&set_prof0_motor, 100);
    lv_subject_init_int(&set_prof0_brake, 50);
    lv_subject_set_min_value_int(&set_prof0_brake, 0);
    lv_subject_set_max_value_int(&set_prof0_brake, 100);
    lv_subject_init_int(&set_prof1_motor, 60);
    lv_subject_set_min_value_int(&set_prof1_motor, 10);
    lv_subject_set_max_value_int(&set_prof1_motor, 100);
    lv_subject_init_int(&set_prof1_brake, 75);
    lv_subject_set_min_value_int(&set_prof1_brake, 0);
    lv_subject_set_max_value_int(&set_prof1_brake, 100);
    lv_subject_init_int(&set_prof2_motor, 85);
    lv_subject_set_min_value_int(&set_prof2_motor, 10);
    lv_subject_set_max_value_int(&set_prof2_motor, 100);
    lv_subject_init_int(&set_prof2_brake, 100);
    lv_subject_set_min_value_int(&set_prof2_brake, 0);
    lv_subject_set_max_value_int(&set_prof2_brake, 100);
    lv_subject_init_int(&set_prof3_motor, 100);
    lv_subject_set_min_value_int(&set_prof3_motor, 10);
    lv_subject_set_max_value_int(&set_prof3_motor, 100);
    lv_subject_init_int(&set_prof3_brake, 100);
    lv_subject_set_min_value_int(&set_prof3_brake, 0);
    lv_subject_set_max_value_int(&set_prof3_brake, 100);
    lv_subject_init_int(&set_prof_default, 4);
    lv_subject_set_min_value_int(&set_prof_default, 0);
    lv_subject_set_max_value_int(&set_prof_default, 4);
    lv_subject_init_int(&ui_prof_sel, 2);
    lv_subject_set_min_value_int(&ui_prof_sel, 0);
    lv_subject_set_max_value_int(&ui_prof_sel, 3);
    lv_subject_init_int(&vesc_prof_active, -2);
    lv_subject_set_min_value_int(&vesc_prof_active, -2);
    lv_subject_set_max_value_int(&vesc_prof_active, 3);
    lv_subject_init_int(&vesc_prof_cmd, 0);
    lv_subject_set_min_value_int(&vesc_prof_cmd, 0);
    lv_subject_set_max_value_int(&vesc_prof_cmd, 2);
    lv_subject_init_int(&vesc_prof_set_state, 0);
    lv_subject_set_min_value_int(&vesc_prof_set_state, 0);
    lv_subject_set_max_value_int(&vesc_prof_set_state, 6);
    lv_subject_init_int(&vesc_prof_def_state, 0);
    lv_subject_set_min_value_int(&vesc_prof_def_state, 0);
    lv_subject_set_max_value_int(&vesc_prof_def_state, 6);
    lv_subject_init_int(&set_wled_enabled, 1);
    lv_subject_set_min_value_int(&set_wled_enabled, 0);
    lv_subject_set_max_value_int(&set_wled_enabled, 1);
    lv_subject_init_int(&set_wled_channel, 0);
    lv_subject_set_min_value_int(&set_wled_channel, 0);
    lv_subject_set_max_value_int(&set_wled_channel, 14);
    lv_subject_init_int(&set_auto_enabled, 1);
    lv_subject_set_min_value_int(&set_auto_enabled, 0);
    lv_subject_set_max_value_int(&set_auto_enabled, 1);
    lv_subject_init_int(&set_auto_fast_kmh, 40);
    lv_subject_set_min_value_int(&set_auto_fast_kmh, 10);
    lv_subject_set_max_value_int(&set_auto_fast_kmh, 150);
    lv_subject_init_int(&set_auto_regen_w, 300);
    lv_subject_set_min_value_int(&set_auto_regen_w, 50);
    lv_subject_set_max_value_int(&set_auto_regen_w, 5000);
    lv_subject_init_int(&set_auto_idle_s, 5);
    lv_subject_set_min_value_int(&set_auto_idle_s, 1);
    lv_subject_set_max_value_int(&set_auto_idle_s, 120);
    lv_subject_init_int(&set_auto_speed_bri, 0);
    lv_subject_set_min_value_int(&set_auto_speed_bri, 0);
    lv_subject_set_max_value_int(&set_auto_speed_bri, 1);
    lv_subject_init_int(&set_auto_idle_en, 1);
    lv_subject_set_min_value_int(&set_auto_idle_en, 0);
    lv_subject_set_max_value_int(&set_auto_idle_en, 1);
    lv_subject_init_int(&set_auto_idle_preset, 1);
    lv_subject_set_min_value_int(&set_auto_idle_preset, 0);
    lv_subject_set_max_value_int(&set_auto_idle_preset, 16);
    lv_subject_init_int(&set_auto_idle_bri, 3);
    lv_subject_set_min_value_int(&set_auto_idle_bri, 0);
    lv_subject_set_max_value_int(&set_auto_idle_bri, 11);
    lv_subject_init_int(&set_auto_riding_en, 1);
    lv_subject_set_min_value_int(&set_auto_riding_en, 0);
    lv_subject_set_max_value_int(&set_auto_riding_en, 1);
    lv_subject_init_int(&set_auto_riding_preset, 2);
    lv_subject_set_min_value_int(&set_auto_riding_preset, 0);
    lv_subject_set_max_value_int(&set_auto_riding_preset, 16);
    lv_subject_init_int(&set_auto_riding_bri, 6);
    lv_subject_set_min_value_int(&set_auto_riding_bri, 0);
    lv_subject_set_max_value_int(&set_auto_riding_bri, 11);
    lv_subject_init_int(&set_auto_fast_en, 1);
    lv_subject_set_min_value_int(&set_auto_fast_en, 0);
    lv_subject_set_max_value_int(&set_auto_fast_en, 1);
    lv_subject_init_int(&set_auto_fast_preset, 3);
    lv_subject_set_min_value_int(&set_auto_fast_preset, 0);
    lv_subject_set_max_value_int(&set_auto_fast_preset, 16);
    lv_subject_init_int(&set_auto_fast_bri, 10);
    lv_subject_set_min_value_int(&set_auto_fast_bri, 0);
    lv_subject_set_max_value_int(&set_auto_fast_bri, 11);
    lv_subject_init_int(&set_auto_regen_en, 1);
    lv_subject_set_min_value_int(&set_auto_regen_en, 0);
    lv_subject_set_max_value_int(&set_auto_regen_en, 1);
    lv_subject_init_int(&set_auto_regen_preset, 4);
    lv_subject_set_min_value_int(&set_auto_regen_preset, 0);
    lv_subject_set_max_value_int(&set_auto_regen_preset, 16);
    lv_subject_init_int(&set_auto_regen_bri, 8);
    lv_subject_set_min_value_int(&set_auto_regen_bri, 0);
    lv_subject_set_max_value_int(&set_auto_regen_bri, 11);
    lv_subject_init_int(&set_auto_hot_en, 1);
    lv_subject_set_min_value_int(&set_auto_hot_en, 0);
    lv_subject_set_max_value_int(&set_auto_hot_en, 1);
    lv_subject_init_int(&set_auto_hot_preset, 5);
    lv_subject_set_min_value_int(&set_auto_hot_preset, 0);
    lv_subject_set_max_value_int(&set_auto_hot_preset, 16);
    lv_subject_init_int(&set_auto_hot_bri, 10);
    lv_subject_set_min_value_int(&set_auto_hot_bri, 0);
    lv_subject_set_max_value_int(&set_auto_hot_bri, 11);
    lv_subject_init_int(&set_auto_lost_en, 1);
    lv_subject_set_min_value_int(&set_auto_lost_en, 0);
    lv_subject_set_max_value_int(&set_auto_lost_en, 1);
    lv_subject_init_int(&set_auto_lost_preset, 0);
    lv_subject_set_min_value_int(&set_auto_lost_preset, 0);
    lv_subject_set_max_value_int(&set_auto_lost_preset, 16);
    lv_subject_init_int(&set_auto_lost_bri, 2);
    lv_subject_set_min_value_int(&set_auto_lost_bri, 0);
    lv_subject_set_max_value_int(&set_auto_lost_bri, 11);
    lv_subject_init_int(&set_auto_fault_en, 1);
    lv_subject_set_min_value_int(&set_auto_fault_en, 0);
    lv_subject_set_max_value_int(&set_auto_fault_en, 1);
    lv_subject_init_int(&set_auto_fault_preset, 6);
    lv_subject_set_min_value_int(&set_auto_fault_preset, 0);
    lv_subject_set_max_value_int(&set_auto_fault_preset, 16);
    lv_subject_init_int(&set_auto_fault_bri, 10);
    lv_subject_set_min_value_int(&set_auto_fault_bri, 0);
    lv_subject_set_max_value_int(&set_auto_fault_bri, 11);
    static char wled_mac_buf[UI_SUBJECT_STRING_LENGTH];
    static char wled_mac_prev_buf[UI_SUBJECT_STRING_LENGTH];
    lv_subject_init_string(&wled_mac, wled_mac_buf, wled_mac_prev_buf,
                           UI_SUBJECT_STRING_LENGTH, "--:--:--:--:--:--");
    lv_subject_init_int(&wled_state, 7);
    lv_subject_set_min_value_int(&wled_state, 0);
    lv_subject_set_max_value_int(&wled_state, 7);
    lv_subject_init_int(&wled_power, 1);
    lv_subject_set_min_value_int(&wled_power, 0);
    lv_subject_set_max_value_int(&wled_power, 1);
    lv_subject_init_int(&wled_bri, 5);
    lv_subject_set_min_value_int(&wled_bri, 1);
    lv_subject_set_max_value_int(&wled_bri, 10);
    lv_subject_init_int(&wled_test, 0);
    lv_subject_set_min_value_int(&wled_test, 0);
    lv_subject_set_max_value_int(&wled_test, 7);

    /*----------------
     * Translations
     *----------------*/

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&manrope_l40, "manrope_l40");
    check_font(&manrope_r28, "manrope_r28");
    check_font(&manrope_r24, "manrope_r24");
    check_font(&manrope_r20, "manrope_r20");
    check_font(&manrope_r18, "manrope_r18");
    check_font(&manrope_sb24, "manrope_sb24");
    check_font(&crixus_italic_md, "crixus_italic_md");
    check_font(&crixus_italic_lg, "crixus_italic_lg");
    check_font(&crixus_italic_xxl, "crixus_italic_xxl");
    check_font(&crixus_italic_3xl, "crixus_italic_3xl");
    check_font(&chakra_bi_xl, "chakra_bi_xl");
    check_font(&chakra_bi_lg, "chakra_bi_lg");
    check_font(&chakra_sb_md, "chakra_sb_md");
    check_font(&michroma_lg, "michroma_lg");
    check_font(&michroma_md, "michroma_md");
    check_font(&mono_xl, "mono_xl");
    check_font(&mono_lg, "mono_lg");
    check_font(&mono_md, "mono_md");
    check_font(&exo2_black_30, "exo2_black_30");
    check_font(&exo2_black_28, "exo2_black_28");
    check_font(&exo2_bold_18, "exo2_bold_18");
    check_font(&exo2_bold_16, "exo2_bold_16");
    check_font(&exo2_bold_13, "exo2_bold_13");
    check_font(&mono_sm, "mono_sm");
    check_font(&jp_md, "jp_md");
    check_font(&jp_lg, "jp_lg");
    check_font(&hero_crixus, "hero_crixus");
    check_font(&hero_chakra, "hero_chakra");
    check_font(&hero_michroma, "hero_michroma");
    check_font(&hero_mono, "hero_mono");
    check_font(&hero_exo_xl, "hero_exo_xl");
    check_font(&hero_exo, "hero_exo");
    check_font(&stamp_md, "stamp_md");

    /* Register fonts */
    lv_xml_register_font(NULL, "manrope_l40", manrope_l40);
    lv_xml_register_font(NULL, "manrope_r28", manrope_r28);
    lv_xml_register_font(NULL, "manrope_r24", manrope_r24);
    lv_xml_register_font(NULL, "manrope_r20", manrope_r20);
    lv_xml_register_font(NULL, "manrope_r18", manrope_r18);
    lv_xml_register_font(NULL, "manrope_sb24", manrope_sb24);
    lv_xml_register_font(NULL, "crixus_italic_md", crixus_italic_md);
    lv_xml_register_font(NULL, "crixus_italic_lg", crixus_italic_lg);
    lv_xml_register_font(NULL, "crixus_italic_xxl", crixus_italic_xxl);
    lv_xml_register_font(NULL, "crixus_italic_3xl", crixus_italic_3xl);
    lv_xml_register_font(NULL, "chakra_bi_xl", chakra_bi_xl);
    lv_xml_register_font(NULL, "chakra_bi_lg", chakra_bi_lg);
    lv_xml_register_font(NULL, "chakra_sb_md", chakra_sb_md);
    lv_xml_register_font(NULL, "michroma_lg", michroma_lg);
    lv_xml_register_font(NULL, "michroma_md", michroma_md);
    lv_xml_register_font(NULL, "mono_xl", mono_xl);
    lv_xml_register_font(NULL, "mono_lg", mono_lg);
    lv_xml_register_font(NULL, "mono_md", mono_md);
    lv_xml_register_font(NULL, "exo2_black_30", exo2_black_30);
    lv_xml_register_font(NULL, "exo2_black_28", exo2_black_28);
    lv_xml_register_font(NULL, "exo2_bold_18", exo2_bold_18);
    lv_xml_register_font(NULL, "exo2_bold_16", exo2_bold_16);
    lv_xml_register_font(NULL, "exo2_bold_13", exo2_bold_13);
    lv_xml_register_font(NULL, "mono_sm", mono_sm);
    lv_xml_register_font(NULL, "jp_md", jp_md);
    lv_xml_register_font(NULL, "jp_lg", jp_lg);
    lv_xml_register_font(NULL, "hero_crixus", hero_crixus);
    lv_xml_register_font(NULL, "hero_chakra", hero_chakra);
    lv_xml_register_font(NULL, "hero_michroma", hero_michroma);
    lv_xml_register_font(NULL, "hero_mono", hero_mono);
    lv_xml_register_font(NULL, "hero_exo_xl", hero_exo_xl);
    lv_xml_register_font(NULL, "hero_exo", hero_exo);
    lv_xml_register_font(NULL, "stamp_md", stamp_md);

    /* Register subjects */
    lv_xml_register_subject(NULL, "bat_voltage", &bat_voltage);
    lv_xml_register_subject(NULL, "bat_cells", &bat_cells);
    lv_xml_register_subject(NULL, "bat_cell_voltage_min", &bat_cell_voltage_min);
    lv_xml_register_subject(NULL, "bat_cell_voltage_max", &bat_cell_voltage_max);
    lv_xml_register_subject(NULL, "bat_cell_voltage_diff", &bat_cell_voltage_diff);
    lv_xml_register_subject(NULL, "bat_soc_percent", &bat_soc_percent);
    lv_xml_register_subject(NULL, "bat_soc_state", &bat_soc_state);
    lv_xml_register_subject(NULL, "bms_present", &bms_present);
    lv_xml_register_subject(NULL, "bms_min_state", &bms_min_state);
    lv_xml_register_subject(NULL, "bms_delta_state", &bms_delta_state);
    lv_xml_register_subject(NULL, "bms_bal_state", &bms_bal_state);
    lv_xml_register_subject(NULL, "bms_t_pack", &bms_t_pack);
    lv_xml_register_subject(NULL, "bms_t_amps", &bms_t_amps);
    lv_xml_register_subject(NULL, "bms_t_soc", &bms_t_soc);
    lv_xml_register_subject(NULL, "bms_t_soh", &bms_t_soh);
    lv_xml_register_subject(NULL, "bms_t_min", &bms_t_min);
    lv_xml_register_subject(NULL, "bms_t_max", &bms_t_max);
    lv_xml_register_subject(NULL, "bms_t_delta", &bms_t_delta);
    lv_xml_register_subject(NULL, "bms_t_hot", &bms_t_hot);
    lv_xml_register_subject(NULL, "bms_t_bal", &bms_t_bal);
    lv_xml_register_subject(NULL, "bms_t_cells", &bms_t_cells);
    lv_xml_register_subject(NULL, "bms_t_range", &bms_t_range);
    lv_xml_register_subject(NULL, "bms_t_temps", &bms_t_temps);
    lv_xml_register_subject(NULL, "bms_t_status", &bms_t_status);
    lv_xml_register_subject(NULL, "speed_ms", &speed_ms);
    lv_xml_register_subject(NULL, "speed_kmh", &speed_kmh);
    lv_xml_register_subject(NULL, "speed_mph", &speed_mph);
    lv_xml_register_subject(NULL, "speed_percent", &speed_percent);
    lv_xml_register_subject(NULL, "speed_wide_ms", &speed_wide_ms);
    lv_xml_register_subject(NULL, "speed_wide_kmh", &speed_wide_kmh);
    lv_xml_register_subject(NULL, "speed_wide_mph", &speed_wide_mph);
    lv_xml_register_subject(NULL, "esc_power_watt", &esc_power_watt);
    lv_xml_register_subject(NULL, "esc_power_kw", &esc_power_kw);
    lv_xml_register_subject(NULL, "esc_power_percent", &esc_power_percent);
    lv_xml_register_subject(NULL, "esc_regen_percent", &esc_regen_percent);
    lv_xml_register_subject(NULL, "esc_power_state", &esc_power_state);
    lv_xml_register_subject(NULL, "esc_duty_percent", &esc_duty_percent);
    lv_xml_register_subject(NULL, "esc_duty_state", &esc_duty_state);
    lv_xml_register_subject(NULL, "esc_fault", &esc_fault);
    lv_xml_register_subject(NULL, "temp_motor", &temp_motor);
    lv_xml_register_subject(NULL, "temp_fet", &temp_fet);
    lv_xml_register_subject(NULL, "temp_motor_percent", &temp_motor_percent);
    lv_xml_register_subject(NULL, "temp_fet_percent", &temp_fet_percent);
    lv_xml_register_subject(NULL, "temp_motor_state", &temp_motor_state);
    lv_xml_register_subject(NULL, "temp_fet_state", &temp_fet_state);
    lv_xml_register_subject(NULL, "temp_motor_power_percent", &temp_motor_power_percent);
    lv_xml_register_subject(NULL, "temp_fet_power_percent", &temp_fet_power_percent);
    lv_xml_register_subject(NULL, "thermal_state", &thermal_state);
    lv_xml_register_subject(NULL, "thermal_power_percent", &thermal_power_percent);
    lv_xml_register_subject(NULL, "thermal_source", &thermal_source);
    lv_xml_register_subject(NULL, "temp_limits_vesc", &temp_limits_vesc);
    lv_xml_register_subject(NULL, "trip_km", &trip_km);
    lv_xml_register_subject(NULL, "trip_wh", &trip_wh);
    lv_xml_register_subject(NULL, "trip_wh_regen", &trip_wh_regen);
    lv_xml_register_subject(NULL, "trip_wh_km", &trip_wh_km);
    lv_xml_register_subject(NULL, "esc_motor_a", &esc_motor_a);
    lv_xml_register_subject(NULL, "esc_battery_a", &esc_battery_a);
    lv_xml_register_subject(NULL, "ses_time", &ses_time);
    lv_xml_register_subject(NULL, "ses_avg_kmh", &ses_avg_kmh);
    lv_xml_register_subject(NULL, "ses_top_kmh", &ses_top_kmh);
    lv_xml_register_subject(NULL, "ses_peak_kw", &ses_peak_kw);
    lv_xml_register_subject(NULL, "ses_regen_kw", &ses_regen_kw);
    lv_xml_register_subject(NULL, "ses_max_motor", &ses_max_motor);
    lv_xml_register_subject(NULL, "ses_max_fet", &ses_max_fet);
    lv_xml_register_subject(NULL, "ses_min_volt", &ses_min_volt);
    lv_xml_register_subject(NULL, "vesc_uptime", &vesc_uptime);
    lv_xml_register_subject(NULL, "vesc_km", &vesc_km);
    lv_xml_register_subject(NULL, "vesc_wh", &vesc_wh);
    lv_xml_register_subject(NULL, "vesc_wh_regen", &vesc_wh_regen);
    lv_xml_register_subject(NULL, "vesc_wh_km", &vesc_wh_km);
    lv_xml_register_subject(NULL, "link_state", &link_state);
    lv_xml_register_subject(NULL, "veh_moving", &veh_moving);
    lv_xml_register_subject(NULL, "periph_headlight", &periph_headlight);
    lv_xml_register_subject(NULL, "periph_taillight", &periph_taillight);
    lv_xml_register_subject(NULL, "periph_breaklight", &periph_breaklight);
    lv_xml_register_subject(NULL, "periph_turnsignal", &periph_turnsignal);
    lv_xml_register_subject(NULL, "periph_lights_enabled", &periph_lights_enabled);
    lv_xml_register_subject(NULL, "periph_breaklight_enabled", &periph_breaklight_enabled);
    lv_xml_register_subject(NULL, "ui_speed_unit", &ui_speed_unit);
    lv_xml_register_subject(NULL, "ui_page", &ui_page);
    lv_xml_register_subject(NULL, "ui_stats_page", &ui_stats_page);
    lv_xml_register_subject(NULL, "ui_set_page", &ui_set_page);
    lv_xml_register_subject(NULL, "ui_set_look", &ui_set_look);
    lv_xml_register_subject(NULL, "set_speed_scale", &set_speed_scale);
    lv_xml_register_subject(NULL, "set_power_scale", &set_power_scale);
    lv_xml_register_subject(NULL, "set_regen_scale", &set_regen_scale);
    lv_xml_register_subject(NULL, "set_motor_warn", &set_motor_warn);
    lv_xml_register_subject(NULL, "set_motor_max", &set_motor_max);
    lv_xml_register_subject(NULL, "set_fet_warn", &set_fet_warn);
    lv_xml_register_subject(NULL, "set_fet_max", &set_fet_max);
    lv_xml_register_subject(NULL, "set_vesc_can_id", &set_vesc_can_id);
    lv_xml_register_subject(NULL, "set_prof0_motor", &set_prof0_motor);
    lv_xml_register_subject(NULL, "set_prof0_brake", &set_prof0_brake);
    lv_xml_register_subject(NULL, "set_prof1_motor", &set_prof1_motor);
    lv_xml_register_subject(NULL, "set_prof1_brake", &set_prof1_brake);
    lv_xml_register_subject(NULL, "set_prof2_motor", &set_prof2_motor);
    lv_xml_register_subject(NULL, "set_prof2_brake", &set_prof2_brake);
    lv_xml_register_subject(NULL, "set_prof3_motor", &set_prof3_motor);
    lv_xml_register_subject(NULL, "set_prof3_brake", &set_prof3_brake);
    lv_xml_register_subject(NULL, "set_prof_default", &set_prof_default);
    lv_xml_register_subject(NULL, "ui_prof_sel", &ui_prof_sel);
    lv_xml_register_subject(NULL, "vesc_prof_active", &vesc_prof_active);
    lv_xml_register_subject(NULL, "vesc_prof_cmd", &vesc_prof_cmd);
    lv_xml_register_subject(NULL, "vesc_prof_set_state", &vesc_prof_set_state);
    lv_xml_register_subject(NULL, "vesc_prof_def_state", &vesc_prof_def_state);
    lv_xml_register_subject(NULL, "set_wled_enabled", &set_wled_enabled);
    lv_xml_register_subject(NULL, "set_wled_channel", &set_wled_channel);
    lv_xml_register_subject(NULL, "set_auto_enabled", &set_auto_enabled);
    lv_xml_register_subject(NULL, "set_auto_fast_kmh", &set_auto_fast_kmh);
    lv_xml_register_subject(NULL, "set_auto_regen_w", &set_auto_regen_w);
    lv_xml_register_subject(NULL, "set_auto_idle_s", &set_auto_idle_s);
    lv_xml_register_subject(NULL, "set_auto_speed_bri", &set_auto_speed_bri);
    lv_xml_register_subject(NULL, "set_auto_idle_en", &set_auto_idle_en);
    lv_xml_register_subject(NULL, "set_auto_idle_preset", &set_auto_idle_preset);
    lv_xml_register_subject(NULL, "set_auto_idle_bri", &set_auto_idle_bri);
    lv_xml_register_subject(NULL, "set_auto_riding_en", &set_auto_riding_en);
    lv_xml_register_subject(NULL, "set_auto_riding_preset", &set_auto_riding_preset);
    lv_xml_register_subject(NULL, "set_auto_riding_bri", &set_auto_riding_bri);
    lv_xml_register_subject(NULL, "set_auto_fast_en", &set_auto_fast_en);
    lv_xml_register_subject(NULL, "set_auto_fast_preset", &set_auto_fast_preset);
    lv_xml_register_subject(NULL, "set_auto_fast_bri", &set_auto_fast_bri);
    lv_xml_register_subject(NULL, "set_auto_regen_en", &set_auto_regen_en);
    lv_xml_register_subject(NULL, "set_auto_regen_preset", &set_auto_regen_preset);
    lv_xml_register_subject(NULL, "set_auto_regen_bri", &set_auto_regen_bri);
    lv_xml_register_subject(NULL, "set_auto_hot_en", &set_auto_hot_en);
    lv_xml_register_subject(NULL, "set_auto_hot_preset", &set_auto_hot_preset);
    lv_xml_register_subject(NULL, "set_auto_hot_bri", &set_auto_hot_bri);
    lv_xml_register_subject(NULL, "set_auto_lost_en", &set_auto_lost_en);
    lv_xml_register_subject(NULL, "set_auto_lost_preset", &set_auto_lost_preset);
    lv_xml_register_subject(NULL, "set_auto_lost_bri", &set_auto_lost_bri);
    lv_xml_register_subject(NULL, "set_auto_fault_en", &set_auto_fault_en);
    lv_xml_register_subject(NULL, "set_auto_fault_preset", &set_auto_fault_preset);
    lv_xml_register_subject(NULL, "set_auto_fault_bri", &set_auto_fault_bri);
    lv_xml_register_subject(NULL, "wled_mac", &wled_mac);
    lv_xml_register_subject(NULL, "wled_state", &wled_state);
    lv_xml_register_subject(NULL, "wled_power", &wled_power);
    lv_xml_register_subject(NULL, "wled_bri", &wled_bri);
    lv_xml_register_subject(NULL, "wled_test", &wled_test);

    /* Register callbacks */

    /* Register easing callbacks */

    /* Register images */
    lv_xml_register_image(NULL, "yaiba_logo", yaiba_logo);
    lv_xml_register_image(NULL, "yaiba_logo_black", yaiba_logo_black);
    lv_xml_register_image(NULL, "hazard_stripe", hazard_stripe);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
    /* Create all the permanent screens first so that they can reference each other */
    dashboards = lv_obj_create(NULL);
    settings_screen = lv_obj_create(NULL);
    stats = lv_obj_create(NULL);

    dashboards_create();
    settings_screen_create();
    stats_create();
#endif
}

void ui_set_target(uint32_t target)
{
    ui_target = target;
}

uint32_t ui_get_target(void)
{
    return ui_target;
}

bool ui_check_target(uint32_t target)
{
    return (ui_target & target) ? true : false;
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}