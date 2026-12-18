#include "vesc_commands.h"

#include <cmath>

#include "vesc_codec.h"

namespace vesc {

const char* faultName(FaultCode code) noexcept
{
  switch (code) {
  case FaultCode::NONE: return "NONE";
  case FaultCode::OVER_VOLTAGE: return "OVER VOLTAGE";
  case FaultCode::UNDER_VOLTAGE: return "UNDER VOLTAGE";
  case FaultCode::DRV: return "DRV";
  case FaultCode::ABS_OVER_CURRENT: return "OVER CURRENT";
  case FaultCode::OVER_TEMP_FET: return "FET OVER TEMP";
  case FaultCode::OVER_TEMP_MOTOR: return "MOTOR OVER TEMP";
  case FaultCode::GATE_DRIVER_OVER_VOLTAGE: return "GATE DRV OVER V";
  case FaultCode::GATE_DRIVER_UNDER_VOLTAGE: return "GATE DRV UNDER V";
  case FaultCode::MCU_UNDER_VOLTAGE: return "MCU UNDER VOLTAGE";
  case FaultCode::BOOTING_FROM_WATCHDOG_RESET: return "WATCHDOG RESET";
  case FaultCode::ENCODER_SPI: return "ENCODER SPI";
  case FaultCode::ENCODER_SINCOS_BELOW_MIN_AMPLITUDE: return "SINCOS LOW";
  case FaultCode::ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE: return "SINCOS HIGH";
  case FaultCode::FLASH_CORRUPTION: return "FLASH CORRUPT";
  case FaultCode::HIGH_OFFSET_CURRENT_SENSOR_1: return "CURRENT SENSOR 1";
  case FaultCode::HIGH_OFFSET_CURRENT_SENSOR_2: return "CURRENT SENSOR 2";
  case FaultCode::HIGH_OFFSET_CURRENT_SENSOR_3: return "CURRENT SENSOR 3";
  case FaultCode::UNBALANCED_CURRENTS: return "UNBALANCED CURRENT";
  case FaultCode::BRK: return "BRK";
  case FaultCode::RESOLVER_LOT: return "RESOLVER LOT";
  case FaultCode::RESOLVER_DOS: return "RESOLVER DOS";
  case FaultCode::RESOLVER_LOS: return "RESOLVER LOS";
  case FaultCode::FLASH_CORRUPTION_APP_CFG: return "APP CFG CORRUPT";
  case FaultCode::FLASH_CORRUPTION_MC_CFG: return "MC CFG CORRUPT";
  case FaultCode::ENCODER_NO_MAGNET: return "ENCODER NO MAGNET";
  case FaultCode::ENCODER_MAGNET_TOO_STRONG: return "ENCODER MAGNET";
  case FaultCode::PHASE_FILTER: return "PHASE FILTER";
  case FaultCode::ENCODER_FAULT: return "ENCODER";
  case FaultCode::LV_OUTPUT_FAULT: return "LV OUTPUT";
  case FaultCode::ENCODER_SLIP: return "ENCODER SLIP";
  case FaultCode::OVERSPEED: return "OVERSPEED";
  case FaultCode::UNDERSPEED: return "UNDERSPEED";
  case FaultCode::ABS_OVERSPEED: return "ABS OVERSPEED";
  case FaultCode::THROTTLE_RANGE: return "THROTTLE RANGE";
  }
  return "UNKNOWN";
}

// Encoders

size_t encodeSelectiveMask(uint32_t mask, uint8_t* out, size_t capacity) noexcept
{
  Writer w(out, capacity);
  w.u32(mask);
  return w.ok() ? w.size() : 0;
}

size_t encodeCurrent(float amps, uint8_t* out, size_t capacity) noexcept
{
  Writer w(out, capacity);
  w.f32(amps, 1000.0f);
  return w.ok() ? w.size() : 0;
}

size_t encodeDuty(float duty, uint8_t* out, size_t capacity) noexcept
{
  Writer w(out, capacity);
  w.f32(duty, 100000.0f);
  return w.ok() ? w.size() : 0;
}

size_t encodeErpm(int32_t erpm, uint8_t* out, size_t capacity) noexcept
{
  Writer w(out, capacity);
  w.i32(erpm);
  return w.ok() ? w.size() : 0;
}

size_t encodeHandbrake(float amps, uint8_t* out, size_t capacity) noexcept
{
  Writer w(out, capacity);
  w.f32(amps, 1000.0f);
  return w.ok() ? w.size() : 0;
}

size_t encodeSetMcconfTemp(const McconfTemp& limits, bool store, bool forwardCan, bool ack, uint8_t* out, size_t capacity) noexcept
{
  Writer w(out, capacity);
  w.u8(store ? 1 : 0);
  w.u8(forwardCan ? 1 : 0);
  w.u8(ack ? 1 : 0);
  w.u8(0); // divide the wattage by the number of controllers: the limits are echoed as read
  w.f32Auto(limits.currentMinScale);
  w.f32Auto(limits.currentMaxScale);
  w.f32Auto(limits.minErpm);
  w.f32Auto(limits.maxErpm);
  w.f32Auto(limits.minDuty);
  w.f32Auto(limits.maxDuty);
  w.f32Auto(limits.wattMin);
  w.f32Auto(limits.wattMax);
  if (limits.hasInCurrent) {
    w.f32Auto(limits.inCurrentMin);
    w.f32Auto(limits.inCurrentMax);
  }
  return w.ok() ? w.size() : 0;
}

// Parsers

bool parseFirmwareInfo(const Packet& packet, FirmwareInfo& out) noexcept
{
  if (packet.empty() || packet.command() != Command::FW_VERSION)
    return false;
  Reader r(packet.body(), packet.bodySize());
  FirmwareInfo info {};
  info.major = r.u8();
  info.minor = r.u8();
  if (!r.ok())
    return false;
  // Older firmware stops after the version; newer adds the hardware name, UUID and more.
  if (!r.atEnd()) {
    if (r.cstring(info.hardwareName, sizeof(info.hardwareName)) && r.remaining() >= sizeof(info.uuid)) {
      r.bytes(info.uuid, sizeof(info.uuid));
      info.hasUuid = true;
      if (r.remaining() >= 2) {
        r.u8(); // pairing done
        info.testVersion = r.u8();
      }
    }
  }
  out = info;
  return true;
}

ThermalRamp driveRamp(float startC, float endC, float accelDecrease) noexcept
{
  const float dec = accelDecrease < 0.0f ? 0.0f : (accelDecrease > 1.0f ? 1.0f : accelDecrease);
  constexpr float AMBIENT_C = 25.0f;
  return ThermalRamp { startC + dec * (AMBIENT_C - startC), endC + dec * (AMBIENT_C - endC) };
}

namespace {

