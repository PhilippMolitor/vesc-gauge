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
| I2C (`Wire`) | SDA 15, SCL 7 | CST820 touch, PCF85063 clock, TCA9554 board expander, PCF8575 vehicle expander |
| RGB parallel | board-fixed | ST7701 panel, two DMA frame buffers in internal RAM |
| Wi-Fi radio | — | ESP-NOW to WLED only, station mode, no network join (docs/wled.md) |

## Board IO expander (TCA9554)

Owned by the board: panel reset and backlight, buzzer (`PIN_TCA9554PWR_BUZZER`, switched off at boot).
Driver: `src/drivers/tca9554pwr/`.

## Vehicle IO expander (PCF8575)

A PCF8575 at I2C address `0x20` connects the vehicle: lights out, handlebar switches in.
Its interrupt line (falling edge) goes to GPIO `PIN_PCF8575_INTERRUPT`; the interrupt only sets a flag and the 60 Hz vehicle task reads the expander.
Pins, from `src/settings.h`:

| Pin | Function | Direction |
| --- | --- | --- |
| 1 | Headlight | out |
| 2 | Taillight | out |
| 3 | Brake light | out |
| 4 | Turn signal left | out |
| 5 | Turn signal right | out |
| 6 | Profile up button | in |
| 7 | Profile down button | in |
| 8 | Lights switch | in |
| 8 | Turn signal switch left | in |
| 9 | Turn signal switch right | in |

These assignments are placeholders: the lights switch and the left turn switch share pin 8, and the interrupt GPIO 0 is the boot strap pin. The real wiring is open (docs/backlog.md, HW-1).

## Power

The board reads its own supply on an ADC pin (`src/drivers/battery/`); that is the gauge's supply, not the traction battery. The traction battery comes from the VESC.

## Wiring the VESC

VESC UART port to UART1: VESC TX to GPIO 44, VESC RX to GPIO 43, common ground. 3.3 V logic on both sides.
The VESC's UART app must be enabled in VESC Tool (App Settings, General, App to Use: UART or PPM and UART) at 115200 baud.
Several VESCs on CAN behind the one on UART are reached by CAN forwarding (docs/vesc.md, CAN).
