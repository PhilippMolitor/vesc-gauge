#!/usr/bin/env bash
# Renders every screen and dashboard page in the states it can show, to build/shots/*.png.
# Each shot is one LVGL Pro CLI command (the Community licence allows 250 a day).
# Usage: scripts/ui-shots.sh [name-filter]   e.g. scripts/ui-shots.sh pocket
set -euo pipefail

cd "$(dirname "$0")/.."
OUT=build/shots
mkdir -p "$OUT"
FILTER="${1:-}"

# A rider on the move with a healthy link: the base every case starts from.
BASE=(
  link_state=1 ui_speed_unit=1 ui_page=0
  speed_kmh=48 speed_ms=13 speed_mph=30 speed_percent=60 veh_moving=1
  esc_power_watt=2100 esc_power_kw=2.1 esc_power_percent=35 esc_regen_percent=0 esc_power_state=0
  esc_duty_percent=38 esc_duty_state=0 esc_fault=0
  bat_voltage=71.4 bat_soc_percent=72 bat_soc_state=2
  temp_motor=58 temp_motor_percent=58 temp_motor_state=0
  temp_fet=41 temp_fet_percent=48 temp_fet_state=0
  temp_motor_power_percent=100 temp_fet_power_percent=100 thermal_state=0 thermal_power_percent=100 thermal_source=0
  trip_km=12.4 trip_wh=318 trip_wh_regen=41 trip_wh_km=22.3 esc_motor_a=86 esc_battery_a=29
  ses_time=0:23:41 ses_avg_kmh=31.4 ses_top_kmh=96 ses_peak_kw=11.6 ses_regen_kw=1.9 ses_max_motor=84 ses_max_fet=57 ses_min_volt=63.8
  vesc_uptime=0:31:07 vesc_km=18.5 vesc_wh=402 vesc_wh_regen=39 vesc_wh_km=19.6
  speed_wide_ms=0 speed_wide_kmh=0 speed_wide_mph=0
)

# shot <name> <xml path relative to src/ui> [subject=value ...]
shot() {
  local name="$1" xml="$2"
  shift 2
  if [[ -n "$FILTER" && "$name" != *"$FILTER"* ]]; then
    return 0
  fi
  local args=()
  for kv in "${BASE[@]}" "$@"; do
    args+=(--subject "$kv")
  done
  echo "shot: $name"
  lvglpro screenshot src/ui "$xml" --plain -y --out "$OUT/$name.png" "${args[@]}" >"$OUT/$name.log" 2>&1 \
    || { echo "failed: $name (see $OUT/$name.log)"; return 1; }
}

DASH=screens/dashboards.xml

# Pocket bike page, through the dashboards screen so overlays and page dots show.
shot pocket-standing   $DASH speed_kmh=0 speed_ms=0 speed_mph=0 esc_power_watt=0 esc_power_kw=0 esc_power_percent=0 esc_duty_percent=0
shot pocket-riding     $DASH
shot pocket-full-power $DASH speed_kmh=142 speed_ms=39 speed_mph=88 esc_power_watt=11800 esc_power_kw=11.8 esc_power_percent=98 esc_power_state=2 bat_soc_percent=41 bat_soc_state=1 bat_voltage=66.2
shot pocket-regen      $DASH speed_kmh=54 speed_ms=15 speed_mph=34 esc_power_watt=-1600 esc_power_kw=-1.6 esc_power_percent=0 esc_regen_percent=70 esc_power_state=-1
# Thermal alert: the VESC derating (amber band and rim), then cut off (red).
DERATE=(temp_motor=88 temp_motor_percent=74 temp_motor_state=1 temp_motor_power_percent=60 thermal_state=1 thermal_power_percent=60 thermal_source=1)
CUTOFF=(temp_motor=104 temp_motor_percent=100 temp_motor_state=2 temp_motor_power_percent=0 temp_fet=79 temp_fet_percent=93 temp_fet_state=1 temp_fet_power_percent=30 thermal_state=2 thermal_power_percent=0 thermal_source=1)
shot pocket-derating   $DASH "${DERATE[@]}"
shot pocket-esc-derating $DASH temp_fet=78 temp_fet_percent=80 temp_fet_state=1 temp_fet_power_percent=47 thermal_state=1 thermal_power_percent=47 thermal_source=2
shot pocket-hot        $DASH "${CUTOFF[@]}"
shot pocket-hot-fault  $DASH "${CUTOFF[@]}" esc_fault=5
shot pocket-low-bat    $DASH bat_soc_percent=9 bat_soc_state=0 bat_voltage=60.8
shot pocket-fault      $DASH esc_fault=7
shot pocket-link-lost  $DASH link_state=3
shot pocket-mph        $DASH ui_speed_unit=2