  // The temperature limits sit after the same 63 bytes in every layout since 5.03. From 6.05 they are
  // whole degrees in one byte each; before, float16 with scale 10. Checked against the release branches
  // of vedderb/bldc: confgenerator_serialize_mcconf.
  enum class MconfLayout : uint8_t { UNKNOWN, BYTE_TEMPS, F16_TEMPS };
  constexpr size_t MCCONF_TEMPS_OFFSET = 63;

  struct KnownSignature {
    uint32_t signature;
    MconfLayout layout;
  };
  constexpr KnownSignature KNOWN_SIGNATURES[] = {
    { 2525666056u, MconfLayout::F16_TEMPS }, // 5.03
    { 776184161u, MconfLayout::F16_TEMPS }, // 6.00, 6.02
    { 1065524471u, MconfLayout::BYTE_TEMPS }, // 6.05
    { 788332866u, MconfLayout::BYTE_TEMPS }, // 6.06
    { 1470992211u, MconfLayout::BYTE_TEMPS }, // 7.00
    { 471314414u, MconfLayout::BYTE_TEMPS }, // master, December 2026
  };

  MconfLayout layoutFor(uint32_t signature, const FirmwareInfo* fw) noexcept
  {
    for (const auto& k : KNOWN_SIGNATURES)
      if (k.signature == signature)
        return k.layout;
    if (fw == nullptr || fw->major == 0)
      return MconfLayout::UNKNOWN;
    const bool byteTemps = fw->major > 6 || (fw->major == 6 && fw->minor >= 5);
    return byteTemps ? MconfLayout::BYTE_TEMPS : MconfLayout::F16_TEMPS;
  }

