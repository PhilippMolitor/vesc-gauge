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
  speed_kmh=48 speed_ms=13 speed_mph=30
  esc_power_watt=2100 esc_power_kw=2.1 esc_power_percent=35 esc_regen_percent=0 esc_power_state=0
  esc_duty_percent=38 esc_duty_state=0 esc_fault=0
  bat_voltage=71.4 bat_soc_percent=72 bat_soc_state=2
  temp_motor=58 temp_motor_percent=58 temp_motor_state=0
  temp_fet=41 temp_fet_percent=48 temp_fet_state=0
  trip_km=12.4 trip_wh=318 trip_wh_regen=41 trip_wh_km=22.3
)

# shot <name> <xml path relative to lib/ui> [subject=value ...]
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
  lvglpro screenshot lib/ui "$xml" --plain -y --out "$OUT/$name.png" "${args[@]}" >"$OUT/$name.log" 2>&1 \
    || { echo "failed: $name (see $OUT/$name.log)"; return 1; }
}

DASH=screens/dashboards.xml

# Pocket bike page, through the dashboards screen so overlays and page dots show.
shot pocket-standing   $DASH speed_kmh=0 speed_ms=0 speed_mph=0 esc_power_watt=0 esc_power_kw=0 esc_power_percent=0 esc_duty_percent=0
shot pocket-riding     $DASH
shot pocket-full-power $DASH speed_kmh=142 speed_ms=39 speed_mph=88 esc_power_watt=11800 esc_power_kw=11.8 esc_power_percent=98 esc_power_state=2 bat_soc_percent=41 bat_soc_state=1 bat_voltage=66.2
shot pocket-regen      $DASH speed_kmh=54 speed_ms=15 speed_mph=34 esc_power_watt=-1600 esc_power_kw=-1.6 esc_power_percent=0 esc_regen_percent=70 esc_power_state=-1
shot pocket-hot        $DASH temp_motor=104 temp_motor_percent=100 temp_motor_state=2 temp_fet=79 temp_fet_percent=93 temp_fet_state=1
shot pocket-low-bat    $DASH bat_soc_percent=9 bat_soc_state=0 bat_voltage=60.8
shot pocket-fault      $DASH esc_fault=7
shot pocket-link-lost  $DASH link_state=3
shot pocket-mph        $DASH ui_speed_unit=2

# Other pages, rendered on their own.
shot trip              components/dashboards/dash_trip.xml
shot temps             components/dashboards/dash_temps.xml
shot temps-hot         components/dashboards/dash_temps.xml temp_motor=104 temp_motor_percent=100 temp_motor_state=2 temp_fet=79 temp_fet_percent=93 temp_fet_state=1 esc_duty_percent=97 esc_duty_state=2
shot minimal           components/dashboards/dash_minimal.xml speed_kmh=87

# Settings: the entry page in both lock states, the top of the settings screen, and its rows.
shot settings-entry        components/dashboards/dash_settings.xml veh_moving=0
shot settings-entry-locked components/dashboards/dash_settings.xml veh_moving=1
shot settings              screens/settings_screen.xml wled_mac=A0:B1:C2:D3:E4:F5 wled_state=1
shot settings-look         components/settings/set_look.xml
shot settings-stepper      components/settings/set_stepper.xml

# Boot screen halfway through its animation.
shot boot-red          screens/boot_red.xml

echo "done: $OUT"
