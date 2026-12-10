# Product

What VESCGauge is and what each screen shows. Entry point: `AGENTS.md`.

## What it is

VESCGauge is the instrument cluster of a light electric vehicle driven by a VESC motor controller.
It is one round 2.1 inch touch display (480 by 480) with an ESP32-S3 behind it, mounted where a speedometer would sit.
The first vehicle is the owner's experimental pocket bike: small, very light and with far more power than the frame suggests.
Nothing in the firmware assumes a bike. Any vehicle with one VESC (or several on CAN behind one) works: scooter, kart, board, boat.

It does four jobs:

- **Instrument.** Reads telemetry from the VESC over UART and shows speed, power, regeneration, temperatures, battery and faults on dashboards the rider swipes between.
- **Lights.** Reads the handlebar switches through an IO expander and drives headlight, taillight, brake light and turn signals (docs/hardware.md).
- **Ambient light.** Steers a WLED controller on the vehicle over ESP-NOW, with automations that pick an effect and a brightness from what the vehicle is doing: standing still, riding, fast, braking, hot, faulted (docs/wled.md).
- **Settings.** Everything the rider may change is set on the display itself and kept across power cycles (docs/settings.md).

It is read-only towards the VESC by default: it never sends a command that moves the motor (AGENTS.md, rule 11).

## The look

Cyberpunk, Japanese, serious corporate.
Black ground, white type, one hard accent red (`0xb70202`), straight edges, no rounded corners, no gradients.
Big italic expanded numerals (Crixus Expanded Italic) for the hero value, Manrope for small text.
Motion is short and linear: fades and slides, never bounces.
The boot screens (`boot`, `boot_red`) set the tone: the brand bar slides in, `INITIALIZING...` with a square spinner, then a fade to the first dashboard.
The full design language, colours and type scale are in `docs/ui.md`, The look.

## Screens

| Screen | Shows | State |
| --- | --- | --- |
| Boot | Brand bar, logo, `INITIALIZING...`, fades to the dashboards after 8 s | Ready (`boot_red` is the one shown; `boot` is the black variant) |
| Dashboards | Swipe left and right between dashboard pages | Ready; bringing the last page back after a reboot waits for settings (docs/ui.md, Dashboards) |
| Pocket bike dashboard | Speed as the hero number, power out and regen as one arc around the left, battery around the right, power in kW, motor and controller temperature, voltage, a fault banner | Ready, checked in screenshots, not yet on the display |
| Other dashboards | Trip (distance, energy used and regenerated, Wh/km), thermal (bars against limits, duty), a minimal speed-only page | Ready, checked in screenshots, not yet on the display |
| Settings | Units, gauge scales, temperature limits, VESC link, WLED link and automations | Planned (docs/settings.md) |

A dashboard never moves while the rider uses it: link lost, fault and warnings are overlays or colour changes, not new rows.
Settings open only while the vehicle stands still.

## What it is not

Not a VESC Tool replacement: no motor configuration, no firmware updates of the VESC.
Not a phone app: no Bluetooth or Wi-Fi network use, ESP-NOW only.
Not a logger yet: the SD card driver exists but nothing records (docs/backlog.md).