  bool plausibleRamp(float start, float end) noexcept
  {
    return std::isfinite(start) && std::isfinite(end) && start > 0.0f && start < end && end <= 200.0f;
  }

}

bool parseThermalLimits(const Packet& packet, const FirmwareInfo* fw, ThermalLimits& out) noexcept
{
  if (packet.empty() || packet.command() != Command::GET_MCCONF)
    return false;
  Reader r(packet.body(), packet.bodySize());
  ThermalLimits t {};
  t.signature = r.u32();
  const MconfLayout layout = layoutFor(t.signature, fw);
  if (layout == MconfLayout::UNKNOWN || !r.skip(MCCONF_TEMPS_OFFSET - 4))
    return false;
  if (layout == MconfLayout::BYTE_TEMPS) {
    t.fetStartC = r.u8();
    t.fetEndC = r.u8();
    t.motorStartC = r.u8();
    t.motorEndC = r.u8();
  } else {
    t.fetStartC = r.f16(10.0f);
    t.fetEndC = r.f16(10.0f);
    t.motorStartC = r.f16(10.0f);
    t.motorEndC = r.f16(10.0f);
  }
  t.accelDecrease = r.f16(10000.0f);
  if (!r.ok() || !plausibleRamp(t.fetStartC, t.fetEndC) || !plausibleRamp(t.motorStartC, t.motorEndC)
      || !(t.accelDecrease >= 0.0f && t.accelDecrease <= 1.0f))
    return false;
  out = t;
  return true;
}

bool parseMcconfTemp(const Packet& packet, McconfTemp& out) noexcept
{
  if (packet.empty() || packet.command() != Command::GET_MCCONF_TEMP)
    return false;
  Reader r(packet.body(), packet.bodySize());
  McconfTemp m {};
  m.currentMinScale = r.f32Auto();
  m.currentMaxScale = r.f32Auto();
  m.minErpm = r.f32Auto();
  m.maxErpm = r.f32Auto();
  m.minDuty = r.f32Auto();
  m.maxDuty = r.f32Auto();
  m.wattMin = r.f32Auto();
  m.wattMax = r.f32Auto();
  if (r.remaining() >= 8) {
    m.inCurrentMin = r.f32Auto();
    m.inCurrentMax = r.f32Auto();
    m.hasInCurrent = true;
  }
  if (!r.ok())
    return false;
  const float all[] = { m.currentMinScale, m.currentMaxScale, m.minErpm, m.maxErpm, m.minDuty, m.maxDuty,
    m.wattMin, m.wattMax, m.inCurrentMin, m.inCurrentMax };
  for (float v : all)
    if (!std::isfinite(v))
      return false;
  const auto unit = [](float v) { return v >= 0.0f && v <= 1.0f; };
  const auto duty = [](float v) { return v >= -1.0f && v <= 1.0f; };
  if (!unit(m.currentMinScale) || !unit(m.currentMaxScale) || !duty(m.minDuty) || !duty(m.maxDuty))
    return false;
  out = m;
  return true;
}

namespace {

  constexpr unsigned VALUES_FIELDS = 22;
  constexpr uint8_t VALUES_SIZES[VALUES_FIELDS] = { 2, 2, 4, 4, 4, 4, 2, 4, 2, 4, 4, 4, 4, 4, 4, 1, 4, 1, 6, 4, 4, 1 };
  constexpr unsigned SETUP_FIELDS = 22;
  constexpr uint8_t SETUP_SIZES[SETUP_FIELDS] = { 2, 2, 4, 4, 2, 4, 4, 2, 2, 4, 4, 4, 4, 4, 4, 4, 1, 1, 1, 4, 4, 4 };
  constexpr uint32_t fieldMask(unsigned fields) { return fields >= 32 ? 0xFFFFFFFFu : ((1u << fields) - 1u); }

