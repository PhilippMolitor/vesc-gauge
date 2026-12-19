# Layout

Where code lives. Entry point: `AGENTS.md`.

| Path | Holds | Headless |
| --- | --- | --- |
| `src/main.cpp` | `setup`, the task table, glue between modules | no |
| `src/settings.h` | Board-level constants: IO expander address and pins | yes |
| `src/telemetry/` | The one VESC client and telemetry on `Serial1`, `telemetry_get()` for every reader (docs/vesc.md, In the firmware) | no |
| `src/vehicle/` | PCF8575 read and write glue for the lights (docs/hardware.md) | no |
| `src/wled_esp_now/` | Wi-Fi and ESP-NOW sender, and `wled_service`: settings and telemetry into the automations, the command queue (docs/wled.md) | no |
| `src/settings_store/` | Settings in NVS: load at boot, debounced save, change listeners (docs/settings.md) | no |
| `src/ui_bindings/` | Telemetry to subjects, page tracking and swipe navigation (`navigation.h`), the swipe cache (`swipe_cache.h`, docs/rendering.md) and the BMS page (`bms_bindings.h`), both shared with the simulator, settings subjects to settings (`settings_bindings`), the LVGL lock (`lvgl_lock.h`) | no |
| `src/drivers/` | Board drivers: display (ST7701, CST820), RTC, SD card, board expander, battery ADC | no |
| `src/utils/` | Small helpers: FIFO, weighted moving average, I2C, macros. Header-only ones are tested from `test/test_utils/` | yes |
| `lib/VESC/` | VESC protocol library (docs/vesc.md) | yes |
| `lib/Automations/` | WLED automation engine and the WiZmote packet (docs/wled.md) | yes |
| `lib/Settings/` | Settings model, clamping, codec, save debounce (docs/settings.md) | yes |
| `lib/Dashboard/` | Telemetry to display values: rounding, bands, clamping (docs/ui.md, Subjects) | yes |
| `lib/VehicleLogic/` | Lights, turn signals, switch debouncing, brake detection (docs/hardware.md) | yes |
| `lib/Modules/` | Presence and back-off of optional parts (docs/architecture.md, Optional parts), and `rle565.h`, the run-length picture codec of the swipe cache | yes |
| `lib/ui/` | LVGL Pro XML project and its generated C (docs/ui.md) | no |
| `test/test_*/` | Native Unity tests, one folder per module | — |
| `test/include/` | Test doubles: `Stream.h`, `TestStream.h`, a fake clock | — |
| `boards/`, `include/` | PlatformIO board definition and its pin header | — |
| `scripts/` | Repository automation: `ui-shots.sh` (UI screenshots), `sim.sh` and `sim_subjects.py` (the browser simulator), `lvgl_optimize.py` (LVGL at `-O2` in debug builds) | — |
| `sim/` | Browser simulator of the UI: entry, LVGL config, page, CMake (docs/ui.md, Simulator) | — |
| `remote.json` | The WiZmote button map to upload to WLED (docs/wled.md) | — |
| `vesc/` | Gitignored clone of the VESC firmware, read for the protocol | — |

A new headless module lives in `lib/<Module>/src/` so the native test build compiles it (`test_build_src = no` leaves `src/` out), gets a `test/test_<module>/` folder, and its include path in `[env:unit-tests]` of `platformio.ini`.
