#pragma once

#include <stddef.h>
#include <stdint.h>

constexpr uint8_t ANALOG_READ_RESOLUTION = 12;

// Vehicle IO expander (PCF8575) on the shared I2C bus, optional. 0 looks on 0x21 to 0x27; 0x20 is the
// board's TCA9554. Pin map and polarities: vehicle::PinMap (docs/hardware.md, Vehicle IO expander).
constexpr uint8_t PCF8575_ADDRESS = 0;
