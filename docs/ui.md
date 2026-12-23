# UI

The LVGL Pro XML project, generated code, subjects, screens and the look. Entry point: `AGENTS.md`. Project: `src/ui/`.

## The project

`src/ui` is an LVGL Pro Editor project for LVGL 9.5 (`project.xml`: one target, 480 by 480, RGB565, radius 240).

| Path | Holds |
| --- | --- |
| `project.xml` | Targets and the LVGL version |
| `globals.xml` | Subjects, colours and other constants, shared styles, images, fonts |
| `screens/*.xml` | Screens: `boot`, `boot_red`, `dashboards`, `stats` and `settings_screen` (the last three permanent: created once by `ui_init` and filled by `ui_build_next`, so they keep their scroll position and are switched with `screen_load_event`). A screen file may not be called `settings.xml`: its generated global would collide with the `settings` namespace |
| `components/*/` | Reusable parts: `gauge_atoms` (speed labels, `stat_readout`, `stat_cell`, `stat_cell_flag`, `fault_banner`, `thermal_alert`), `dashboards` (one gauge design each), `stats` (the three stats pages), `settings` (the menu row, pages and rows: `set_menu_row`, `set_page_head`, `set_page_*`, `set_toggle`, `set_stepper`, `set_pick`, `set_info`, `set_action`, `set_look`). Folder names must be C identifiers: no dashes |
| `fonts/`, `images/` | Source TTF and PNG files and their converted `*_data.c` |
| `*_gen.c`, `*_gen.h`, `ui_gen.*`, `*.cmake` | Generated. Never edit (AGENTS.md, rule 4) |
| `ui.c`, `ui.h` | Hand-written entry: `ui_init` calls the generated `ui_init_gen` but keeps the permanent screens empty, `ui_build_next` fills them one by one (docs/architecture.md, Boot) |

PlatformIO compiles `src/ui` with the rest of `src/`; include it as `"ui/ui.h"`.

## Code generation

The LVGL Pro CLI is the npm package `@lvgl/lvglpro`, pinned in `mise.toml`.
It needs an LVGL Pro sign-in once per machine (`mise exec -- lvglpro login`, an emailed code), or a token in `LVGLPRO_CLI_TOKEN` for CI. The Community licence allows 250 commands a day.

- `mise run ui` runs `lvglpro generate src/ui`: XML in, C out, only when an input changed.
- `mise run ui-check` runs `lvglpro validate src/ui`. Its errors name the file, line and the allowed attributes; it is the fastest way to learn the XML schema.

Screenshots and the preview runtime need Emscripten 4.0.6 exactly, plus cmake and ninja; `mise.toml` pins all three, and the CLI finds them through `EMSDK` in the mise environment. Other Emscripten versions are refused.

Commit the XML and the generated files together. A pull request that changes XML without the generated files does not build what it shows.

## Visual check

`mise run ui-shots` (`scripts/ui-shots.sh`) renders screens to `build/shots/*.png` with `lvglpro screenshot`, which runs the generated code in a headless runtime. Each shot sets subjects first (`--subject speed_kmh=87`), so one screen is rendered in several states: standing, riding, full power, regenerating, motor and ESC derating, cut off, cut off with a fault, low battery, faulted, link lost, mph.
`lvglpro screenshot` also takes a component XML, which is how designs other than the first are shot: the pager is not scrolled in a screenshot.
The cases are listed in the script; add one for every new state a screen can show. `scripts/ui-shots.sh pocket` renders only the cases whose name contains `pocket`. Each shot is one CLI command of the day's 250.
Look at the PNGs after every UI change. The round mask is not applied: anything outside the 240 px radius is cut on the device.
`lvglpro run-all-tests src/ui` runs XML interaction tests (`test*.xml`) with screenshot comparison; none exist yet (docs/backlog.md, UI-3).

## Simulator

`mise run sim` builds the real UI into a web page: the generated `src/ui` code, LVGL (`release/v9.5`, cloned into `build/sim/lvgl`) and `src/logic/dashboard`, compiled with the pinned Emscripten into `build/sim/out/`. `mise run sim-serve` builds and serves it at `http://localhost:8480`. A rebuild takes about 20 s; it needs no LVGL Pro sign-in and uses no CLI command.
Drag the gauge left or right to change the design, up for the stats, down for settings. Sliders set raw telemetry, which goes through the same `dash::compute` the firmware uses, so bands, clamping and rounding are the real ones. The round mask can be turned off to see what the device cuts.
Use it to check that the UI works, not only how it looks: open the page in a browser, act on it, then read state back.

