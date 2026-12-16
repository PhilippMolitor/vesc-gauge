# Product

What VESCGauge is and what each screen shows. Entry point: `AGENTS.md`.

## What it is

VESCGauge is the instrument cluster of a light electric vehicle driven by a VESC motor controller.
It is one round 2.4 inch touch display (480 by 480) with an ESP32-S3 behind it, mounted where a speedometer would sit.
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
Big italic expanded numerals (Crixus Expanded Italic) for the hero value, Manrope for small text, heavy Japanese stamps (Dela Gothic One) beside the English captions.
Motion is short and linear: fades and slides, never bounces.
The boot screens (`boot`, `boot_red`) set the tone: the brand bar slides in, `INITIALIZING...` with a square spinner, then a fade to the first dashboard.
The full design language, colours and type scale are in `docs/ui.md`, The look.

## Screens

| Screen | Shows | State |
| --- | --- | --- |
| Boot | Brand bar, logo, `INITIALIZING...`, fades to the dashboards after 8 s | Ready (`boot_red` is the one shown; `boot` is the black variant) |
| Dashboards | Swipe left and right between alternative gauge designs; up for technical stats, down for settings while standing | Ready; bringing the last page back after a reboot waits for settings (docs/ui.md, Dashboards) |
| Pocket bike dashboard | Speed as the hero number, power out and regen as one arc around the left, battery around the right, power in kW, motor and controller temperature, voltage, a fault banner | Ready, checked in screenshots, not yet on the display |
| Other gauge designs | The same essentials in three other looks: HUD (fighter cockpit), Ring (a modern round speedometer), Terminal (a monospaced data terminal) | Ready, checked in screenshots and the simulator, not yet on the display |
| Thermal alert | On every gauge page: an amber 過熱 band with what limits power and the drive power left, and an amber rim, while the VESC reduces power for heat; red 遮断 at cut off (docs/ui.md, Thermal alert) | Ready, checked in screenshots and the simulator, not yet on the display |
| Technical stats | Two pages: live (every value in a grid, currents, duty, fault code, limit bars, the link state) and session (the VESC's on-time, distance and energy used and regenerated since it powered on, ride time, average and top speed, peak power and regen, hottest temperatures) | Ready, checked in screenshots and the simulator, not yet on the display |
| Settings | Units, gauge scales, fallback temperature limits, VESC profiles (set until reboot or set as default), WLED link and automations, on a menu of five rows that follow the round panel with one short page each; opened by swiping down while standing, left by swiping left | Ready, checked in the simulator and in rendered screens, not yet on the display or a real VESC (docs/settings.md) |

A dashboard never moves while the rider uses it: link lost, fault and warnings are overlays or colour changes, not new rows.
Settings open only while the vehicle stands still.

## What it is not

Not a VESC Tool replacement: no motor configuration, no firmware updates of the VESC.
Not a phone app: no Bluetooth or Wi-Fi network use, ESP-NOW only.
Not a logger yet: the SD card driver exists but nothing records (docs/backlog.md).
