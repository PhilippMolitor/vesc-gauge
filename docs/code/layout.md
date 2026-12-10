# Layout

Where code lives. Entry point: `AGENTS.md`.

| Path | Holds | Headless |
| --- | --- | --- |
| `src/main.cpp` | `setup`, the task table, glue between modules | no |
| `src/settings.h` | Board-level constants: IO expander address and pins | yes |
| `src/telemetry/` | The one VESC client and telemetry on `Serial1`, `telemetry_get()` for every reader (docs/vesc.md, In the firmware) | no |
| `src/vehicle/` | PCF8575 read and write glue for the lights (docs/hardware.md) | no |
| `src/wled_esp_now/` | Wi-Fi and ESP-NOW setup, WiZmote packets (docs/wled.md) | no |
| `src/automations/` | WLED automation engine (docs/wled.md, Automations) | yes |
| `src/settings/` | Settings model, codec, NVS store (docs/settings.md) | model and codec yes, store no |
| `src/ui_bindings/` | Telemetry to subjects, page tracking, the LVGL lock (`lvgl_lock.h`) | no |
| `src/drivers/` | Board drivers: display (ST7701, CST820), RTC, SD card, board expander, battery ADC | no |
| `src/utils/` | Small helpers: FIFO, weighted moving average, I2C, macros | yes |
| `lib/VESC/` | VESC protocol library (docs/vesc.md) | yes |
| `lib/Dashboard/` | Telemetry to display values: rounding, bands, clamping (docs/ui.md, Subjects) | yes |
| `lib/VehicleLogic/` | Lights, turn signals, switch debouncing, brake detection (docs/hardware.md) | yes |
| `lib/ui/` | LVGL Pro XML project and its generated C (docs/ui.md) | no |
| `test/test_*/` | Native Unity tests, one folder per module | — |
| `test/include/` | Test doubles: `Stream.h`, `TestStream.h`, a fake clock | — |
| `boards/`, `include/` | PlatformIO board definition and its pin header | — |
| `scripts/` | Repository automation: `ui-shots.sh` (UI screenshots), `sim.sh` and `sim_subjects.py` (the browser simulator) | — |
| `sim/` | Browser simulator of the UI: entry, LVGL config, page, CMake (docs/ui.md, Simulator) | — |
| `remote.json` | The WiZmote button map to upload to WLED (docs/wled.md) | — |
| `vesc/` | Gitignored clone of the VESC firmware, read for the protocol | — |

A new headless module lives in `lib/<Module>/src/` so the native test build compiles it (`test_build_src = no` leaves `src/` out), gets a `test/test_<module>/` folder, and its include path in `[env:unit-tests]` of `platformio.ini`.
