#pragma once

#include <stddef.h>
#include <stdint.h>

constexpr uint8_t ANALOG_READ_RESOLUTION = 12;

// Vehicle IO expander (PCF8575) on the shared I2C bus. Its pin map and polarities are
// vehicle::PinMap in src/vehicle/vehicle_logic.h (docs/hardware.md, Vehicle IO expander).
constexpr uint8_t PCF8575_ADDRESS = 0x20;
