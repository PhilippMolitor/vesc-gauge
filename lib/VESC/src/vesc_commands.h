#pragma once

// Payload encoders and reply parsers for the commands the gauge uses (docs/vesc.md, Commands).
// Parsers take the whole payload (command id first), return false on a wrong command, a short or a
// malformed payload, and never read past its end. Values come out in SI units.
// Headless: standard library only.

#include <cstddef>
#include <cstdint>

#include "vesc_protocol.h"

namespace vesc {

// A received payload: command id, then fields. Only valid while the callback that got it runs.
struct Packet {
  const uint8_t* data { nullptr };
  size_t size { 0 };

  bool empty() const noexcept { return size == 0 || data == nullptr; }
  Command command() const noexcept { return empty() ? Command::FW_VERSION : static_cast<Command>(data[0]); }
  // The fields after the command id.
  const uint8_t* body() const noexcept { return empty() ? nullptr : data + 1; }
  size_t bodySize() const noexcept { return empty() ? 0 : size - 1; }
};

struct FirmwareInfo {
  uint8_t major { 0 };
  uint8_t minor { 0 };
  char hardwareName[32] {};
  uint8_t uuid[12] {};
  bool hasUuid { false };
  uint8_t testVersion { 0 }; // 0 for a release build
};

// GET_VALUES and GET_VALUES_SELECTIVE. Bits of `mask` say which fields the VESC sent.
namespace values_bit {
  constexpr uint32_t TEMP_FET = 1u << 0;
  constexpr uint32_t TEMP_MOTOR = 1u << 1;
  constexpr uint32_t CURRENT_MOTOR = 1u << 2;
  constexpr uint32_t CURRENT_IN = 1u << 3;
  constexpr uint32_t CURRENT_ID = 1u << 4;
  constexpr uint32_t CURRENT_IQ = 1u << 5;
  constexpr uint32_t DUTY = 1u << 6;
  constexpr uint32_t ERPM = 1u << 7;
  constexpr uint32_t VOLTAGE_IN = 1u << 8;
  constexpr uint32_t AH = 1u << 9;
  constexpr uint32_t AH_CHARGED = 1u << 10;
  constexpr uint32_t WH = 1u << 11;
  constexpr uint32_t WH_CHARGED = 1u << 12;
  constexpr uint32_t TACHOMETER = 1u << 13;
  constexpr uint32_t TACHOMETER_ABS = 1u << 14;
  constexpr uint32_t FAULT = 1u << 15;
  constexpr uint32_t PID_POS = 1u << 16;
  constexpr uint32_t CONTROLLER_ID = 1u << 17;
  constexpr uint32_t TEMP_MOSFETS = 1u << 18;
  constexpr uint32_t VD = 1u << 19;
  constexpr uint32_t VQ = 1u << 20;
  constexpr uint32_t STATUS = 1u << 21;
}

struct Values {
  uint32_t mask { 0 };
  float tempFet { 0 }; // °C
  float tempMotor { 0 }; // °C
  float currentMotor { 0 }; // A, average since the last read
  float currentIn { 0 }; // A, battery side, negative while regenerating
  float currentId { 0 };
  float currentIq { 0 };
  float duty { 0 }; // -1 to 1
  float erpm { 0 };
  float voltageIn { 0 }; // V
  float ah { 0 };
  float ahCharged { 0 };
  float wh { 0 };
  float whCharged { 0 };
  int32_t tachometer { 0 };
  int32_t tachometerAbs { 0 };
  FaultCode fault { FaultCode::NONE };
  float pidPos { 0 };
  uint8_t controllerId { 0 };
  float tempMosfet1 { 0 };
  float tempMosfet2 { 0 };
  float tempMosfet3 { 0 };
  float vd { 0 };
  float vq { 0 };
  uint8_t status { 0 }; // bit 0 timeout, bit 1 kill switch

  bool has(uint32_t bit) const noexcept { return (mask & bit) != 0; }
};

// GET_VALUES_SETUP and GET_VALUES_SETUP_SELECTIVE: vehicle terms, summed over every VESC on CAN.
namespace setup_bit {
  constexpr uint32_t TEMP_FET = 1u << 0;
  constexpr uint32_t TEMP_MOTOR = 1u << 1;
  constexpr uint32_t CURRENT_MOTOR = 1u << 2;
  constexpr uint32_t CURRENT_IN = 1u << 3;
  constexpr uint32_t DUTY = 1u << 4;
  constexpr uint32_t ERPM = 1u << 5;
  constexpr uint32_t SPEED = 1u << 6;
  constexpr uint32_t VOLTAGE_IN = 1u << 7;
  constexpr uint32_t BATTERY_LEVEL = 1u << 8;
  constexpr uint32_t AH = 1u << 9;
  constexpr uint32_t AH_CHARGED = 1u << 10;
  constexpr uint32_t WH = 1u << 11;
  constexpr uint32_t WH_CHARGED = 1u << 12;
  constexpr uint32_t DISTANCE = 1u << 13;
  constexpr uint32_t DISTANCE_ABS = 1u << 14;
  constexpr uint32_t PID_POS = 1u << 15;
  constexpr uint32_t FAULT = 1u << 16;
  constexpr uint32_t CONTROLLER_ID = 1u << 17;
  constexpr uint32_t NUM_VESCS = 1u << 18;
  constexpr uint32_t WH_LEFT = 1u << 19;
  constexpr uint32_t ODOMETER = 1u << 20;
  constexpr uint32_t UPTIME = 1u << 21;
}

struct SetupValues {
  uint32_t mask { 0 };
  float tempFet { 0 }; // °C, hottest
  float tempMotor { 0 }; // °C, hottest
  float currentMotor { 0 }; // A, all motors
  float currentIn { 0 }; // A, battery side, all VESCs, negative while regenerating
  float duty { 0 }; // -1 to 1
  float erpm { 0 };
  float speed { 0 }; // m/s, from the VESC's wheel and gearing setup
  float voltageIn { 0 }; // V
  float batteryLevel { 0 }; // 0 to 1
  float ah { 0 };
  float ahCharged { 0 };
  float wh { 0 };
  float whCharged { 0 };
  float distance { 0 }; // m, since the VESC booted
  float distanceAbs { 0 }; // m
  float pidPos { 0 };
  FaultCode fault { FaultCode::NONE };
  uint8_t controllerId { 0 };
  uint8_t numVescs { 0 };
  float whLeft { 0 };
  uint32_t odometer { 0 }; // m
  uint32_t uptimeMs { 0 };

