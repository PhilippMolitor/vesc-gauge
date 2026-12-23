# Hardware

The board, its buses and what is wired where. Entry point: `AGENTS.md`.

## Board

Waveshare ESP32-S3-Touch-LCD-2.1: ESP32-S3 (dual core, 240 MHz), 8 MB PSRAM, a round 480 by 480 IPS panel on an ST7701 RGB interface, a CST820 capacitive touch controller, a PCF85063 real-time clock, a TCA9554 IO expander for board functions, a microSD slot, a buzzer and a battery input.
The PlatformIO board definition is `boards/waveshare_esp32s3_touch_lcd_21.json`; its pin names are in `include/waveshare_esp32s3_touch_lcd_21/pins_arduino.h`.

## Buses

| Bus | Pins | Used by |
| --- | --- | --- |
| UART1 (`Serial1`) | RX 44, TX 43, 115200 baud | The VESC (docs/vesc.md) |
| USB CDC (`Serial`) | native USB | Logs and the serial monitor |
| I2C (`Wire`), 400 kHz | SDA 15, SCL 7 | CST820 touch, PCF85063 clock, TCA9554 board expander, PCF8575 vehicle expander |
| RGB parallel | board-fixed | ST7701 panel, one frame buffer in PSRAM fed through internal bounce buffers (docs/rendering.md) |
| Wi-Fi radio | — | ESP-NOW to WLED only, station mode, no network join (docs/wled.md) |

## Board IO expander (TCA9554)

Owned by the board: panel reset and backlight, buzzer (`PIN_TCA9554PWR_BUZZER`, switched off at boot).
Driver: `src/drivers/tca9554pwr/`.

## Vehicle IO expander (PCF8575)

An optional PCF8575 connects the vehicle: lights out, handlebar switches in.
It may sit on any I2C address from `0x21` to `0x27`: the firmware finds it there. `0x20` is taken by the board's own TCA9554, so the PCF8575 must not be strapped to it (A0 to A2 all low). `PCF8575_ADDRESS` in `src/board_config.h` pins one address instead; `0` means search.
It is polled at 60 Hz by the vehicle task (one 2-byte I2C read, about 60 µs); its interrupt line is not used, so it can stay unconnected. Polling gives a steady rate for debouncing and blinking, and keeps GPIO 0 (a boot strap pin) free.
Without the expander the lights stay off and the rest of the firmware runs as usual (docs/architecture.md, Optional parts).

The pin map and polarities are one table, `vehicle::PinMap` in `src/logic/vehicle/vehicle_logic.h`:

| Pin | Function | Direction |
| --- | --- | --- |
| 0 | Headlight | out |
| 1 | Taillight | out |
| 2 | Brake light | out |
| 3 | Turn signal left | out |
| 4 | Turn signal right | out |
| 8 | Lights switch | in |
| 9 | Turn signal switch left | in |
| 10 | Turn signal switch right | in |
| 11 | Profile up button | in |
| 12 | Profile down button | in |

Inputs are active-low: a switch pulls its pin to ground, the PCF8575's weak pull-up holds it high otherwise. Outputs are active-high: a light is on when its pin is high. The PCF8575 sources almost no current, so each output drives a transistor or MOSFET stage, never a lamp.
The map is a proposal until checked against the real wiring (docs/backlog.md, HW-1).

### Behaviour

- Lights switch on: headlight and taillight on.
- Turn switch left or right: that side blinks at 80 per minute (750 ms period), starting with the lamp on. Released: off. Both at once: hazard, both sides blink.
- Brake light: on while the VESC reports regenerative braking (motor current below −3 A, off again above −1 A), and never while the VESC link is not ok.
- Profile buttons: one event per press, debounced; nothing uses them yet (docs/backlog.md, UI-1).
- Every switch is debounced for 30 ms. A switch already on at boot is taken as is.

The logic is headless (`vehicle::Lights`, `vehicle::BrakeDetector`, tested in `test/test_vehicle/`); `src/vehicle/vehicle.*` only reads and writes the port. The UI gets `periph_lights_enabled`, `periph_headlight`, `periph_taillight`, `periph_breaklight` and `periph_turnsignal` (-1 left, 0 off, 1 right, 2 hazard).

## Power

The board reads its own supply on an ADC pin (`src/drivers/battery/`); that is the gauge's supply, not the traction battery. The traction battery comes from the VESC.

## Wiring the VESC

VESC UART port to UART1: VESC TX to GPIO 44, VESC RX to GPIO 43, common ground. 3.3 V logic on both sides.
The VESC's UART app must be enabled in VESC Tool (App Settings, General, App to Use: UART or PPM and UART) at 115200 baud.
Several VESCs on CAN behind the one on UART are reached by CAN forwarding (docs/vesc.md, CAN).
