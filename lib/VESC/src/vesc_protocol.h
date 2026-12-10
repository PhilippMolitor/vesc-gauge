#pragma once

// VESC wire protocol constants. Numbers from the VESC firmware's datatypes.h (docs/vesc.md).
// Headless: standard library only.

#include <cstddef>
#include <cstdint>

namespace vesc {

// Largest payload (command id + fields) the decoder accepts. Bigger frames (configurations) are skipped.
constexpr size_t MAX_PAYLOAD = 512;
// Start byte, up to 3 length bytes, CRC (2), end byte.
constexpr size_t MAX_FRAME_OVERHEAD = 1 + 3 + 2 + 1;
constexpr size_t MAX_FRAME = MAX_PAYLOAD + MAX_FRAME_OVERHEAD;

constexpr uint8_t FRAME_START_SHORT = 2; // 8-bit length
constexpr uint8_t FRAME_START_MEDIUM = 3; // 16-bit length
constexpr uint8_t FRAME_START_LONG = 4; // 24-bit length
constexpr uint8_t FRAME_END = 3;

enum class Command : uint8_t {
  FW_VERSION = 0,
  JUMP_TO_BOOTLOADER = 1,
  ERASE_NEW_APP = 2,
  WRITE_NEW_APP_DATA = 3,
  GET_VALUES = 4,
  SET_DUTY = 5,
  SET_CURRENT = 6,
  SET_CURRENT_BRAKE = 7,
  SET_RPM = 8,
  SET_POS = 9,
  SET_HANDBRAKE = 10,
  SET_DETECT = 11,
  SET_SERVO_POS = 12,
  SET_MCCONF = 13,
  GET_MCCONF = 14,
  GET_MCCONF_DEFAULT = 15,
  SET_APPCONF = 16,
  GET_APPCONF = 17,
  GET_APPCONF_DEFAULT = 18,
  SAMPLE_PRINT = 19,
  TERMINAL_CMD = 20,
  PRINT = 21,
  ROTOR_POSITION = 22,
  EXPERIMENT_SAMPLE = 23,
  DETECT_MOTOR_PARAM = 24,
  DETECT_MOTOR_R_L = 25,
  DETECT_MOTOR_FLUX_LINKAGE = 26,
  DETECT_ENCODER = 27,
  DETECT_HALL_FOC = 28,
  REBOOT = 29,
  ALIVE = 30,
  GET_DECODED_PPM = 31,
  GET_DECODED_ADC = 32,
  GET_DECODED_CHUK = 33,
  FORWARD_CAN = 34,
  SET_CHUCK_DATA = 35,
  CUSTOM_APP_DATA = 36,
  NRF_START_PAIRING = 37,
  GET_VALUES_SETUP = 47,
  SET_MCCONF_TEMP = 48,
  SET_MCCONF_TEMP_SETUP = 49,
  GET_VALUES_SELECTIVE = 50,
  GET_VALUES_SETUP_SELECTIVE = 51,
  PING_CAN = 62,
  GET_IMU_DATA = 65,
  SET_CURRENT_REL = 84,
  BMS_GET_VALUES = 96,
  SET_ODOMETER = 110,
  GET_BATTERY_CUT = 115,
  GET_STATS = 128,
  RESET_STATS = 129,
  LISP_PRINT = 135,
  SHUTDOWN = 156,
};

enum class FaultCode : uint8_t {
  NONE = 0,
  OVER_VOLTAGE,
  UNDER_VOLTAGE,
  DRV,
  ABS_OVER_CURRENT,
  OVER_TEMP_FET,
  OVER_TEMP_MOTOR,
  GATE_DRIVER_OVER_VOLTAGE,
  GATE_DRIVER_UNDER_VOLTAGE,
  MCU_UNDER_VOLTAGE,
  BOOTING_FROM_WATCHDOG_RESET,
  ENCODER_SPI,
  ENCODER_SINCOS_BELOW_MIN_AMPLITUDE,
  ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE,
  FLASH_CORRUPTION,
  HIGH_OFFSET_CURRENT_SENSOR_1,
  HIGH_OFFSET_CURRENT_SENSOR_2,
  HIGH_OFFSET_CURRENT_SENSOR_3,
  UNBALANCED_CURRENTS,
  BRK,
  RESOLVER_LOT,
  RESOLVER_DOS,
  RESOLVER_LOS,
  FLASH_CORRUPTION_APP_CFG,
  FLASH_CORRUPTION_MC_CFG,
  ENCODER_NO_MAGNET,
  ENCODER_MAGNET_TOO_STRONG,
  PHASE_FILTER,
  ENCODER_FAULT,
  LV_OUTPUT_FAULT,
};

// Short upper-case name for a fault, for the fault banner. Never null.
const char* faultName(FaultCode code) noexcept;

}