  bool has(uint32_t bit) const noexcept { return (mask & bit) != 0; }
};

// Request bodies. Each returns the body size written to out (0 when it does not fit).
size_t encodeSelectiveMask(uint32_t mask, uint8_t* out, size_t capacity) noexcept;
size_t encodeCurrent(float amps, uint8_t* out, size_t capacity) noexcept; // SET_CURRENT, SET_CURRENT_BRAKE
size_t encodeDuty(float duty, uint8_t* out, size_t capacity) noexcept; // SET_DUTY, -1 to 1
size_t encodeErpm(int32_t erpm, uint8_t* out, size_t capacity) noexcept; // SET_RPM
size_t encodeHandbrake(float amps, uint8_t* out, size_t capacity) noexcept; // SET_HANDBRAKE

// Reply parsers.
bool parseFirmwareInfo(const Packet& packet, FirmwareInfo& out) noexcept;
// Thermal limits from GET_MCCONF (docs/vesc.md, Thermal limits). The VESC cuts motor current linearly
// between start and end; past end it stops with an over-temperature fault. Drive (positive) current
// starts earlier: accelDecrease pulls both temperatures towards 25 °C, keeping braking for longer.
struct ThermalLimits {
  float fetStartC { 0 };
  float fetEndC { 0 };
  float motorStartC { 0 };
  float motorEndC { 0 };
  float accelDecrease { 0 }; // 0 to 1
  uint32_t signature { 0 }; // MCCONF_SIGNATURE the reply carried
};

// One temperature ramp: full current below startC, none from endC.
struct ThermalRamp {
  float startC { 0 };
  float endC { 0 };
};

// The ramp the VESC applies to drive current: utils_map(l_temp_accel_dec, 0, 1, start, 25) in mc_interface.c.
ThermalRamp driveRamp(float startC, float endC, float accelDecrease) noexcept;

// GET_MCCONF. The serialized config changes with every firmware; only its first fields matter here.
// The layout comes from the signature when it is a known one, else from the firmware version (fw may be
// null). The values must be plausible (0 < start < end <= 200 °C), or the reply is refused.
bool parseThermalLimits(const Packet& packet, const FirmwareInfo* fw, ThermalLimits& out) noexcept;

// GET_MCCONF_TEMP: the limits the VESC runs with right now, which are the stored ones unless a SET_MCCONF_TEMP
// changed them since boot (docs/vesc.md, Profiles). SET_MCCONF_TEMP takes the same fields back.
struct McconfTemp {
  float currentMinScale { 1 }; // 0 to 1: share of the braking (regen) current limit
  float currentMaxScale { 1 }; // 0 to 1: share of the motor current limit
  float minErpm { 0 };
  float maxErpm { 0 };
  float minDuty { 0 };
  float maxDuty { 0 };
  float wattMin { 0 };
  float wattMax { 0 };
  float inCurrentMin { 0 }; // battery current limits, absent from the reply of older firmware
  float inCurrentMax { 0 };
  bool hasInCurrent { false };
};

// GET_MCCONF_TEMP reply. Refuses a short reply, a value that is not a number, scales outside 0 to 1 and a duty
// outside -1 to 1: SET_MCCONF_TEMP echoes these back, and a store must never write garbage.
bool parseMcconfTemp(const Packet& packet, McconfTemp& out) noexcept;
// SET_MCCONF_TEMP body for these limits. `store` writes them to the VESC's flash (a default that survives a reboot),
// otherwise they last until it reboots. `forwardCan` hands them on to every other VESC on the CAN bus, `ack` asks
// for a reply. Returns the body size written (0 when it does not fit).
size_t encodeSetMcconfTemp(const McconfTemp& limits, bool store, bool forwardCan, bool ack, uint8_t* out, size_t capacity) noexcept;

// GET_VALUES (all fields up to the payload's end) or GET_VALUES_SELECTIVE (fields of its mask).
bool parseValues(const Packet& packet, Values& out) noexcept;
// GET_VALUES_SETUP or GET_VALUES_SETUP_SELECTIVE.
bool parseSetupValues(const Packet& packet, SetupValues& out) noexcept;
// PING_CAN: the CAN ids that answered. Returns how many were written to ids (at most capacity).
bool parsePingCan(const Packet& packet, uint8_t* ids, size_t capacity, size_t& count) noexcept;
// PRINT and LISP_PRINT: copies the text (terminated, truncated to fit).
bool parsePrint(const Packet& packet, char* out, size_t outSize) noexcept;

}