  void readValuesField(Reader& r, unsigned bit, Values& v) noexcept
  {
    switch (bit) {
    case 0: v.tempFet = r.f16(10.0f); break;
    case 1: v.tempMotor = r.f16(10.0f); break;
    case 2: v.currentMotor = r.f32(100.0f); break;
    case 3: v.currentIn = r.f32(100.0f); break;
    case 4: v.currentId = r.f32(100.0f); break;
    case 5: v.currentIq = r.f32(100.0f); break;
    case 6: v.duty = r.f16(1000.0f); break;
    case 7: v.erpm = r.f32(1.0f); break;
    case 8: v.voltageIn = r.f16(10.0f); break;
    case 9: v.ah = r.f32(10000.0f); break;
    case 10: v.ahCharged = r.f32(10000.0f); break;
    case 11: v.wh = r.f32(10000.0f); break;
    case 12: v.whCharged = r.f32(10000.0f); break;
    case 13: v.tachometer = r.i32(); break;
    case 14: v.tachometerAbs = r.i32(); break;
    case 15: v.fault = static_cast<FaultCode>(r.u8()); break;
    case 16: v.pidPos = r.f32(1000000.0f); break;
    case 17: v.controllerId = r.u8(); break;
    case 18:
      v.tempMosfet1 = r.f16(10.0f);
      v.tempMosfet2 = r.f16(10.0f);
      v.tempMosfet3 = r.f16(10.0f);
      break;
    case 19: v.vd = r.f32(1000.0f); break;
    case 20: v.vq = r.f32(1000.0f); break;
    case 21: v.status = r.u8(); break;
    default: break;
    }
  }

  void readSetupField(Reader& r, unsigned bit, SetupValues& v) noexcept
  {
    switch (bit) {
    case 0: v.tempFet = r.f16(10.0f); break;
    case 1: v.tempMotor = r.f16(10.0f); break;
    case 2: v.currentMotor = r.f32(100.0f); break;
    case 3: v.currentIn = r.f32(100.0f); break;
    case 4: v.duty = r.f16(1000.0f); break;
    case 5: v.erpm = r.f32(1.0f); break;
    case 6: v.speed = r.f32(1000.0f); break;
    case 7: v.voltageIn = r.f16(10.0f); break;
    case 8: v.batteryLevel = r.f16(1000.0f); break;
    case 9: v.ah = r.f32(10000.0f); break;
    case 10: v.ahCharged = r.f32(10000.0f); break;
    case 11: v.wh = r.f32(10000.0f); break;
    case 12: v.whCharged = r.f32(10000.0f); break;
    case 13: v.distance = r.f32(1000.0f); break;
    case 14: v.distanceAbs = r.f32(1000.0f); break;
    case 15: v.pidPos = r.f32(1000000.0f); break;
    case 16: v.fault = static_cast<FaultCode>(r.u8()); break;
    case 17: v.controllerId = r.u8(); break;
    case 18: v.numVescs = r.u8(); break;
    case 19: v.whLeft = r.f32(1000.0f); break;
    case 20: v.odometer = r.u32(); break;
    case 21: v.uptimeMs = r.u32(); break;
    default: break;
    }
  }