The page exposes `window.sim` for agents and scripts:

| Call | Does |
| --- | --- |
| `sim.preset(name)` | `standing`, `riding`, `full_power`, `regen`, `derating` (motor at 88 °C), `esc_derating` (ESC at 78 °C), `hot` (cut off), `low_battery`, `fault`, `hot_fault` |
| `sim.input({ speed_kmh, power_w, battery_percent, voltage, temp_motor, temp_fet, duty, fault, trip_km, trip_wh, trip_wh_regen, motor_a, battery_a, vesc_uptime_s, vesc_km, vesc_wh, vesc_wh_regen, link })` | Sets telemetry inputs; the session runs on them from page load |
| `sim.scale({ speed_kmh, power_w, regen_w, motor_warn, motor_max, fet_warn, fet_max })` | Sets gauge scales, as settings would |
| `sim.subject(name, value)` / `sim.subject(name)` | Sets or reads any int or float subject in `globals.xml`, e.g. `ui_page`, `ui_speed_unit` |
| `sim.live(false)` | Stops `dash::compute` so subjects set by hand stay |
| `sim.screen(name)` | `dashboards`, `stats`, `settings`, `boot_red`, `boot`; `Module.ccall('sim_screen','number',[],[])` reads the active screen back: 0 dashboards, 1 stats, 2 settings, 3 other |
| `sim.page(n)` | Shows page n without animation |
| `sim.statsPage(n)` | Shows the stats page with id n (0 live, 1 session, 2 BMS) without animation |
| `sim.bms({ present, pack_v, current_a, soc, soh, has_soc, temp_max_cell, can_id, balancing_lo, balancing_hi, cells: [V...], temps: [C...], status })` | Sets the BMS inputs of the BMS page; `sim.bms("off")` removes the BMS |

URL parameters do the same at load: `?preset=hot&page=2&screen=boot_red&mask=0`.
The canvas must keep the id `canvas`: Emscripten's SDL attaches mouse input to `#canvas` and ignores any other id. A drag only registers when it spans several frames; a swipe's snap animation takes about a second before `ui_page` changes. A browser tab that is not on screen draws rarely or not at all, so a scripted drag there needs about a second between mouse events or LVGL sees the press, the moves and the release in one frame.
The simulator's own files are `sim/` (entry, LVGL config, page, CMake) and `scripts/sim.sh`; `scripts/sim_subjects.py` generates the subject name table from `globals.xml`.

## Subjects

Subjects in `globals.xml` are the only interface between the firmware and the screens (docs/architecture.md, Data flow).
The firmware writes live values; widgets bind to them with `bind_value`, `bind_text`, `bind_style` and `bind_flag_*`.
Settings subjects go both ways: the settings screen writes them, the firmware observes and stores them (docs/settings.md).

Live values, written by the UI publish task at 30 Hz, only when changed:

