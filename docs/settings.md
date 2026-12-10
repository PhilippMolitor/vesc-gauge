# Settings

What the rider can change on the display, where it is stored, and how versions migrate. Entry point: `AGENTS.md`. Code: `lib/Settings/` (model, codec, debounce: headless), `src/settings_store/` (NVS). Tests: `test/test_settings/`.

## Model

One `Settings` struct with defaults in its initialisers. Every field has a range; values from flash or the UI are clamped into it (AGENTS.md, rule 1).

| Group | Field | Range | Default |
| --- | --- | --- | --- |
| Display | Speed unit | m/s, km/h, mph | km/h |
| Display | Last dashboard page | 0 to page count − 1 | 0 |
| Gauge | Speed scale | 10 to 200 km/h | 80 |
| Gauge | Power scale (full left arc) | 500 to 30000 W | 6000 |
| Gauge | Regen scale | 100 to 10000 W | 2000 |
| Gauge | Motor temperature warn, max: fallback drive ramp, used only while the VESC's own limits are unknown (docs/vesc.md, Thermal limits) | 40 to 150 °C | 80, 100 |
| Gauge | FET temperature warn, max: fallback, as above | 40 to 110 °C | 70, 85 |
| VESC | CAN id to read | 0 (the VESC on UART) to 253 | 0 |
| WLED | Enabled | on, off | on |
| WLED | Channel | 0 (scan 1 to 14) or 1 to 14 | 0 |
| WLED | Automations enabled | on, off | on |
| WLED | Per state (docs/wled.md, States): enabled, preset 0 to 16, brightness off, 1 to 10 or keep | | docs/wled.md, Looks |
| WLED | Fast threshold | 10 to 150 km/h | 40 |
| WLED | Regen threshold | 50 to 5000 W | 300 |
| WLED | Idle delay | 1 to 120 s | 5 |
| WLED | Speed brightness | on, off | off |

## Screen

The settings screen (`screens/settings_screen.xml`) is made for a 2.4 inch round screen used with gloves on a standing bike: few taps, big targets, nothing at the edge. It is reached by swiping down on the dashboards, only while `veh_moving` is 0 (docs/ui.md, Navigation).
It opens on a menu of six tiles of 160 by 96 px: WLED, AUTO, LOOKS, SCALES, VESC and EXIT. A tile opens one short page with a fixed header; tapping the header, or swiping right, goes back to the menu. A swipe left leaves settings from the menu or any page.

| Page | Holds |
| --- | --- |
| WLED | Link on or off, ESP-NOW channel (AUTO or 1 to 14), manual light on or off and brightness, the gauge's own MAC (`wled_mac`) to enter in WLED |
| AUTO | Automations on or off, the active state (`wled_state`), the fast, regen and idle thresholds, speed brightness |
| LOOKS | One automation state at a time, chosen with arrows: on or off, a test button that sends that look once (`wled_test`), WLED preset (KEEP or 1 to 16) and brightness (OFF, 1 to 10, KEEP). Never scrolls |
| SCALES | Speed unit as three buttons, speed, power and regen scales, and the fallback temperatures, marked as in use only while the VESC's own limits are unknown (`temp_limits_vesc`) |
| VESC | CAN id |

Numbers use a caption over big minus and plus buttons of 96 by 60 px (`set_stepper`, `subject_increment_event` with the field's range); holding a button repeats. Values with names at their ends (AUTO, KEEP, OFF) use `set_pick`. On and off rows flip when tapped anywhere (`set_toggle`). Nothing needs a keyboard, and there are no dropdowns or sliders: a dropdown list is too small, and a sideways drag on a slider would be taken for the exit swipe.
Each control binds to a settings subject: `ui_speed_unit`, `set_speed_scale`, `set_wled_channel`, `set_auto_<state>_en`, `set_auto_<state>_preset`, `set_auto_<state>_bri`, ... (all in `lib/ui/globals.xml`).
`settings_bindings_poll` (`src/ui_bindings/`, 10 Hz) compares every settings subject with the value it last wrote; on a difference it stores the change through `settings_update`, which clamps it, and writes the clamped values back. It also stores `ui_page` as the last page, and `settings_bindings_begin` restores that page at boot.
The page shown is `ui_set_page` (0 menu, 1 to 5 the pages) and the look shown is `ui_set_look`; neither is stored. Settings always reopen on the menu.

## Storage

NVS namespace `vescgauge`, one blob `settings`: a header (magic `VGST`, version, payload length, CRC-32) and the fields in a fixed little-endian layout written by `settings::encode`.
`settings::decode` refuses a wrong magic, a wrong length for its version or a wrong CRC and returns defaults; it never reads past the blob.
An older version is migrated step by step (`migrate_v1_to_v2`, ...) then clamped. A newer version than the firmware knows is ignored, with defaults, and left in flash untouched until the rider changes a setting.
Writes are debounced: the settings task saves once nothing changed for 2 s, so dragging a slider does not wear the flash.

Version history:

| Version | Change |
| --- | --- |
| 1 | First layout |
