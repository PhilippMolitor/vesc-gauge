# UI

The LVGL Pro XML project, generated code, subjects, screens and the look. Entry point: `AGENTS.md`. Project: `lib/ui/`.

## The project

`lib/ui` is an LVGL Pro Editor project for LVGL 9.5 (`project.xml`: one target, 480 by 480, RGB565, radius 240).

| Path | Holds |
| --- | --- |
| `project.xml` | Targets and the LVGL version |
| `globals.xml` | Subjects, colours and other constants, shared styles, images, fonts |
| `screens/*.xml` | Screens: `boot`, `boot_red`, `dashboards`, `settings` |
| `components/*/` | Reusable parts: `gauge-atoms` (labels and readouts), `gauges` (whole gauge faces), `dashboards` (one page each), `settings` (rows) |
| `fonts/`, `images/` | Source TTF and PNG files and their converted `*_data.c` |
| `*_gen.c`, `*_gen.h`, `ui_gen.*`, `*.cmake` | Generated. Never edit (AGENTS.md, rule 4) |
| `ui.c`, `ui.h` | Hand-written entry: `ui_init` calls the generated `ui_init_gen` |

PlatformIO compiles `lib/ui` as a library; `ui.h` is included by `src/main.cpp`.

## Code generation

The LVGL Pro CLI is the npm package `@lvgl/lvglpro`, pinned in `mise.toml`.
It needs an LVGL Pro sign-in once per machine (`mise exec -- lvglpro login`, an emailed code), or a token in `LVGLPRO_CLI_TOKEN` for CI. The Community licence allows 250 commands a day.

- `mise run ui` runs `lvglpro generate lib/ui`: XML in, C out, only when an input changed.
- `mise run ui-check` runs `lvglpro validate lib/ui`.

Commit the XML and the generated files together. A pull request that changes XML without the generated files does not build what it shows.

## Visual check

`mise run ui-shots` (`scripts/ui-shots.sh`) renders screens to `build/shots/*.png` with `lvglpro screenshot`, which runs the generated code in a headless runtime. Each shot sets subjects first (`--subject speed_kmh=87`), so one screen is rendered in several states: idle, riding, regenerating, hot, faulted, link lost.
The cases are listed in the script; add one for every new state a screen can show.
Look at the PNGs after every UI change. The round mask is not applied: anything outside the 240 px radius is cut on the device.
`lvglpro run-all-tests lib/ui` runs XML interaction tests (`test*.xml`) with screenshot comparison; none exist yet (docs/backlog.md, UI-3).

## Subjects

Subjects in `globals.xml` are the only interface between the firmware and the screens (docs/architecture.md, Data flow).
The firmware writes live values; widgets bind to them with `bind_value`, `bind_text`, `bind_style` and `bind_flag_*`.
Settings subjects go both ways: the settings screen writes them, the firmware observes and stores them (docs/settings.md).

Live values, written by the UI publish task at 30 Hz, only when changed:

| Subject | Type | Meaning |
| --- | --- | --- |
| `speed_ms`, `speed_kmh`, `speed_mph` | float | Speed, rounded to whole units |
| `esc_power_watt` | int | Battery power in W, negative while regenerating |
| `esc_power_percent` | int | Power out as percent of the gauge's power scale, 0 to 100 |
| `esc_regen_percent` | int | Regen as percent of the gauge's regen scale, 0 to 100 |
| `esc_power_state` | int | -1 regenerating, 0 low, 1 mid, 2 high |
| `temp_motor`, `temp_fet` | int | °C |
| `temp_motor_state`, `temp_fet_state` | int | 0 normal, 1 warm (above warn), 2 hot (above max) |
| `bat_voltage` | float | V |
| `bat_soc_percent`, `bat_soc_state` | int | Battery percent from the VESC; 0 low, 1 mid, 2 high |
| `trip_km`, `trip_wh`, `trip_wh_regen` | float | Since boot |
| `trip_wh_km` | float | Energy per distance since boot |
| `esc_fault` | int | VESC fault code, 0 for none |
| `link_state` | int | 0 waiting, 1 ok, 2 stale, 3 lost (docs/architecture.md, Link state) |
| `veh_moving` | int | 1 above 3 km/h: settings are locked |
| `periph_*` | int | Lights and turn signals (docs/hardware.md) |

Settings subjects are listed in `docs/settings.md`.

## Dashboards

The `dashboards` screen is a horizontal pager: a row of 480 by 480 pages in an object with `scroll_snap_x="center"` and `scroll_one="true"`, so a swipe moves exactly one page. (LVGL Pro XML has no tileview; a snapping row does the same.)
Each page is a component in `components/dashboards/`. The firmware listens for the scroll end, writes the page index to `ui_page` and stores it, so the last page comes back after a reboot. Small dots at the bottom edge show the page.

| Page | Component | Shows |
| --- | --- | --- |
| 1 | `dash_pocket` | The pocket bike face: speed hero number and unit, power out (left arc, green to amber to red) and regen (the same arc, cyan, growing the other way), battery (right arc), motor and FET temperature in the lower corners, voltage, fault banner |
| 2 | `dash_trip` | Distance, energy used and regenerated, Wh/km, odometer |
| 3 | `dash_temps` | Motor and FET temperature as bars against their limits, duty cycle |
| 4 | `dash_minimal` | Speed only, huge, for night riding |
| last | `settings` entry | Opens the settings screen; locked while moving |

A page never inserts or removes rows. Link lost dims values and shows `NO LINK`; a fault shows a red banner over the bottom; both are hidden objects made visible with `bind_flag_if_*`.

## The look

| Token | Value | Use |
| --- | --- | --- |
| `bg_main` | `0x000000` | Ground |
| `bg_content` | `0x222222` | Arc tracks, panels |
| `fg_main` | `0xffffff` | Values |
| `fg_dimmed` | `0xc9c9c9` | Units, labels |
| `bg_accent` | `0xb70202` | The brand red: bars, the active page, warnings |
| `power_low`, `power_mid`, `power_high` | `0x009a00`, `0xd39111`, `0xd02626` | Power arc by load |
| `regen` | `0x19c3d6` | Regen arc |

Type: Crixus Expanded Italic for numbers and headlines (`crixus_italic_md` 16, `lg` 24, `xxl` 32, `4xl` 184), Manrope for small labels (`manrope_md`, `manrope_bold_md` 24). Labels are upper case, often with a Japanese word as a quiet second line (`速度` speed, `出力` output, `回生` regen, `温度` temperature, `電池` battery), drawn in `fg_dimmed`.
Shapes: no radius, square arc ends, thin 2 px rules. Accent bars sit on the left of a block, like the boot screen's brand bar.
Motion: linear fades and slides of 150 to 500 ms. No easing that overshoots.