| Subject | Type | Meaning |
| --- | --- | --- |
| `speed_ms`, `speed_kmh`, `speed_mph` | float | Speed, rounded to whole units |
| `speed_percent` | int | Speed as percent of the gauge's speed scale, 0 to 100 |
| `esc_power_watt` | int | Battery power in W, negative while regenerating |
| `esc_power_kw` | float | The same in kW, one decimal |
| `esc_power_percent` | int | Power out as percent of the gauge's power scale, 0 to 100 |
| `esc_regen_percent` | int | Regen as percent of the gauge's regen scale, 0 to 100 |
| `esc_power_state` | int | -1 regenerating, 0 low, 1 mid (from 40 %), 2 high (from 75 %) |
| `esc_duty_percent`, `esc_duty_state` | int | Duty cycle magnitude; 0 normal, 1 high (from 85 %), 2 at the limit (from 95 %) |
| `temp_motor`, `temp_fet` | int | °C |
| `temp_motor_percent`, `temp_fet_percent` | int | Temperature as percent of the temperature where drive power reaches 0, 0 to 100 |
| `temp_motor_state`, `temp_fet_state` | int | 0 normal, 1 derating (the VESC cuts drive power), 2 cut off (no drive power) |
| `temp_motor_power_percent`, `temp_fet_power_percent` | int | Drive power that temperature still allows, 0 to 100 |
| `thermal_state` | int | The worse of motor and FET, same numbering |
| `thermal_power_percent` | int | Drive power temperature still allows, the lower of motor and FET |
| `thermal_source` | int | What limits power: 0 nothing, 1 motor, 2 FET |
| `temp_limits_vesc` | int | 1 when the ramps are the VESC's own (docs/vesc.md, Thermal limits), 0 for the settings' fallback |
| `bat_voltage` | float | V, the BMS pack voltage when one answers, else the VESC input voltage |
| `bat_soc_percent`, `bat_soc_state` | int | Battery percent from the BMS when one answers, else from the VESC; 0 low (below 20), 1 mid (below 50), 2 high |
| `trip_km`, `trip_wh`, `trip_wh_regen` | float | Since boot |
| `trip_wh_km` | float | Net energy (used minus regenerated) per km since boot; 0 below 0.1 km |
| `esc_motor_a`, `esc_battery_a` | int | Motor and battery current in A; battery current is negative while regenerating |
| `ses_time` | string | Ride time since power-on (time above 3 km/h) as `H:MM:SS` |
| `ses_avg_kmh`, `ses_top_kmh` | float | Average speed over the ride time (0 below 10 s), top speed |
| `ses_peak_kw`, `ses_regen_kw` | float | Highest power out and highest regen power, positive |
| `ses_max_motor`, `ses_max_fet`, `ses_min_volt` | int, int, float | Hottest motor and ESC, lowest voltage (sag) |
| `vesc_uptime` | string | Time since the VESC powered on, as `H:MM:SS` |
| `vesc_km`, `vesc_wh`, `vesc_wh_regen`, `vesc_wh_km` | float | The VESC's own counters since it powered on: distance, energy used and regenerated, net Wh per km (0 below 0.1 km) |
| `esc_fault` | int | VESC fault code, 0 for none |
| `link_state` | int | 0 waiting, 1 ok, 2 stale, 3 lost (docs/architecture.md, Link state) |
| `veh_moving` | int | 1 above 3 km/h: settings cannot be opened |
| `periph_*` | int | Lights and turn signals (docs/hardware.md) |
| `ui_page` | int | The gauge design shown, 0 to 4, written when a swipe ends |
| `ui_stats_page` | int | The id of the stats page shown: 0 live, 1 session, 2 BMS (the pager order is BMS, live, session). Not stored |
| `speed_wide_ms`, `speed_wide_kmh`, `speed_wide_mph` | int | 1 when the rounded speed in that unit has three digits (from 100) |
| `bms_present`, `bms_min_state`, `bms_delta_state`, `bms_bal_state`, `bms_t_*` | int, string | The BMS page: whether a BMS answers, the colour states (0 normal, 1 amber, 2 red, 3 cyan) and the text of every tile and line, all from `dash::computeBms` |
| `ui_set_page`, `ui_set_look` | int | The settings page shown (0 menu, 1 WLED, 2 Automation, 3 Looks, 4 Gauge, 5 VESC) and the look shown on Looks. Not stored |
| `ui_prof_sel`, `vesc_prof_active`, `vesc_prof_cmd`, `vesc_prof_set_state`, `vesc_prof_def_state` | int | The profile slot picked on the VESC page, the slot the VESC runs (−2 not read: the page hides its profile rows, −1 custom), the command the buttons write (1 set, 2 set as default), and the state of each button (docs/settings.md, Screen). Not stored |

The rules that turn telemetry into these values (rounding, bands, clamping, non-finite input) are in the headless `src/logic/dashboard` (`dash::compute`, tested in `test/test_dashboard`). Session values come from `dash::Session`, which the publish task updates on every tick: ride time and distance accrue above 3 km/h, peaks keep the highest value seen, and only readings with link ok count, so stale or missing telemetry never sets a record. A gap longer than 1 s between ticks counts as 1 s. The session starts at power-on; nothing stores it. `src/ui_bindings/` fills its input from `vesc::Telemetry`, smooths speed, and writes only the subjects that changed. Scales and limits come in through `ui_bindings_set_scales`, which the settings module calls; until it does, the `dash::Scales` defaults (the settings defaults) apply.

