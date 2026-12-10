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
| VESC-2 | Read BMS values (`BMS_GET_VALUES`) for cell voltages when a VESC BMS is on CAN | Cell min, max and spread are already subjects but nothing fills them | M |
| VESC-3 | Bench check of the client against the real VESC: timing of replies at 20 Hz, CRC error rate with the motor running | Unit tests cannot show electrical noise or firmware timing | S |

## UI

| Id | Item | Why | Complexity |
| --- | --- | --- | --- |
| UI-1 | Profile buttons switch VESC current profiles or dashboard pages | The buttons are read but do nothing | M |
| UI-2 | Night colour scheme (dimmed whites, red accents only) | Night riding | S |
| UI-3 | XML interaction tests with reference screenshots (`lvglpro run-all-tests`) in a CI job with a licence token | Screenshots are checked by eye today | M |
| UI-4 | Japanese secondary labels (速度, 出力, 回生, 温度, 電池) with a CJK font subset to just those glyphs | The look calls for them; Crixus and Manrope have no CJK glyphs and a full CJK font is megabytes | S |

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
| WLED-3 | Send without blocking the loop: with channel scan on, one command busy-waits up to 14 channels × 3 sends × 10 ms for the send callbacks | A scan can hold the main loop for hundreds of milliseconds, delaying VESC reads | S |
| WLED-4 | Find WLED's channel once (scan until the first delivered unicast) and remember it | Scanning every packet is slow; needs WLED-1 for a delivery check | M |
