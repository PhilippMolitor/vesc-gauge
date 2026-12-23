# VESCGauge agent notes

Entry point. Hard rules are here; their long form is in `docs/code/rules.md` under the same number. Load what the task needs.

VESCGauge is embedded firmware for a round 480 by 480 touch display that works as the instrument cluster of a vehicle driven by a VESC motor controller. The first vehicle is a small, very powerful experimental pocket bike, but nothing in the firmware is bike-only. It reads telemetry from the VESC over UART, shows it on swipeable dashboards, drives the vehicle's lights through an IO expander, and steers a WLED light controller over ESP-NOW from automations. C++17 on an ESP32-S3 (Arduino on ESP-IDF, PlatformIO), UI in LVGL 9 generated from LVGL Pro XML.

## Where to read next

| Task | Read |
| --- | --- |
| What the product is, who it is for, what each screen shows | `docs/product.md` |
| The board, pins, buses, the IO expander, what is wired where | `docs/hardware.md` |
| Boot, tasks and cores, the LVGL lock, how data reaches the screen | `docs/architecture.md` |
| Folders and files, where a new piece of code goes | `docs/code/layout.md` |
| Full text of a hard rule | `docs/code/rules.md` |
| VESC: framing, commands, the async client, matching replies, timeouts, link state | `docs/vesc.md` |
| UI: the LVGL Pro XML project, generated code, subjects, screens, dashboards, the look | `docs/ui.md` |
| Rendering: buffers, PSRAM, the LVGL task, measuring FPS and memory, designing fast screens | `docs/rendering.md` |
| WLED over ESP-NOW: the WiZmote packet, `remote.json`, channels, automations | `docs/wled.md` |
| Settings: what the rider can change, where it is stored, versions | `docs/settings.md` |
| Mistakes already made once | `docs/pitfalls.md` |
| Later work, with complexity ratings | `docs/backlog.md` |
| Local setup | `README.md` |

## Commands

| Command | What it does |
| --- | --- |
| `mise install` | Installs every pinned tool in `mise.toml` (PlatformIO, Node, the LVGL Pro CLI) |
| `mise run test` | Native tests (`pio test -e unit-tests -e ui-tests`): the headless modules, and the generated UI on real LVGL. No board needed |
| `mise run build` | Firmware build of the `debug` environment (`pio run -e debug`) |
| `mise run ui` | Regenerates the C code in `src/ui` from its XML with the LVGL Pro CLI (docs/ui.md, Code generation) |
| `mise run ui-shots` | Renders every screen and component preview to PNG for a visual check (docs/ui.md, Visual check) |
| `mise run sim` / `mise run sim-serve` | Builds the UI as a web page with telemetry sliders and serves it on port 8480, for checking that it looks and works right in a browser (docs/ui.md, Simulator) |
| `mise run flash` | Builds and uploads to a connected board. Touches hardware: only when the owner asks |
| `mise run monitor` | Serial monitor at 115200 with the exception decoder |

Environments in `platformio.ini`: `debug` (default, `-O0` with LVGL at `-O2`, verbose logs, LVGL perf overlay), `release` (`-Ofast`, quiet), `release-with-perf` (release with logs and the overlay), `unit-tests` (native host build, Unity), `ui-tests` (the same with LVGL and `src/ui`).

## Hard rules

1. **Never crash, never hang.** Input from the UART, ESP-NOW, touch and flash is hostile: check every length before reading, cap every buffer, bound every loop. No exceptions, no `abort`, no unbounded allocation in the loop. A silent VESC is a state the screen shows, never a stall.
2. **Headless first.** Protocol, telemetry, automations and settings logic live in plain C++ with no Arduino, ESP-IDF or LVGL include, so they build and run in `unit-tests`. Hardware and LVGL glue stays thin.
3. **Only the LVGL task touches LVGL objects.** Other code changes UI state through LVGL subjects inside `lvgl_locked` (docs/architecture.md, Threads). Never call `lv_*` object functions from an ISR or another task without the lock.
4. **Generated code is never edited by hand.** Files ending in `_gen.c` and `_gen.h` in `src/ui` come from the XML. Change the XML, run `mise run ui`, commit both.
5. **Persisted data is versioned.** Settings in NVS carry a version and a migration path (docs/settings.md).
6. **Every bug fix has a test that fails without the fix.** New headless behaviour has tests in `test/`.
7. **Verify, don't guess. Report only what ran.** Say what you built, what tests passed, and what you could not check (hardware, the real VESC, the real WLED, the display).
8. **Unfinished work goes to `docs/backlog.md`** with an id, a why and a complexity. No new `TODO` or `FIXME` comments.
9. **Docs move with code.** If a change makes `README.md`, `AGENTS.md` or `docs/` wrong, fix it in the same change. One home per fact. Short sentences, one line per paragraph, no hard wrap.
10. **No agent attribution** in commits, code or docs.
11. **Hardware is the owner's.** Flashing a board, sending commands that move the motor, and anything that writes VESC configuration happen only when the owner asks. The firmware itself never sends a motor command unless a feature for it was asked for.

## Stop and ask only about

Pushing, merging, publishing, adding a remote, flashing hardware, sending any motor or configuration command to a real VESC, secrets, and spending money. Otherwise keep working.

## Commits

Imperative subject in plain English, no type prefix (`Add VESC reply matcher`). Add the backlog id when there is one. Body says why. Commit only work that builds and whose tests pass.