  // Walks the fields of a reply. Selective replies must hold every field of their mask; full replies
  // hold as many fields as the firmware knows, so they stop at the payload's end and need at least
  // `minimumFields` leading fields.
  template <typename T, typename ReadField>
  bool walkFields(Reader& r, bool selective, unsigned fields, const uint8_t* sizes, unsigned minimumFields,
      ReadField readField, T& out) noexcept
  {
    uint32_t requested = 0xFFFFFFFFu;
    if (selective) {
      requested = r.u32();
      if (!r.ok())
        return false;
    }
    requested &= fieldMask(fields); // the firmware sends nothing for bits it does not know

    T v {};
    for (unsigned bit = 0; bit < fields; bit++) {
      const uint32_t flag = 1u << bit;
      if (!(requested & flag))
        continue;
      if (r.remaining() < sizes[bit]) {
        if (selective)
          return false;
        break;
      }
      readField(r, bit, v);
      v.mask |= flag;
    }
    if (!r.ok())
      return false;
    if (!selective && (v.mask & fieldMask(minimumFields)) != fieldMask(minimumFields))
      return false;
    out = v;
    return true;
  }

}

bool parseValues(const Packet& packet, Values& out) noexcept
{
  if (packet.empty())
    return false;
  const Command c = packet.command();
  if (c != Command::GET_VALUES && c != Command::GET_VALUES_SELECTIVE)
    return false;
  Reader r(packet.body(), packet.bodySize());
  // Every firmware since 2.x sends at least temperatures through the fault code (bits 0 to 15).
  return walkFields(r, c == Command::GET_VALUES_SELECTIVE, VALUES_FIELDS, VALUES_SIZES, 16, readValuesField, out);
}

bool parseSetupValues(const Packet& packet, SetupValues& out) noexcept
{
  if (packet.empty())
    return false;
  const Command c = packet.command();
  if (c != Command::GET_VALUES_SETUP && c != Command::GET_VALUES_SETUP_SELECTIVE)
    return false;
  Reader r(packet.body(), packet.bodySize());
  return walkFields(r, c == Command::GET_VALUES_SETUP_SELECTIVE, SETUP_FIELDS, SETUP_SIZES, 17, readSetupField, out);
}

unsigned BmsValues::balancingCount() const noexcept
{
  unsigned n = 0;
  for (uint64_t m = balancing; m != 0; m &= m - 1)
    n++;
  return n;
}

bool parseBmsValues(const Packet& packet, BmsValues& out) noexcept
{
  if (packet.empty() || packet.command() != Command::BMS_GET_VALUES)
    return false;
  Reader r(packet.body(), packet.bodySize());
  BmsValues b {};
  b.vTot = r.f32(1e6f);
  b.vCharge = r.f32(1e6f);
  b.iIn = r.f32(1e6f);
  b.iInIc = r.f32(1e6f);
  b.ahCnt = r.f32(1e3f);
  b.whCnt = r.f32(1e3f);

  const uint8_t cells = r.u8();
  if (!r.ok() || cells > BMS_MAX_CELLS)
    return false;
  b.cellCount = cells;
  for (uint8_t i = 0; i < cells; i++)
    b.cellV[i] = r.f16(1e3f);
  for (uint8_t i = 0; i < cells; i++)
    if (r.u8() != 0)
      b.balancing |= uint64_t { 1 } << i;

  const uint8_t temps = r.u8();
  if (!r.ok() || temps > BMS_MAX_TEMPS)
    return false;
  b.tempCount = temps;
  for (uint8_t i = 0; i < temps; i++)
    b.temps[i] = r.f16(1e2f);
  b.tempIc = r.f16(1e2f);
  b.tempHum = r.f16(1e2f);
  b.hum = r.f16(1e2f);
  b.tempMaxCell = r.f16(1e2f);
  b.soc = r.f16(1e3f);
  b.soh = r.f16(1e3f);
  b.canId = r.u8();
  if (!r.ok())
    return false;

  // Optional tail, in the order the firmware appends it: four charge and discharge totals (not used here, 4 bytes
  // each), the pressure, then the data version and the status text. Older firmware stops earlier.
  if (r.remaining() >= 16)
    r.skip(16);
  if (r.remaining() >= 2) {
    b.pressurePa = r.f16(0.1f);
    b.hasPressure = true;
  }
  if (!r.ok())
    return false;
  if (r.remaining() >= 1) {
    b.dataVersion = r.u8();
    // A status text without its terminator is dropped, not a reason to refuse the numbers before it.
    b.hasStatus = r.cstring(b.status, sizeof(b.status));
  }

  if (cells > 0) {
    b.cellMinV = b.cellMaxV = b.cellV[0];
    for (uint8_t i = 1; i < cells; i++) {
      if (b.cellV[i] < b.cellMinV)
        b.cellMinV = b.cellV[i];
      if (b.cellV[i] > b.cellMaxV)
        b.cellMaxV = b.cellV[i];
    }
  }

  const float all[] = { b.vTot, b.vCharge, b.iIn, b.iInIc, b.ahCnt, b.whCnt, b.tempIc, b.tempHum, b.hum,
    b.tempMaxCell, b.soc, b.soh, b.pressurePa };
  for (float v : all)
    if (!std::isfinite(v))
      return false;
  out = b;
  return true;
}

bool parsePingCan(const Packet& packet, uint8_t* ids, size_t capacity, size_t& count) noexcept
{
  count = 0;
  if (packet.empty() || packet.command() != Command::PING_CAN)
    return false;
  const size_t n = packet.bodySize();
  for (size_t i = 0; i < n && count < capacity; i++) {
    if (ids)
      ids[count] = packet.body()[i];
    count++;
  }
  return true;
}

bool parsePrint(const Packet& packet, char* out, size_t outSize) noexcept
{
  if (packet.empty() || !out || outSize == 0)
    return false;
  const Command c = packet.command();
  if (c != Command::PRINT && c != Command::LISP_PRINT)
    return false;
  size_t n = packet.bodySize();
  // The VESC sends the text with or without a trailing NUL.
  size_t copy = 0;
  while (copy < n && copy < outSize - 1 && packet.body()[copy] != 0) {
    out[copy] = static_cast<char>(packet.body()[copy]);
    copy++;
  }
  out[copy] = '\0';
  return true;
}

}