# The other gauge designs, rendered on their own.
FULL=(speed_kmh=142 speed_ms=39 speed_mph=88 speed_wide_kmh=1 speed_percent=100 esc_power_watt=11800 esc_power_kw=11.8 esc_power_percent=98 esc_power_state=2)
REGEN=(speed_kmh=54 speed_ms=15 speed_mph=34 speed_percent=67 esc_power_watt=-1600 esc_power_kw=-1.6 esc_power_percent=0 esc_regen_percent=70 esc_power_state=-1)
for d in hud ring terminal; do
  shot "$d"       components/dashboards/dash_$d.xml
  shot "$d-full"  components/dashboards/dash_$d.xml "${FULL[@]}"
  shot "$d-regen" components/dashboards/dash_$d.xml "${REGEN[@]}"
  shot "$d-derating" components/dashboards/dash_$d.xml "${DERATE[@]}"
  shot "$d-hot"   components/dashboards/dash_$d.xml "${CUTOFF[@]}"
  shot "$d-fault" components/dashboards/dash_$d.xml esc_fault=7 "${CUTOFF[@]}"
done

# Apex, the fifth gauge design: one or two digits at 290 px, three at 230 px, shift lights for power and regen.
for d in apex; do
  shot "$d"          components/dashboards/dash_$d.xml
  shot "$d-full"     components/dashboards/dash_$d.xml "${FULL[@]}"
  shot "$d-regen"    components/dashboards/dash_$d.xml "${REGEN[@]}"
  shot "$d-derating" components/dashboards/dash_$d.xml "${DERATE[@]}"
  shot "$d-hot"      components/dashboards/dash_$d.xml "${CUTOFF[@]}"
  shot "$d-fault"    components/dashboards/dash_$d.xml esc_fault=7 "${CUTOFF[@]}"
  shot "$d-low-bat"  components/dashboards/dash_$d.xml bat_soc_percent=9 bat_soc_state=0
  shot "$d-mph"      components/dashboards/dash_$d.xml ui_speed_unit=2
done

# Technical stats (swipe up from the gauges): the screen on its live page, both pages on their own.
shot stats             screens/stats.xml
shot stats-hot         components/stats/stats_live.xml temp_motor=104 temp_motor_percent=100 temp_motor_state=2 esc_duty_percent=97 esc_duty_state=2 esc_fault=7 link_state=2
shot stats-session     components/stats/stats_session.xml
# The BMS page. The bars are drawn in code (src/ui_bindings/bms_bindings.h), so a CLI shot shows the texts but
# not the bars: look at those in the simulator (docs/ui.md, Simulator).
BMS=(bms_present=1 bms_t_pack=71.4 bms_t_amps=29.4 bms_t_soc=72 bms_t_soh=98 bms_t_min=3.570 bms_t_max=3.574 bms_t_delta=4
  bms_t_hot=29° bms_t_bal=0 bms_t_cells=20 "bms_t_range=20 CELLS · 3570-3574 MV" "bms_t_temps=T 27° 28° 29° 28°" "bms_t_status=BMS 10 · OK")
shot stats-bms         components/stats/stats_bms.xml "${BMS[@]}"
shot stats-bms-weak    components/stats/stats_bms.xml "${BMS[@]}" bms_t_min=3.338 bms_t_delta=72 bms_t_bal=3 bms_min_state=2 bms_delta_state=1 bms_bal_state=3

# Settings (swipe down from the gauges while standing): the menu, then each page through ui_set_page.
SET=(veh_moving=0 vesc_prof_active=2 set_prof_default=1)
shot settings              screens/settings_screen.xml "${SET[@]}"
shot settings-wled         screens/settings_screen.xml "${SET[@]}" ui_set_page=1 wled_mac=A0:B1:C2:D3:E4:F5
shot settings-auto         screens/settings_screen.xml "${SET[@]}" ui_set_page=2 wled_state=1
shot settings-looks        screens/settings_screen.xml "${SET[@]}" ui_set_page=3 ui_set_look=5
shot settings-scales       screens/settings_screen.xml "${SET[@]}" ui_set_page=4
shot settings-vesc         screens/settings_screen.xml "${SET[@]}" ui_set_page=5 ui_prof_sel=2
# the VESC page in the states its buttons and markers can show
shot settings-vesc-custom  screens/settings_screen.xml veh_moving=0 ui_set_page=5 ui_prof_sel=0 vesc_prof_active=-1 set_prof_default=4
shot settings-vesc-unread  screens/settings_screen.xml veh_moving=0 ui_set_page=5 ui_prof_sel=3 vesc_prof_active=-2 set_prof_default=4 vesc_prof_set_state=4
shot settings-vesc-armed   screens/settings_screen.xml "${SET[@]}" ui_set_page=5 ui_prof_sel=1 vesc_prof_def_state=6
shot settings-vesc-working screens/settings_screen.xml "${SET[@]}" ui_set_page=5 ui_prof_sel=1 vesc_prof_set_state=1

# Boot screen halfway through its animation.
shot boot-red          screens/boot_red.xml

echo "done: $OUT"
