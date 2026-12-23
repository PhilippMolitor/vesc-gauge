# Backlog

Later work. One line per item. Done items are deleted, not ticked. Ids are never reused. No TODO or FIXME comments in new code (AGENTS.md, rule 8).

Complexity:

- XS: one file, mechanical, no judgment.
- S: a few files, the pattern already exists.
- M: several files or a small design choice.
- L: new module, protocol or product change. Needs a plan first.

## Hardware

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| HW-1 | Confirm the PCF8575 pin map and polarities against the real wiring (`vehicle::PinMap`) | The map is a proposal; the old one used pin 8 twice | XS |
| HW-2 | Gauge backlight dimming from the ambient light or the headlight switch | A full-bright panel blinds at night | S |

## VESC

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| VESC-1 | Fallback to `GET_VALUES` with speed computed from motor poles, gearing and wheel size when a firmware does not answer `GET_VALUES_SETUP_SELECTIVE` | Very old VESC firmware lacks it | M |
| VESC-4 | Speed and power limits in a profile (`wattMax`, `maxErpm`, input current) | A profile only scales motor and brake current today; restoring "no limit" needs a captured base config | M |
| VESC-5 | Bench check of profile switching on the real VESC: Set, Set as default, read-back, CAN forwarding, behaviour after a power cycle | The unit tests use a fake client; no real VESC has answered these commands yet | S |
| VESC-6 | Profile names the rider can edit | Four fixed names (Eco, City, Sport, Max) | S |
| VESC-3 | Bench check of the client against the real VESC: timing of replies at 20 Hz, CRC error rate with the motor running | Unit tests cannot show electrical noise or firmware timing | S |

## UI

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| UI-1 | Handlebar profile buttons step through the VESC profiles (the settings screen already sets them) or dashboard pages | The buttons are read but do nothing | S |
| UI-6 | Check the BMS page on a real pack: the sign of the battery current, the cell count past 24, the status text, and how the page reads in daylight | The page is checked in the simulator only; no pack has driven it yet | S |
| UI-2 | Night colour scheme (dimmed whites, red accents only) | Night riding | S |
| UI-3 | XML interaction tests with reference screenshots (`lvglpro run-all-tests`) in a CI job with a licence token | Screenshots are checked by eye today | M |
| UI-4 | Bitmap fonts for the other live numbers (kW, temperatures, percent) on the gauge pages, limited to digits, `+`, `-`, `.`, `°`, `%` | They still use Tiny TTF, which rasterises into the LVGL heap; the speed digits already moved | S |

## Rendering

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| REN-2 | Tear-free mode: LVGL in direct mode on two PSRAM frame buffers, swapped at vsync, compared against today's partial mode for FPS | One frame buffer can tear; direct mode draws in PSRAM, so it may be slower | M |
| REN-3 | Asynchronous flush: copy the draw buffer to the frame buffer with GDMA and draw into a second draw buffer meanwhile | The CPU copy of each area blocks drawing; a first try broke the panel's scan-out (docs/rendering.md, Measured on the board), so it needs a lower pixel clock or paced copies | M |
| REN-4 | Two LVGL draw units (`LV_USE_OS` FreeRTOS, `LV_DRAW_SW_DRAW_UNIT_CNT` 2) with the second draw thread pinned away from the bounce-buffer interrupt | Unpinned, a first try gave no gain in a swipe (docs/rendering.md, Measured on the board) | M |
| REN-5 | Measure on the board in `release-with-perf`: FPS and CPU of a swipe and a steady page, internal heap, LVGL heap peak, unused `lvgl` stack; then size `LV_MEM_SIZE` and the stack | Today's sizes are estimates; only the board shows the real numbers | S |
| REN-7 | Build the ESP-IDF libraries with a 64 KB data cache and 64 byte lines (`custom_sdkconfig`) | PSRAM-heavy drawing misses the 32 KB cache often; costs a full framework rebuild | M |
| REN-8 | ESP32-S3 SIMD fill and blend routines for RGB565 (`LV_USE_DRAW_SW_ASM` custom, as in Espressif's LVGL port) | Fills and blends are most of the drawing time | M |
| REN-9 | Loop code writes subjects without waiting for the frame being drawn (try the lock, or hand values to the LVGL task through a queue) | During a swipe each `lvgl_locked` on the loop waits up to a frame, about 70 ms, which delays telemetry and lights | M |
| REN-10 | Find the one frame of about 120 ms in each swipe, where the snap animation starts: the first strip takes about 55 ms longer than in the other frames | Without it a swipe has one visible hitch; not yet checked whether it exists without the swipe cache | S |
| REN-11 | Lower the panel pixel clock from 16 MHz to 12 MHz, check for flicker | Frees about 14 % of the PSRAM bus for drawing; the panel refresh falls to about 44 Hz | S |
| REN-12 | Read the boot times on the board (`release-with-perf` logs `boot screen up at` and each `ui build step`), and check by eye that the boot animation does not hitch | The boot order and the event-list fix are checked on the host only (docs/architecture.md, Boot) | XS |

## Logging

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| LOG-1 | Ride log to the SD card (CSV of telemetry at 10 Hz) | The SD driver exists and nothing uses it | M |
| LOG-2 | Real-time clock set from a phone or the WLED's NTP time | Log timestamps; the RTC driver exists | M |

## WLED

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| WLED-1 | Unicast to one WLED by MAC instead of broadcast, with the ESP-NOW acknowledgement as delivery check | Broadcast reaches every WLED around and has no delivery check | S |
| WLED-2 | Turn signals mirrored on the WLED strip (segment effects) | Visible indicators on the strip | M |
| WLED-4 | Find WLED's channel once (scan until the first delivered unicast) and remember it | Scanning every packet is slow; needs WLED-1 for a delivery check | M |