Settings subjects are listed in `docs/settings.md`.

## Dashboards

The `dashboards` screen is a horizontal pager: a row of 480 by 480 pages in an object with `scroll_snap_x="center"` and `scroll_one="true"`, so a swipe moves exactly one page. (LVGL Pro XML has no tileview; a snapping row does the same.)
Each page is a complete gauge design, a component in `components/dashboards/` with its own black ground: the rider picks the one they like, the last one comes back after a reboot. All five show the same essentials (speed, power out and regen, battery, motor and ESC temperature, the thermal alert, fault) in their own type.
The pages are made to be read at a glance on a 2.4 inch screen while riding: one hero number per page, every other value at 26 px or more. Every word on screen is English.

| Page | Component | Design | Type | Alert slot |
| --- | --- | --- | --- | --- |
| 0 | `dash_pocket` | The pocket bike face: kW on top, speed hero between two 26 px side arcs (power out and regen on the left, green to amber to red, regen cyan growing the other way; battery on the right), temperatures flanking the unit, voltage at the bottom | Crixus Expanded Italic | The voltage |
| 1 | `dash_hud` | Fighter cockpit: kW on top, speed in red corner brackets, a centre-zero power bar cut into blocks (regen grows left, output right), temperatures and battery on one line | Chakra Petch Bold Italic and SemiBold | The kW line |
| 2 | `dash_ring` | A classic speedometer made modern: a 26 px 270° speed ring against the speed scale, power and regen on an inner ring, kW under the speed, temperatures and battery in the open bottom | Michroma | A SPEED tag above the speed |
| 3 | `dash_terminal` | A corporate data terminal: red title bar, zero-padded monospaced rows for power, temperatures, the thermal limit (`LIM`, drive power left, with a bar) and battery | Share Tech Mono | The title bar |
| 4 | `dash_apex` | A race dash: huge speed digits, ten shift-light blocks above them for power out (five green, three amber, two red) and regen (cyan, filling from the right), kW on top, a red rule with the unit, motor, battery and ESC in a row of three | Exo 2 Black and Bold Italic | The bottom row of three |

`ui_nav_begin` (`src/ui_bindings/navigation.h`, shared by the firmware and the simulator) finds the pager by its name (`pager`) and on every scroll end writes the page index to `ui_page`; the dots at the bottom edge (`page_dots`) bind to it. The dots are invisible (`style_opa="0"`) until a swipe starts: `ui_nav_hook_dots` fades them in on `LV_EVENT_SCROLL_BEGIN` and out half a second after `LV_EVENT_SCROLL_END`. The stats pager does the same with `stats_dots`. `ui_nav_show_page` scrolls to a page without animation, for restoring the last page from settings. The boot screens load `dashboards` with `screen_load_event`.
Apex sets one or two digits at 290 px and three at 230 px: `speed_wide_ms`, `speed_wide_kmh` and `speed_wide_mph` (1 from a rounded 100 in that unit, from `dash::compute`) switch between two label pairs, one pair per unit. The glyphs, not the label boxes, are placed: the digit tops land at y 131 (290 px) and 154 (230 px), the baselines at 331 and 313, so the lights above and the red rule below stay clear. The kW value and its unit sit in a centred flex row, so the pair stays centred when the unit changes to `KW REGEN`. Its blocks are 30 fixed objects (dark, power, regen) whose `hidden` flag follows `esc_power_percent` and `esc_regen_percent`: block n of the power row shows from 10 n + 5 percent.
A page never inserts or removes rows. Any link state but ok shows the `NO LINK` cap (`no_link`): a 52 px strip at the top edge, filled by a clipped circle so it follows the rim, with no overlay over the pages. Each page has one alert slot (table above): the thermal alert covers it, and a red `FAULT nn` banner (`fault_banner`) covers both. All of these are hidden objects made visible with `bind_flag_if_*`.

## Thermal alert

The rider must notice at once when heat makes the VESC cut power. The gauge reads the VESC's own ramp (docs/vesc.md, Thermal limits), so the alert starts exactly where power starts to fall.

| `thermal_state` | Shows |
| --- | --- |
| 0 normal | Nothing. Temperatures are white |
| 1 derating | An amber (`alert`) band with hazard stripes in the page's alert slot: HOT, what limits power (`MOTOR` or `ESC`, from `thermal_source`) and the drive power left (`thermal_power_percent`). A 9 px amber ring around the rim of the screen. The hot temperature turns amber |
| 2 cut off | The same band and ring in red, with CUT and `0%`. The temperature turns red |

The band is `thermal_alert` (`components/gauge_atoms/`), the rim ring is in `screens/dashboards.xml` over the pager, so it shows on every page and during swipes. Pages keep their outer 12 px free for it. The ring draws only its border, no fill, so it costs a thin outline and no blending (docs/rendering.md, rule 3). Terminal also shows the drive power left all the time, in its `LIM` row.
Temperature colours follow `temp_motor_state` and `temp_fet_state` on their own, so a warm ESC stays amber while the motor alone limits power.
Adding a design: a component in `components/dashboards/`, a child of `pager` in `screens/dashboards.xml`, one more dot in `page_dots`, `ui_page`'s `max_value`, and cases in `scripts/ui-shots.sh`. Follow docs/rendering.md, Designing fast screens: live values in fixed-width labels (the `speed_label` box takes a `width` and a `style_text_align`), no transforms.

## Navigation

| On | Swipe | Goes to |
| --- | --- | --- |
| `dashboards` | left, right | The next or previous design (the pager scrolls) |
| `dashboards` | up | `stats`, sliding up |
| `dashboards` | down | `settings_screen`, sliding down, only while `veh_moving` is 0 |
| `stats` | left, right | The live or the session page |
| `stats` | down | Back to `dashboards` |
| `settings_screen` | left | Back to `dashboards`, sliding left, from the menu or any page |
| `settings_screen` | right | From a page back to the settings menu (`ui_set_page` 0) |
A gesture calls `lv_indev_wait_release`, so lifting the finger after a swipe clicks nothing: a swipe across a settings row never flips it. The settings lists scroll vertically only (`lv_obj_set_scroll_dir` in `ui_nav_begin`, the XML has no attribute for it): a list that may scroll sideways takes a sideways drag for an elastic scroll and the swipe never becomes a gesture. Settings buttons and rows set `scroll_on_focus="false"`, or a long press scrolls the list under the finger.

LVGL's gesture event bubbles from the pressed object to the screen, where `ui_nav_on_gesture` reads its direction. Gestures that arrive while the last screen load is still animating are ignored, so a quick second swipe cannot chain two loads. Nothing on `dashboards` or `stats` scrolls vertically, which a gesture would otherwise lose to.
The `stats` screen is the technical view, three pages in a pager like the gauges (`stats_pager`, page in `ui_stats_page`, one dot each). `stats_live`: twelve values in a monospaced grid (speed, power in W, duty, voltage, battery and motor current, battery percent, motor and ESC temperature, fault code, trip distance, Wh/km), bars for motor and ESC temperature and duty against their limits, and the link state. `stats_session`: VESC on-time, distance, energy used and regenerated and Wh/km from the VESC's own counters (since the VESC powered on, so they survive a gauge reboot), then ride time, average and top speed, peak power and regen, hottest motor and ESC from `dash::Session` (since the gauge powered on). On the vehicle both power up together.

## BMS page

`stats_bms` is the stats page left of live, so the pager reads BMS, live, session from the left and the screen opens on live (`ui_stats_show`, called by `ui_nav_begin`). It is always there. While no VESC BMS answers with fresh values (`vesc::Telemetry::bmsActive`, docs/vesc.md, BMS) every tile shows dashes and the status line says NO BMS (`dash::computeBms` with an absent input); `bms_present` only hides the cell-bars axis label. `ui_stats_page` holds the page id (0 live, 1 session, 2 BMS) and `dash::statsPageForScroll` maps a scroll offset to it.
It shows nine tiles (pack V, battery A, SoC, lowest cell, highest cell, spread in mV, hottest cell, SoH, cells balancing), one bar per cell, the cell count and voltage range, the sensor temperatures and the BMS's CAN id with its own status text. While the spread is 50 mV or more the lowest cell turns red, the spread amber and the weak cell's bar red; balancing cells have cyan bars and a cyan count.
The text and colour states come from the headless `dash::computeBms` (`src/logic/dashboard/bms_view.cpp`, tested in `test/test_bms_view`), which bounds everything a BMS can send: cell counts, non-finite voltages, a status text with any bytes. `src/ui_bindings/bms_bindings.h`, shared with the simulator, writes the subjects and draws the bars into the object called `cell_bars` with a draw callback: 50 bars as objects would be 100 objects. A `lvglpro screenshot` shows the texts and not the bars; the simulator (`sim.bms(...)`, `sim.statsPage(2)`) shows both.

## The look

| Token | Value | Use |
| --- | --- | --- |
| `bg_main` | `0x000000` | Ground |
| `bg_content` | `0x222222` | Arc tracks, panels |
| `fg_main` | `0xffffff` | Values |
| `fg_dimmed` | `0xc9c9c9` | Units, labels |
| `fg_muted` | `0x6a6a6a` | Page titles, arc captions |
| `bg_accent` | `0xb70202` | The brand red: bars, the active page, warnings |
| `power_low`, `power_mid`, `power_high` | `0x009a00`, `0xd39111`, `0xd02626` | Power arc by load |
| `regen` | `0x19c3d6` | Regen arc and the regen caption |
| `warn`, `hot` | `0xd39111`, `0xd02626` | Warm and hot values and bars |
| `alert` | `0xffb000` | The thermal alert band and rim while derating; brighter than `warn`, so it reads as a signal |

Shared styles in `globals.xml`: `bare` (an invisible container), `page`, `txt_value`, `txt_label`, `txt_muted`, `txt_warm`, `txt_hot`, `tc_regen`, `accent_bar`, `alert_band`, `alert_ring`, `gauge_arc_*`, `arc_*`, `gauge_bar_*`, `bar_*`. Pages use these instead of local colours. The settings screen has its own `set_*` styles (rules, rows, caps, buttons, segments, switches).
Generated colour constants become upper-case macros (`regen` is `#define REGEN`), so C++ code that includes `ui.h` must not use those names as identifiers.

Type: Crixus Expanded Italic for numbers, labels and headlines (`crixus_italic_md` 16, `lg` 24, `xxl` 32, `3xl` 56), Manrope on the settings screen (below). Labels on the gauges are written upper case; Crixus draws some capitals (E, S, C, D) in its own lower-case style, which is part of the look.
Each other design has its own face, all from Google Fonts under the OFL (licences in `src/ui/fonts/licenses/`): Chakra Petch (`chakra_bi_xl` 38, `chakra_bi_lg` 28, `chakra_sb_md` 18), Michroma (`michroma_lg` 26, `michroma_md` 16), Share Tech Mono (`mono_xl` 32, `mono_lg` 26, `mono_md` 20). Apex uses Exo 2 Black Italic (`exo2_black_30`, `exo2_black_28`) and Bold Italic (`exo2_bold_18`, `exo2_bold_16`, `exo2_bold_13`). The BMS page adds `mono_sm` (16) to Share Tech Mono.
The speed digits are bitmap fonts with the digits 0 to 9 only (`<bin as_file="false">`, converted at generation): `hero_crixus` 162, `hero_chakra` 176, `hero_michroma` 114, `hero_mono` 150, `hero_exo_xl` 290 and `hero_exo` 230. They cost flash (about 50 to 150 KB each) instead of LVGL heap and rasterising (docs/rendering.md, rule 5). A speed label shows only digits, so nothing else is needed.
`scripts/fonts-subset.sh` downloads the originals (Exo 2 is a variable font, cut to the two weights like Manrope) and cuts each to the glyphs used (printable ASCII and °, ±, ·), about 6 to 17 KB each. The screens use English only: a new glyph outside that set needs a line in the script and a rerun.
Italic values clip at their right edge unless the label has a few pixels of right padding (`style_pad_right="8"`).
Shapes: no radius, square arc ends, thin 2 px rules. Accent bars sit on the left of a block, like the boot screen's brand bar.
Motion: linear fades and slides of 150 to 500 ms. No easing that overshoots.
