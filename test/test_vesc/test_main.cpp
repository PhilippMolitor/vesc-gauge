// VESC library tests: framing, parsers, client matching and telemetry (docs/vesc.md, Testing).
// Reply payloads are built with the VESC firmware's own buffer helpers (buffer.h), the way commands.c builds them.

#include <cstring>
#include <string>
#include <vector>

#include <unity.h>

#include "VESC.h"
#include "buffer.h"

#include "TestStream.h"

using namespace vesc;

namespace {

uint32_t g_now = 1000;
uint32_t fakeClock() { return g_now; }

using Bytes = std::vector<uint8_t>;

Bytes frame(const Bytes& payload)
{
  Bytes out(payload.size() + MAX_FRAME_OVERHEAD);
  const size_t n = encodeFrame(payload.data(), payload.size(), out.data(), out.size());
  out.resize(n);
  return out;
}

Bytes fwPayload(uint8_t major, uint8_t minor, const char* hw = "60_MK6")
{
  Bytes p { static_cast<uint8_t>(Command::FW_VERSION), major, minor };
  for (const char* c = hw; *c; c++)
    p.push_back(static_cast<uint8_t>(*c));
  p.push_back(0);
  for (int i = 0; i < 12; i++)
    p.push_back(static_cast<uint8_t>(0xA0 + i));
  p.push_back(1); // pairing done
  p.push_back(0); // test version
  p.push_back(0); // hw type
  return p;
}

// GET_MCCONF reply: the signature, filler up to the temperature limits at offset 63, the limits, accel
// decrease, then filler to a realistic length. byteTemps picks the 6.05+ layout.
Bytes mcconfPayload(uint32_t signature, bool byteTemps, float fetStart, float fetEnd, float motorStart,
    float motorEnd, float accelDec, size_t total = 492)
{
  Bytes p { static_cast<uint8_t>(Command::GET_MCCONF) };
  for (int shift = 24; shift >= 0; shift -= 8)
    p.push_back(static_cast<uint8_t>(signature >> shift));
  while (p.size() < 1 + 63)
    p.push_back(0x5A);
  auto i16 = [&](float v, float scale) {
    const int16_t x = static_cast<int16_t>(v * scale);
    p.push_back(static_cast<uint8_t>(static_cast<uint16_t>(x) >> 8));
    p.push_back(static_cast<uint8_t>(x));
  };
  for (float t : { fetStart, fetEnd, motorStart, motorEnd }) {
    if (byteTemps)
      p.push_back(static_cast<uint8_t>(t));
    else
      i16(t, 10.0f);
  }
  i16(accelDec, 10000.0f);
  while (p.size() < 1 + total)
    p.push_back(0xA5);
  return p;
}

constexpr uint32_t SIG_MASTER = 471314414u;
constexpr uint32_t SIG_602 = 776184161u;

struct SetupSample {
  float tempFet = 41.5f;
  float tempMotor = 63.2f;
  float currentMotor = 55.25f;
  float currentIn = -12.5f;
  float duty = 0.42f;
  float erpm = 31000.0f;
  float speed = 13.889f; // 50 km/h
  float voltage = 71.3f;
  float battery = 0.734f;
  float wh = 12.5f;
  float whCharged = 1.25f;
  float distanceAbs = 4321.0f;
  uint8_t fault = 0;
  uint8_t numVescs = 2;
  uint32_t odometer = 123456;
};

// Builds a GET_VALUES_SETUP(_SELECTIVE) payload exactly as commands.c does for the given mask.
Bytes setupPayload(const SetupSample& s, uint32_t mask, bool selective)
{
  uint8_t buf[256];
  int32_t i = 0;
  buf[i++] = static_cast<uint8_t>(selective ? Command::GET_VALUES_SETUP_SELECTIVE : Command::GET_VALUES_SETUP);
  if (selective)
    buffer_append_uint32(buf, mask, &i);
  if (mask & (1u << 0)) buffer_append_float16(buf, s.tempFet, 1e1, &i);
  if (mask & (1u << 1)) buffer_append_float16(buf, s.tempMotor, 1e1, &i);
  if (mask & (1u << 2)) buffer_append_float32(buf, s.currentMotor, 1e2, &i);
  if (mask & (1u << 3)) buffer_append_float32(buf, s.currentIn, 1e2, &i);
  if (mask & (1u << 4)) buffer_append_float16(buf, s.duty, 1e3, &i);
  if (mask & (1u << 5)) buffer_append_float32(buf, s.erpm, 1e0, &i);
  if (mask & (1u << 6)) buffer_append_float32(buf, s.speed, 1e3, &i);
  if (mask & (1u << 7)) buffer_append_float16(buf, s.voltage, 1e1, &i);
  if (mask & (1u << 8)) buffer_append_float16(buf, s.battery, 1e3, &i);
  if (mask & (1u << 9)) buffer_append_float32(buf, 1.0f, 1e4, &i);
  if (mask & (1u << 10)) buffer_append_float32(buf, 0.1f, 1e4, &i);
  if (mask & (1u << 11)) buffer_append_float32(buf, s.wh, 1e4, &i);
  if (mask & (1u << 12)) buffer_append_float32(buf, s.whCharged, 1e4, &i);
  if (mask & (1u << 13)) buffer_append_float32(buf, 1000.0f, 1e3, &i);
  if (mask & (1u << 14)) buffer_append_float32(buf, s.distanceAbs, 1e3, &i);
  if (mask & (1u << 15)) buffer_append_float32(buf, 0.0f, 1e6, &i);
  if (mask & (1u << 16)) buf[i++] = s.fault;
  if (mask & (1u << 17)) buf[i++] = 7;
  if (mask & (1u << 18)) buf[i++] = s.numVescs;
  if (mask & (1u << 19)) buffer_append_float32(buf, 300.0f, 1e3, &i);
  if (mask & (1u << 20)) buffer_append_uint32(buf, s.odometer, &i);
  if (mask & (1u << 21)) buffer_append_uint32(buf, 99999, &i);
  return Bytes(buf, buf + i);
}

// GET_VALUES as an older firmware sends it: fields 0 to 17.
Bytes valuesPayload(float tempFet, float tempMotor, float currentMotor, float currentIn, uint8_t fault, size_t fields = 18)
{
  uint8_t buf[128];
  int32_t i = 0;
  buf[i++] = static_cast<uint8_t>(Command::GET_VALUES);
  const size_t sizes[] = { 2, 2, 4, 4, 4, 4, 2, 4, 2, 4, 4, 4, 4, 4, 4, 1, 4, 1 };
  for (size_t f = 0; f < fields && f < 18; f++) {
    switch (f) {
    case 0: buffer_append_float16(buf, tempFet, 1e1, &i); break;
    case 1: buffer_append_float16(buf, tempMotor, 1e1, &i); break;
    case 2: buffer_append_float32(buf, currentMotor, 1e2, &i); break;
    case 3: buffer_append_float32(buf, currentIn, 1e2, &i); break;
    case 15: buf[i++] = fault; break;
    default:
      for (size_t b = 0; b < sizes[f]; b++)
        buf[i++] = 0;
    }
  }
  return Bytes(buf, buf + i);
}

struct BmsSample {
  float vTot = 84.12f; // 20 cells
  float vCharge = 0.0f;
  float iIn = 45.5f;
  float iInIc = 45.3f;
  float ah = 3.25f;
  float wh = 250.5f;
  std::vector<float> cells = { 4.201f, 4.198f, 4.187f, 4.205f };
  std::vector<uint8_t> balancing = { 0, 1, 0, 1 };
  std::vector<float> temps = { 31.5f, 33.25f, 29.0f };
  float soc = 0.874f;
  float soh = 1.0f;
  uint8_t canId = 10;
  bool tail = true; // totals, pressure, data version and status
  const char* status = "OK";
};

// BMS_GET_VALUES exactly as bms_process_cmd in bms.c builds it.
Bytes bmsPayload(const BmsSample& b)
{
  uint8_t buf[300];
  int32_t i = 0;
  buf[i++] = static_cast<uint8_t>(Command::BMS_GET_VALUES);
  buffer_append_float32(buf, b.vTot, 1e6, &i);
  buffer_append_float32(buf, b.vCharge, 1e6, &i);
  buffer_append_float32(buf, b.iIn, 1e6, &i);
  buffer_append_float32(buf, b.iInIc, 1e6, &i);
  buffer_append_float32(buf, b.ah, 1e3, &i);
  buffer_append_float32(buf, b.wh, 1e3, &i);
  buf[i++] = static_cast<uint8_t>(b.cells.size());
  for (float c : b.cells)
    buffer_append_float16(buf, c, 1e3, &i);
  for (size_t n = 0; n < b.cells.size(); n++)
    buf[i++] = n < b.balancing.size() ? b.balancing[n] : 0;
  buf[i++] = static_cast<uint8_t>(b.temps.size());
  for (float t : b.temps)
    buffer_append_float16(buf, t, 1e2, &i);
  buffer_append_float16(buf, 35.0f, 1e2, &i); // balancer IC
  buffer_append_float16(buf, 22.0f, 1e2, &i); // humidity sensor temperature
  buffer_append_float16(buf, 41.5f, 1e2, &i); // humidity
  buffer_append_float16(buf, 33.25f, 1e2, &i); // hottest cell
  buffer_append_float16(buf, b.soc, 1e3, &i);
  buffer_append_float16(buf, b.soh, 1e3, &i);
  buf[i++] = b.canId;
  if (b.tail) {
    buffer_append_float32_auto(buf, 120.5f, &i);
    buffer_append_float32_auto(buf, 9000.0f, &i);
    buffer_append_float32_auto(buf, 118.25f, &i);
    buffer_append_float32_auto(buf, 8800.0f, &i);
    buffer_append_float16(buf, 101325.0f, 1e-1, &i);
    buf[i++] = 3; // data version
    std::strcpy(reinterpret_cast<char*>(buf + i), b.status);
    i += static_cast<int32_t>(std::strlen(b.status)) + 1;
  }
  return Bytes(buf, buf + i);
}

// What a VESC with no BMS sends: no cells, no sensors, CAN id 255 (-1 as a byte), zeros.
Bytes noBmsPayload()
{
  BmsSample b;
  b.vTot = b.iIn = b.iInIc = b.ah = b.wh = 0;
  b.cells.clear();
  b.balancing.clear();
  b.temps.clear();
  b.soc = b.soh = 0;
  b.canId = 255;
  b.status = "";
  return bmsPayload(b);
}

struct Rig {
  TestStream stream;
  Client client;
  Rig()
  {
    g_now = 1000;
    client.begin(&stream, fakeClock);
  }
  void feed(const Bytes& bytes) { stream.test.addReadBufferData(bytes); }
  Bytes written()
  {
    Bytes w = stream.test.getWriteBufferData();
    stream.test.clearWriteBuffer();
    return w;
  }
};

std::vector<Bytes> decodeAll(const Bytes& wire, Decoder& d)
{
  std::vector<Bytes> got;
  d.setSink([&](const uint8_t* p, size_t n) { got.emplace_back(p, p + n); });
  d.push(wire.data(), wire.size());
  return got;
}

}

void setUp() { g_now = 1000; }
void tearDown() { }

// ---------- Reader and Writer ----------

void test_reader_latches_failure_past_end()
{
  const uint8_t data[] = { 0x01, 0x02, 0x03 };
  Reader r(data, sizeof(data));
  TEST_ASSERT_EQUAL_HEX16(0x0102, r.u16());
  TEST_ASSERT_TRUE(r.ok());
  TEST_ASSERT_EQUAL_UINT32(0, r.u32()); // only 1 byte left
  TEST_ASSERT_FALSE(r.ok());
  TEST_ASSERT_EQUAL_UINT8(0, r.u8()); // stays failed
  TEST_ASSERT_EQUAL(0, r.remaining());
}

void test_reader_cstring_needs_terminator()
{
  const uint8_t good[] = { 'H', 'W', 0, 9 };
  char out[8];
  Reader r(good, sizeof(good));
  TEST_ASSERT_TRUE(r.cstring(out, sizeof(out)));
  TEST_ASSERT_EQUAL_STRING("HW", out);
  TEST_ASSERT_EQUAL_UINT8(9, r.u8());

  const uint8_t bad[] = { 'H', 'W' };
  Reader r2(bad, sizeof(bad));
  TEST_ASSERT_FALSE(r2.cstring(out, sizeof(out)));
  TEST_ASSERT_FALSE(r2.ok());

  const uint8_t longer[] = { 'A', 'B', 'C', 'D', 'E', 0 };
  char small[3];
  Reader r3(longer, sizeof(longer));
  TEST_ASSERT_TRUE(r3.cstring(small, sizeof(small)));
  TEST_ASSERT_EQUAL_STRING("AB", small);
  TEST_ASSERT_TRUE(r3.atEnd());
}

void test_writer_refuses_overflow_and_saturates()
{
  uint8_t buf[5];
  Writer w(buf, sizeof(buf));
  w.f32(1e12f, 1000.0f); // saturates to INT32_MAX
  TEST_ASSERT_TRUE(w.ok());
  TEST_ASSERT_EQUAL_HEX8(0x7F, buf[0]);
  TEST_ASSERT_EQUAL_HEX8(0xFF, buf[3]);
  w.u16(1);
  TEST_ASSERT_FALSE(w.ok());
  TEST_ASSERT_EQUAL(4, w.size());
}

// ---------- Framing ----------

void test_encode_frame_matches_firmware_layout()
{
  const Bytes payload { 4 };
  const Bytes f = frame(payload);
  TEST_ASSERT_EQUAL(6, f.size());
  TEST_ASSERT_EQUAL_UINT8(2, f[0]);
  TEST_ASSERT_EQUAL_UINT8(1, f[1]);
  TEST_ASSERT_EQUAL_UINT8(4, f[2]);
  const uint16_t crc = crc16(payload.data(), 1);
  TEST_ASSERT_EQUAL_UINT8(crc >> 8, f[3]);
  TEST_ASSERT_EQUAL_UINT8(crc & 0xFF, f[4]);
  TEST_ASSERT_EQUAL_UINT8(3, f[5]);
}

void test_encode_frame_uses_16_bit_length_above_255()
{
  Bytes payload(300, 0x55);
  const Bytes f = frame(payload);
  TEST_ASSERT_EQUAL(300 + 6, f.size());
  TEST_ASSERT_EQUAL_UINT8(3, f[0]);
  TEST_ASSERT_EQUAL_UINT8(300 >> 8, f[1]);
  TEST_ASSERT_EQUAL_UINT8(300 & 0xFF, f[2]);

  Decoder d;
  auto got = decodeAll(f, d);
  TEST_ASSERT_EQUAL(1, got.size());
  TEST_ASSERT_EQUAL(300, got[0].size());
}

void test_encode_frame_refuses_empty_oversized_and_small_output()
{
  uint8_t out[16];
  const uint8_t one = 1;
  TEST_ASSERT_EQUAL(0, encodeFrame(&one, 0, out, sizeof(out)));
  Bytes big(MAX_PAYLOAD + 1, 0);
  Bytes outBig(MAX_FRAME + 8);
  TEST_ASSERT_EQUAL(0, encodeFrame(big.data(), big.size(), outBig.data(), outBig.size()));
  const uint8_t p[] = { 1, 2, 3, 4, 5 };
  TEST_ASSERT_EQUAL(0, encodeFrame(p, sizeof(p), out, 6));
}

void test_decoder_reads_back_to_back_frames_split_anywhere()
{
  Bytes wire;
  for (uint8_t i = 1; i <= 5; i++) {
    Bytes f = frame(Bytes { i, static_cast<uint8_t>(i * 2), static_cast<uint8_t>(i * 3) });
    wire.insert(wire.end(), f.begin(), f.end());
  }
  Decoder d;
  std::vector<Bytes> got;
  d.setSink([&](const uint8_t* p, size_t n) { got.emplace_back(p, p + n); });
  for (uint8_t b : wire)
    d.push(b); // byte by byte
  TEST_ASSERT_EQUAL(5, got.size());
  TEST_ASSERT_EQUAL_UINT8(5, got[4][0]);
  TEST_ASSERT_EQUAL_UINT8(15, got[4][2]);
  TEST_ASSERT_EQUAL(0, d.buffered());
}

void test_decoder_skips_noise_between_frames()
{
  Bytes wire { 0xFF, 0x00, 0x99 };
  Bytes f = frame(Bytes { 0, 5, 2 });
  wire.insert(wire.end(), f.begin(), f.end());
  wire.push_back(0x42);
  wire.insert(wire.end(), f.begin(), f.end());
  Decoder d;
  auto got = decodeAll(wire, d);
  TEST_ASSERT_EQUAL(2, got.size());
  TEST_ASSERT_EQUAL(4, d.counters().droppedBytes);
}

void test_decoder_rejects_bad_crc_and_bad_end()
{
  Bytes f = frame(Bytes { 4, 1, 2, 3 });
  Bytes badCrc = f;
  badCrc[f.size() - 2] ^= 0x01;
  Bytes badEnd = f;
  badEnd.back() = 0x00;

  Decoder d;
  auto got = decodeAll(badCrc, d);
  TEST_ASSERT_EQUAL(0, got.size());
  TEST_ASSERT_EQUAL(1, d.counters().crcErrors);

  Decoder d2;
  got = decodeAll(badEnd, d2);
  TEST_ASSERT_EQUAL(0, got.size());
  TEST_ASSERT_TRUE(d2.counters().framingErrors >= 1);
}

void test_decoder_rejects_overlong_length_forms()
{
  // 16-bit length form for a 5-byte payload: invalid per the firmware.
  Bytes wire { 3, 0, 5, 1, 2, 3, 4, 5, 0, 0, 3 };
  Decoder d;
  auto got = decodeAll(wire, d);
  TEST_ASSERT_EQUAL(0, got.size());
  TEST_ASSERT_TRUE(d.counters().framingErrors >= 1);
  // Zero length.
  Decoder d2;
  got = decodeAll(Bytes { 2, 0, 0, 0, 3 }, d2);
  TEST_ASSERT_EQUAL(0, got.size());
}

void test_decoder_skips_frames_longer_than_the_cap()
{
  // A 600-byte payload: valid on the wire, larger than MAX_PAYLOAD.
  Bytes payload(600, 0x11);
  Bytes wire { 3, static_cast<uint8_t>(600 >> 8), static_cast<uint8_t>(600 & 0xFF) };
  wire.insert(wire.end(), payload.begin(), payload.end());
  const uint16_t crc = crc16(payload.data(), payload.size());
  wire.push_back(crc >> 8);
  wire.push_back(crc & 0xFF);
  wire.push_back(3);
  Bytes after = frame(Bytes { 0, 6, 5 });
  wire.insert(wire.end(), after.begin(), after.end());

  Decoder d;
  auto got = decodeAll(wire, d);
  TEST_ASSERT_EQUAL(1, got.size());
  TEST_ASSERT_EQUAL_UINT8(6, got[0][1]);
}

void test_decoder_finds_frame_starting_inside_broken_one()
{
  // A broken header (start byte, length 10) whose bytes contain a complete real frame.
  Bytes real = frame(Bytes { 0, 5, 3 });
  Bytes wire { 2, 10 };
  wire.insert(wire.end(), real.begin(), real.end());
  // Pad so the broken frame's length is reached and fails its end byte.
  while (wire.size() < 2 + 10 + 3)
    wire.push_back(0x77);
  Decoder d;
  auto got = decodeAll(wire, d);
  TEST_ASSERT_EQUAL(1, got.size());
  TEST_ASSERT_EQUAL_UINT8(5, got[0][1]);
}

void test_decoder_resync_releases_frame_behind_false_start()
{
  // A noise byte 2 then 200 promises a 200-byte frame; the real frame behind it waits until resync.
  Bytes real = frame(Bytes { 0, 5, 3 });
  Bytes wire { 2, 200 };
  wire.insert(wire.end(), real.begin(), real.end());
  Decoder d;
  auto got = decodeAll(wire, d);
  TEST_ASSERT_EQUAL(0, got.size());
  d.resync(); // drops the 2
  d.resync(); // drops the 200
  TEST_ASSERT_EQUAL(1, got.size());
}

// ---------- Parsers ----------

void test_parse_firmware_full_and_short()
{
  Bytes p = fwPayload(6, 5, "75_300");
  FirmwareInfo fw;
  TEST_ASSERT_TRUE(parseFirmwareInfo(Packet { p.data(), p.size() }, fw));
  TEST_ASSERT_EQUAL_UINT8(6, fw.major);
  TEST_ASSERT_EQUAL_UINT8(5, fw.minor);
  TEST_ASSERT_EQUAL_STRING("75_300", fw.hardwareName);
  TEST_ASSERT_TRUE(fw.hasUuid);
  TEST_ASSERT_EQUAL_HEX8(0xAB, fw.uuid[11]);

  Bytes old { 0, 3, 1 };
  TEST_ASSERT_TRUE(parseFirmwareInfo(Packet { old.data(), old.size() }, fw));
  TEST_ASSERT_EQUAL_UINT8(3, fw.major);
  TEST_ASSERT_FALSE(fw.hasUuid);

  Bytes cut { 0, 3 };
  TEST_ASSERT_FALSE(parseFirmwareInfo(Packet { cut.data(), cut.size() }, fw));
  Bytes wrong { 4, 3, 1 };
  TEST_ASSERT_FALSE(parseFirmwareInfo(Packet { wrong.data(), wrong.size() }, fw));
}

void test_parse_setup_selective_with_telemetry_mask()
{
  SetupSample s;
  Bytes p = setupPayload(s, TELEMETRY_SETUP_MASK, true);
  SetupValues v;
  TEST_ASSERT_TRUE(parseSetupValues(Packet { p.data(), p.size() }, v));
  TEST_ASSERT_EQUAL_HEX32(TELEMETRY_SETUP_MASK, v.mask);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 41.5f, v.tempFet);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 63.2f, v.tempMotor);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 55.25f, v.currentMotor);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, -12.5f, v.currentIn);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, 0.42f, v.duty);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 31000.0f, v.erpm);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, 13.889f, v.speed);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 71.3f, v.voltageIn);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, 0.734f, v.batteryLevel);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 12.5f, v.wh);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 4321.0f, v.distanceAbs);
  TEST_ASSERT_EQUAL_UINT8(2, v.numVescs);
  TEST_ASSERT_EQUAL_UINT32(123456, v.odometer);
  TEST_ASSERT_FALSE(v.has(setup_bit::AH));
}

void test_parse_setup_full_reply()
{
  SetupSample s;
  s.fault = static_cast<uint8_t>(FaultCode::OVER_TEMP_MOTOR);
  Bytes p = setupPayload(s, 0x3FFFFF, false);
  SetupValues v;
  TEST_ASSERT_TRUE(parseSetupValues(Packet { p.data(), p.size() }, v));
  TEST_ASSERT_EQUAL_HEX32(0x3FFFFF, v.mask);
  TEST_ASSERT_EQUAL(FaultCode::OVER_TEMP_MOTOR, v.fault);
  TEST_ASSERT_EQUAL_UINT8(7, v.controllerId);
  TEST_ASSERT_EQUAL_UINT32(99999, v.uptimeMs);
}

void test_parse_setup_ignores_unknown_mask_bits()
{
  SetupSample s;
  // A mask with bit 30 set: the firmware sends nothing for it.
  uint32_t mask = setup_bit::SPEED | (1u << 30);
  Bytes p = setupPayload(s, mask, true);
  SetupValues v;
  TEST_ASSERT_TRUE(parseSetupValues(Packet { p.data(), p.size() }, v));
  TEST_ASSERT_EQUAL_HEX32(setup_bit::SPEED, v.mask);
}

void test_parse_setup_refuses_short_selective_reply()
{
  SetupSample s;
  Bytes p = setupPayload(s, TELEMETRY_SETUP_MASK, true);
  SetupValues v;
  for (size_t cut = 1; cut < p.size(); cut++) {
    Packet packet { p.data(), p.size() - cut };
    TEST_ASSERT_FALSE_MESSAGE(parseSetupValues(packet, v), "short reply accepted");
  }
}

void test_parse_values_full_old_firmware()
{
  Bytes p = valuesPayload(45.5f, 38.2f, 12.34f, 10.5f, 0);
  Values v;
  TEST_ASSERT_TRUE(parseValues(Packet { p.data(), p.size() }, v));
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 45.5f, v.tempFet);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 38.2f, v.tempMotor);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 12.34f, v.currentMotor);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 10.5f, v.currentIn);
  TEST_ASSERT_TRUE(v.has(values_bit::CONTROLLER_ID));
  TEST_ASSERT_FALSE(v.has(values_bit::TEMP_MOSFETS));
}

void test_parse_values_refuses_reply_without_fault_field()
{
  Bytes p = valuesPayload(45.5f, 38.2f, 12.34f, 10.5f, 0, 10);
  Values v;
  TEST_ASSERT_FALSE(parseValues(Packet { p.data(), p.size() }, v));
}

void test_parse_print_and_ping()
{
  Bytes print { 21, 'h', 'i', 0 };
  char text[8];
  TEST_ASSERT_TRUE(parsePrint(Packet { print.data(), print.size() }, text, sizeof(text)));
  TEST_ASSERT_EQUAL_STRING("hi", text);

  Bytes ping { 62, 1, 2, 9 };
  uint8_t ids[2];
  size_t n = 0;
  TEST_ASSERT_TRUE(parsePingCan(Packet { ping.data(), ping.size() }, ids, 2, n));
  TEST_ASSERT_EQUAL(2, n);
  TEST_ASSERT_EQUAL_UINT8(2, ids[1]);
}

void test_encoders_match_firmware_scaling()
{
  uint8_t b[4];
  TEST_ASSERT_EQUAL(4, encodeDuty(0.5f, b, sizeof(b)));
  int32_t i = 0;
  TEST_ASSERT_EQUAL_INT32(50000, buffer_get_int32(b, &i));
  TEST_ASSERT_EQUAL(4, encodeCurrent(-10.0f, b, sizeof(b)));
  i = 0;
  TEST_ASSERT_EQUAL_INT32(-10000, buffer_get_int32(b, &i));
  TEST_ASSERT_EQUAL(0, encodeCurrent(1.0f, b, 3));
}

// ---------- Client ----------

void test_client_frames_request_with_can_forwarding()
{
  Rig rig;
  rig.client.setCanId(123);
  TEST_ASSERT_EQUAL(Status::OK, rig.client.request(Command::FW_VERSION, nullptr));
  Bytes w = rig.written();
  TEST_ASSERT_EQUAL(8, w.size());
  TEST_ASSERT_EQUAL_UINT8(3, w[1]);
  TEST_ASSERT_EQUAL_UINT8(34, w[2]);
  TEST_ASSERT_EQUAL_UINT8(123, w[3]);
  TEST_ASSERT_EQUAL_UINT8(0, w[4]);
}

void test_client_matches_out_of_order_replies()
{
  Rig rig;
  int fwCalls = 0, valuesCalls = 0;
  uint8_t fwMajor = 0;
  float speed = 0;

  uint8_t body[4];
  size_t n = encodeSelectiveMask(TELEMETRY_SETUP_MASK, body, sizeof(body));
  TEST_ASSERT_EQUAL(Status::OK, rig.client.request(Command::GET_VALUES_SETUP_SELECTIVE, body, n, [&](Status s, const Packet& p) {
    TEST_ASSERT_EQUAL(Status::OK, s);
    SetupValues v;
    TEST_ASSERT_TRUE(parseSetupValues(p, v));
    speed = v.speed;
    valuesCalls++;
  }));
  TEST_ASSERT_EQUAL(Status::OK, rig.client.request(Command::FW_VERSION, [&](Status s, const Packet& p) {
    TEST_ASSERT_EQUAL(Status::OK, s);
    FirmwareInfo fw;
    TEST_ASSERT_TRUE(parseFirmwareInfo(p, fw));
    fwMajor = fw.major;
    fwCalls++;
  }));
  TEST_ASSERT_EQUAL(2, rig.client.pendingCount());

  // Reply to the second request first.
  rig.feed(frame(fwPayload(6, 2)));
  rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();

  TEST_ASSERT_EQUAL(1, fwCalls);
  TEST_ASSERT_EQUAL(1, valuesCalls);
  TEST_ASSERT_EQUAL_UINT8(6, fwMajor);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 13.889f, speed);
  TEST_ASSERT_EQUAL(0, rig.client.pendingCount());
  TEST_ASSERT_EQUAL_UINT32(2, rig.client.stats().repliesMatched);
}

void test_client_refuses_second_request_for_same_command()
{
  Rig rig;
  Status refusedWith = Status::OK;
  TEST_ASSERT_EQUAL(Status::OK, rig.client.request(Command::FW_VERSION, nullptr));
  rig.written();
  TEST_ASSERT_EQUAL(Status::BUSY, rig.client.request(Command::FW_VERSION, [&](Status s, const Packet&) { refusedWith = s; }));
  TEST_ASSERT_EQUAL(Status::BUSY, refusedWith);
  TEST_ASSERT_TRUE(rig.written().empty()); // nothing sent
  TEST_ASSERT_EQUAL_UINT32(1, rig.client.stats().refused);
}

void test_client_refuses_when_table_full()
{
  Rig rig;
  const Command commands[] = { Command::FW_VERSION, Command::GET_VALUES, Command::GET_VALUES_SETUP,
    Command::GET_VALUES_SELECTIVE, Command::GET_VALUES_SETUP_SELECTIVE, Command::PING_CAN,
    Command::GET_DECODED_PPM, Command::GET_DECODED_ADC };
  for (Command c : commands)
    TEST_ASSERT_EQUAL(Status::OK, rig.client.request(c, nullptr));
  TEST_ASSERT_EQUAL(Status::BUSY, rig.client.request(Command::GET_IMU_DATA, nullptr));
}

void test_client_times_out_and_late_reply_goes_to_listeners()
{
  Rig rig;
  Status got = Status::OK;
  int heard = 0;
  rig.client.listen(Command::FW_VERSION, [&](const Packet&) { heard++; });
  rig.client.request(Command::FW_VERSION, [&](Status s, const Packet& p) {
    got = s;
    TEST_ASSERT_TRUE(p.empty());
  }, 100);

  g_now += 99;
  rig.client.poll();
  TEST_ASSERT_EQUAL(Status::OK, got); // not yet
  g_now += 1;
  rig.client.poll();
  TEST_ASSERT_EQUAL(Status::TIMEOUT, got);
  TEST_ASSERT_FALSE(rig.client.isPending(Command::FW_VERSION));
  TEST_ASSERT_EQUAL_UINT32(1, rig.client.stats().timeouts);

  rig.feed(frame(fwPayload(6, 2)));
  rig.client.poll();
  TEST_ASSERT_EQUAL(1, heard);
  TEST_ASSERT_EQUAL_UINT32(0, rig.client.stats().repliesMatched);
  TEST_ASSERT_EQUAL_UINT32(0, rig.client.stats().unsolicited);
}

void test_client_timeout_survives_clock_wrap()
{
  Rig rig;
  g_now = 0xFFFFFFF0u;
  Status got = Status::OK;
  rig.client.request(Command::FW_VERSION, [&](Status s, const Packet&) { got = s; }, 100);
  g_now = 0x00000010u; // 32 ms later
  rig.client.poll();
  TEST_ASSERT_EQUAL(Status::OK, got);
  g_now = 0x00000060u; // 112 ms later
  rig.client.poll();
  TEST_ASSERT_EQUAL(Status::TIMEOUT, got);
}

void test_client_counts_unsolicited_and_delivers_print()
{
  Rig rig;
  std::string text;
  rig.client.listen(Command::PRINT, [&](const Packet& p) {
    char buf[32];
    if (parsePrint(p, buf, sizeof(buf)))
      text = buf;
  });
  rig.feed(frame(Bytes { 21, 'H', 'e', 'y' }));
  rig.feed(frame(Bytes { 36, 1, 2, 3 })); // CUSTOM_APP_DATA, nobody listens
  rig.client.poll();
  TEST_ASSERT_EQUAL_STRING("Hey", text.c_str());
  TEST_ASSERT_EQUAL_UINT32(1, rig.client.stats().unsolicited);
  TEST_ASSERT_EQUAL_UINT32(2, rig.client.stats().framesReceived);
}

void test_client_listen_all_hears_everything()
{
  Rig rig;
  std::vector<Command> seen;
  rig.client.listenAll([&](const Packet& p) { seen.push_back(p.command()); });
  rig.client.request(Command::FW_VERSION, nullptr);
  rig.feed(frame(fwPayload(5, 3)));
  rig.feed(frame(Bytes { 21, 'x' }));
  rig.client.poll();
  TEST_ASSERT_EQUAL(2, seen.size());
  TEST_ASSERT_EQUAL(Command::FW_VERSION, seen[0]);
  TEST_ASSERT_EQUAL(Command::PRINT, seen[1]);
}

void test_client_handler_may_send_next_request()
{
  Rig rig;
  int completions = 0;
  std::function<void(Status, const Packet&)> handler;
  handler = [&](Status s, const Packet&) {
    if (s != Status::OK)
      return;
    completions++;
    if (completions < 3)
      TEST_ASSERT_EQUAL(Status::OK, rig.client.request(Command::FW_VERSION, handler));
  };
  rig.client.request(Command::FW_VERSION, handler);
  for (int i = 0; i < 3; i++)
    rig.feed(frame(fwPayload(6, 0)));
  rig.client.poll();
  TEST_ASSERT_EQUAL(3, completions);
  TEST_ASSERT_FALSE(rig.client.isPending(Command::FW_VERSION));
}

void test_client_send_takes_no_slot()
{
  Rig rig;
  uint8_t b[4];
  size_t n = encodeCurrent(0.0f, b, sizeof(b));
  TEST_ASSERT_EQUAL(Status::OK, rig.client.send(Command::SET_CURRENT, b, n));
  TEST_ASSERT_EQUAL(Status::OK, rig.client.send(Command::ALIVE));
  TEST_ASSERT_EQUAL(0, rig.client.pendingCount());
  TEST_ASSERT_EQUAL_UINT32(2, rig.client.stats().framesSent);
}

void test_client_errors_without_stream_or_on_short_write()
{
  Client c;
  Status got = Status::OK;
  TEST_ASSERT_EQUAL(Status::NOT_STARTED, c.request(Command::FW_VERSION, [&](Status s, const Packet&) { got = s; }));
  TEST_ASSERT_EQUAL(Status::NOT_STARTED, got);
  c.poll(); // no crash

  Rig rig;
  rig.stream.test.setWriteLimit(2);
  TEST_ASSERT_EQUAL(Status::WRITE_FAILED, rig.client.request(Command::FW_VERSION, nullptr));
  TEST_ASSERT_EQUAL(0, rig.client.pendingCount());

  Bytes big(MAX_PAYLOAD, 0);
  rig.stream.test.setWriteLimit(-1);
  TEST_ASSERT_EQUAL(Status::TOO_LARGE, rig.client.send(Command::TERMINAL_CMD, big.data(), big.size()));
}

void test_client_cancel_all_and_restart()
{
  Rig rig;
  int cancelled = 0;
  rig.client.request(Command::FW_VERSION, [&](Status s, const Packet&) { cancelled += s == Status::CANCELLED; });
  rig.client.request(Command::GET_VALUES, [&](Status s, const Packet&) { cancelled += s == Status::CANCELLED; });
  rig.client.begin(&rig.stream, fakeClock);
  TEST_ASSERT_EQUAL(2, cancelled);
  TEST_ASSERT_EQUAL(0, rig.client.pendingCount());
}

void test_client_resyncs_after_idle()
{
  Rig rig;
  int heard = 0;
  rig.client.listen(Command::FW_VERSION, [&](const Packet&) { heard++; });
  Bytes wire { 2, 200 }; // false start promising 200 bytes
  Bytes f = frame(fwPayload(6, 1));
  wire.insert(wire.end(), f.begin(), f.end());
  rig.feed(wire);
  rig.client.poll();
  TEST_ASSERT_EQUAL(0, heard);
  for (int i = 0; i < 3; i++) {
    g_now += RESYNC_IDLE_MS;
    rig.client.poll();
  }
  TEST_ASSERT_EQUAL(1, heard);
}

// ---------- Telemetry ----------

void test_telemetry_polls_and_tracks_link()
{
  Rig rig;
  Telemetry t;
  t.begin(rig.client);
  TEST_ASSERT_EQUAL(Link::WAITING, t.link());

  t.tick();
  Bytes w = rig.written();
  // FW_VERSION frame (6 bytes) then the selective poll (2 + 5 + 3).
  TEST_ASSERT_EQUAL(6 + 10, w.size());
  TEST_ASSERT_EQUAL_UINT8(0, w[2]);
  TEST_ASSERT_EQUAL_UINT8(51, w[8]);

  rig.feed(frame(fwPayload(6, 5)));
  rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL(Link::OK, t.link());
  TEST_ASSERT_TRUE(t.hasFirmware());
  TEST_ASSERT_TRUE(t.hasValues());
  TEST_ASSERT_EQUAL_UINT32(1, t.sequence());
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 50.0f, t.derived().speedKmh);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 71.3f * -12.5f, t.derived().batteryPowerW);
  TEST_ASSERT_FLOAT_WITHIN(0.2f, 73.4f, t.derived().batteryPercent);

  g_now += 500;
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL(Link::STALE, t.link());
  g_now += 1500;
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL(Link::LOST, t.link());
  TEST_ASSERT_FALSE(t.hasFirmware()); // asked again after a loss
  TEST_ASSERT_TRUE(t.hasValues()); // last values kept
}

void test_telemetry_polls_slowly_without_a_vesc()
{
  Rig rig;
  Telemetry t;
  TelemetryConfig cfg;
  cfg.firmwareRetryMs = 100000; // one firmware ask, so only polls count below
  t.begin(rig.client, cfg);
  const uint32_t start = g_now;
  while (g_now - start < 2000) {
    rig.client.poll();
    t.tick();
    g_now += 10;
  }
  // Firmware ask plus polls at 0, 500, 1000 and 1500 ms, instead of 40 at 20 Hz.
  TEST_ASSERT_EQUAL_UINT32(1 + 4, rig.client.stats().framesSent);
  TEST_ASSERT_EQUAL(Link::WAITING, t.link());

  // Once the VESC answers, back to 20 Hz.
  g_now += 500;
  t.tick();
  rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL(Link::OK, t.link());
  const uint32_t sent = rig.client.stats().framesSent;
  g_now += 50;
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL_UINT32(sent + 1, rig.client.stats().framesSent);
}

void test_telemetry_skips_poll_while_pending()
{
  Rig rig;
  Telemetry t;
  TelemetryConfig cfg;
  cfg.pollMs = 50;
  cfg.absentPollMs = 50; // no reply in this test: keep the fast rate
  cfg.requestTimeoutMs = 200;
  t.begin(rig.client, cfg);
  t.tick();
  rig.written();
  g_now += 60;
  rig.client.poll();
  t.tick();
  TEST_ASSERT_TRUE(rig.written().empty()); // previous poll still pending: no second one
  g_now += 150; // the first poll times out at 200 ms
  rig.client.poll();
  t.tick();
  Bytes w = rig.written();
  TEST_ASSERT_FALSE(w.empty());
}

void test_telemetry_trip_survives_vesc_reboot()
{
  Rig rig;
  Telemetry t;
  t.begin(rig.client);
  SetupSample s;
  s.wh = 10.0f;
  s.distanceAbs = 1000.0f;
  rig.feed(frame(setupPayload(s, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  s.wh = 12.0f;
  s.distanceAbs = 3000.0f;
  rig.feed(frame(setupPayload(s, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, t.derived().tripWh);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, t.derived().tripKm);

  // VESC rebooted: counters restart near zero.
  s.wh = 0.5f;
  s.distanceAbs = 500.0f;
  rig.feed(frame(setupPayload(s, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, t.derived().tripWh);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f, t.derived().tripKm);
  s.wh = 1.5f;
  s.distanceAbs = 1500.0f;
  rig.feed(frame(setupPayload(s, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.0f, t.derived().tripWh);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.0f, t.derived().tripKm);
}

void test_telemetry_ignores_malformed_values()
{
  Rig rig;
  Telemetry t;
  t.begin(rig.client);
  Bytes p = setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true);
  p.resize(p.size() - 3);
  rig.feed(frame(p));
  rig.client.poll();
  TEST_ASSERT_FALSE(t.hasValues());
  TEST_ASSERT_EQUAL(Link::WAITING, t.link());
}

// ---------- Thermal limits ----------

void test_thermal_limits_byte_layout()
{
  const Bytes p = mcconfPayload(SIG_MASTER, true, 85, 100, 85, 120, 0.15f);
  ThermalLimits l;
  TEST_ASSERT_TRUE(parseThermalLimits(Packet { p.data(), p.size() }, nullptr, l));
  TEST_ASSERT_EQUAL_FLOAT(85, l.fetStartC);
  TEST_ASSERT_EQUAL_FLOAT(100, l.fetEndC);
  TEST_ASSERT_EQUAL_FLOAT(85, l.motorStartC);
  TEST_ASSERT_EQUAL_FLOAT(120, l.motorEndC);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.15f, l.accelDecrease);
  TEST_ASSERT_EQUAL_UINT32(SIG_MASTER, l.signature);
}

void test_thermal_limits_f16_layout_of_old_firmware()
{
  const Bytes p = mcconfPayload(SIG_602, false, 80.5f, 100, 85, 120.5f, 0.0f, 481);
  ThermalLimits l;
  TEST_ASSERT_TRUE(parseThermalLimits(Packet { p.data(), p.size() }, nullptr, l));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 80.5f, l.fetStartC);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 120.5f, l.motorEndC);
}

void test_thermal_limits_unknown_signature_uses_firmware_version()
{
  const Bytes p = mcconfPayload(123456789u, true, 85, 100, 90, 110, 0.15f);
  const Packet packet { p.data(), p.size() };
  ThermalLimits l;
  TEST_ASSERT_FALSE(parseThermalLimits(packet, nullptr, l)); // no version: refused, not guessed

  FirmwareInfo fw;
  fw.major = 7;
  fw.minor = 1;
  TEST_ASSERT_TRUE(parseThermalLimits(packet, &fw, l));
  TEST_ASSERT_EQUAL_FLOAT(90, l.motorStartC);

  fw.major = 6;
  fw.minor = 2; // would read float16 temperatures: the bytes make no sense that way, so refused
  TEST_ASSERT_FALSE(parseThermalLimits(packet, &fw, l));
}

void test_thermal_limits_refuses_implausible_or_short_replies()
{
  ThermalLimits l;
  Bytes p = mcconfPayload(SIG_MASTER, true, 100, 85, 85, 120, 0.15f); // start above end
  TEST_ASSERT_FALSE(parseThermalLimits(Packet { p.data(), p.size() }, nullptr, l));
  p = mcconfPayload(SIG_MASTER, true, 0, 100, 85, 120, 0.15f); // zero start
  TEST_ASSERT_FALSE(parseThermalLimits(Packet { p.data(), p.size() }, nullptr, l));
  p = mcconfPayload(SIG_MASTER, true, 85, 100, 85, 120, 0.15f);
  TEST_ASSERT_FALSE(parseThermalLimits(Packet { p.data(), 1 + 66 }, nullptr, l)); // cut before accel decrease
  p[0] = static_cast<uint8_t>(Command::GET_MCCONF_DEFAULT);
  TEST_ASSERT_FALSE(parseThermalLimits(Packet { p.data(), p.size() }, nullptr, l));
  TEST_ASSERT_FALSE(parseThermalLimits(Packet {}, nullptr, l));
}

void test_drive_ramp_matches_vesc()
{
  // mc_interface.c: utils_map(accel_dec, 0, 1, start, 25). 85 to 120 with 0.15 gives 76 to 105.75.
  const ThermalRamp r = driveRamp(85, 120, 0.15f);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 76.0f, r.startC);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 105.75f, r.endC);
  const ThermalRamp same = driveRamp(85, 120, 0);
  TEST_ASSERT_EQUAL_FLOAT(85, same.startC);
  TEST_ASSERT_EQUAL_FLOAT(120, same.endC);
}

static size_t countCommand(const Bytes& wire, Command cmd)
{
  Decoder d;
  size_t n = 0;
  for (const Bytes& p : decodeAll(wire, d))
    if (!p.empty() && p[0] == static_cast<uint8_t>(cmd))
      n++;
  return n;
}

// Brings telemetry to link OK with firmware 6.06 and returns what it wrote meanwhile.
static Bytes linkUp(Rig& rig, Telemetry& t)
{
  t.tick();
  rig.feed(frame(fwPayload(6, 6)));
  rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
  rig.client.poll();
  t.tick();
  return rig.written();
}

void test_telemetry_reads_limits_once_per_link_up()
{
  Rig rig;
  Telemetry t;
  t.begin(rig.client);
  Bytes w = linkUp(rig, t);
  TEST_ASSERT_EQUAL(1, countCommand(w, Command::GET_MCCONF));
  TEST_ASSERT_FALSE(t.hasLimits());

  rig.feed(frame(mcconfPayload(SIG_MASTER, true, 85, 100, 85, 120, 0.15f)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_TRUE(t.hasLimits());
  TEST_ASSERT_EQUAL_FLOAT(120, t.limits().motorEndC);

  // Riding on: polls only, no second config read.
  for (int i = 0; i < 100; i++) {
    g_now += 50;
    rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
    rig.client.poll();
    t.tick();
  }
  TEST_ASSERT_EQUAL(0, countCommand(rig.written(), Command::GET_MCCONF));

  // Lost, then back: read again, the VESC may have been swapped.
  g_now += 2500;
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL(Link::LOST, t.link());
  TEST_ASSERT_FALSE(t.hasLimits());
  rig.written();
  w = linkUp(rig, t);
  TEST_ASSERT_EQUAL(1, countCommand(w, Command::GET_MCCONF));
}

void test_telemetry_retries_limits_after_timeout_and_stops_on_unreadable_layout()
{
  Rig rig;
  Telemetry t;
  TelemetryConfig cfg;
  cfg.limitsTimeoutMs = 300;
  cfg.limitsRetryMs = 5000;
  t.begin(rig.client, cfg);
  linkUp(rig, t);

  auto keepAlive = [&](uint32_t ms) {
    Bytes all;
    for (uint32_t done = 0; done < ms; done += 50) {
      g_now += 50;
      rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
      rig.client.poll();
      t.tick();
      const Bytes w = rig.written();
      all.insert(all.end(), w.begin(), w.end());
    }
    return all;
  };

  // No reply: one retry after 5 s, not before.
  TEST_ASSERT_EQUAL(0, countCommand(keepAlive(4900), Command::GET_MCCONF));
  TEST_ASSERT_EQUAL(1, countCommand(keepAlive(200), Command::GET_MCCONF));

  // A reply this firmware's layout cannot be read from: no more asking while the link holds.
  rig.feed(frame(mcconfPayload(SIG_MASTER, true, 100, 85, 85, 120, 0.15f)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_FALSE(t.hasLimits());
  TEST_ASSERT_EQUAL(0, countCommand(keepAlive(20000), Command::GET_MCCONF));
}

void test_telemetry_refreshes_limits_and_takes_unasked_config()
{
  Rig rig;
  Telemetry t;
  t.begin(rig.client); // refresh every 60 s
  linkUp(rig, t);
  rig.feed(frame(mcconfPayload(SIG_MASTER, true, 85, 100, 85, 120, 0.15f)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL_FLOAT(120, t.limits().motorEndC);

  auto ride = [&](uint32_t ms) {
    Bytes all;
    for (uint32_t done = 0; done < ms; done += 50) {
      g_now += 50;
      rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
      rig.client.poll();
      t.tick();
      const Bytes w = rig.written();
      all.insert(all.end(), w.begin(), w.end());
    }
    return all;
  };

  TEST_ASSERT_EQUAL(0, countCommand(ride(59900), Command::GET_MCCONF));
  TEST_ASSERT_EQUAL(1, countCommand(ride(200), Command::GET_MCCONF));
  // New limits set in VESC Tool meanwhile: used once the refresh answers.
  rig.feed(frame(mcconfPayload(SIG_MASTER, true, 85, 100, 90, 130, 0.15f)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL_FLOAT(130, t.limits().motorEndC);

  // An unreadable refresh keeps the last good limits.
  ride(60000);
  rig.feed(frame(mcconfPayload(SIG_MASTER, true, 100, 85, 85, 120, 0.15f)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_TRUE(t.hasLimits());
  TEST_ASSERT_EQUAL_FLOAT(130, t.limits().motorEndC);

  // Config the VESC sends unasked (after a motor detection) is taken too.
  rig.feed(frame(mcconfPayload(SIG_MASTER, true, 85, 100, 95, 140, 0.15f)));
  rig.client.poll();
  t.tick();
  TEST_ASSERT_EQUAL_FLOAT(140, t.limits().motorEndC);
}

// ---------- BMS ----------

void test_parse_bms_full_reply()
{
  const Bytes p = bmsPayload(BmsSample {});
  BmsValues b;
  TEST_ASSERT_TRUE(parseBmsValues(Packet { p.data(), p.size() }, b));
  TEST_ASSERT_TRUE(b.present());
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 84.12f, b.vTot);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 45.5f, b.iIn);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 45.3f, b.iInIc);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 250.5f, b.whCnt);
  TEST_ASSERT_EQUAL_UINT8(4, b.cellCount);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 4.187f, b.cellMinV);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 4.205f, b.cellMaxV);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.018f, b.cellSpreadV());
  TEST_ASSERT_EQUAL_UINT64(0b1010, b.balancing);
  TEST_ASSERT_EQUAL_UINT(2, b.balancingCount());
  TEST_ASSERT_EQUAL_UINT8(3, b.tempCount);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 33.25f, b.temps[1]);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 33.25f, b.tempMaxCell);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.874f, b.soc);
  TEST_ASSERT_TRUE(b.hasSoc());
  TEST_ASSERT_EQUAL_UINT8(10, b.canId);
  TEST_ASSERT_TRUE(b.hasPressure);
  TEST_ASSERT_FLOAT_WITHIN(20.0f, 101325.0f, b.pressurePa);
  TEST_ASSERT_TRUE(b.hasStatus);
  TEST_ASSERT_EQUAL_UINT8(3, b.dataVersion);
  TEST_ASSERT_EQUAL_STRING("OK", b.status);
}

void test_parse_bms_reply_of_a_vesc_without_bms_is_not_present()
{
  const Bytes p = noBmsPayload();
  BmsValues b;
  TEST_ASSERT_TRUE(parseBmsValues(Packet { p.data(), p.size() }, b));
  TEST_ASSERT_FALSE(b.present());
  TEST_ASSERT_EQUAL_UINT8(255, b.canId);
  TEST_ASSERT_EQUAL_UINT8(0, b.cellCount);
  TEST_ASSERT_EQUAL_FLOAT(0, b.cellSpreadV());

  // A BMS id with no voltage yet (its first frames have not come) is not present either.
  BmsSample s;
  s.vTot = 0;
  const Bytes q = bmsPayload(s);
  TEST_ASSERT_TRUE(parseBmsValues(Packet { q.data(), q.size() }, b));
  TEST_ASSERT_FALSE(b.present());
}

void test_parse_bms_old_firmware_without_tail_and_without_soc()
{
  BmsSample s;
  s.tail = false;
  s.soc = 0;
  s.soh = 0;
  const Bytes p = bmsPayload(s);
  BmsValues b;
  TEST_ASSERT_TRUE(parseBmsValues(Packet { p.data(), p.size() }, b));
  TEST_ASSERT_TRUE(b.present());
  TEST_ASSERT_FALSE(b.hasSoc()); // the SoC frame has not come: the VESC sends zeros
  TEST_ASSERT_FALSE(b.hasPressure);
  TEST_ASSERT_FALSE(b.hasStatus);
}

void test_parse_bms_status_without_terminator_keeps_the_numbers()
{
  Bytes p = bmsPayload(BmsSample {});
  p.pop_back(); // "OK" without its NUL
  BmsValues b;
  TEST_ASSERT_TRUE(parseBmsValues(Packet { p.data(), p.size() }, b));
  TEST_ASSERT_FALSE(b.hasStatus);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 84.12f, b.vTot);
}

void test_parse_bms_refuses_short_oversized_and_wrong_replies()
{
  const Bytes full = bmsPayload(BmsSample {});
  BmsValues b;
  // Cut anywhere before the CAN id: refused, never read past the end.
  const size_t canIdEnd = full.size() - (4 * 4 + 2 + 1 + 3);
  for (size_t cut = 0; cut < canIdEnd; cut++)
    TEST_ASSERT_FALSE(parseBmsValues(Packet { full.data(), cut }, b));

  BmsSample many;
  many.cells.assign(51, 4.0f);
  many.balancing.clear();
  const Bytes tooMany = bmsPayload(many);
  TEST_ASSERT_FALSE(parseBmsValues(Packet { tooMany.data(), tooMany.size() }, b));

  Bytes wrong = full;
  wrong[0] = static_cast<uint8_t>(Command::GET_VALUES);
  TEST_ASSERT_FALSE(parseBmsValues(Packet { wrong.data(), wrong.size() }, b));

  BmsSample fifty;
  fifty.cells.assign(50, 4.0f);
  fifty.balancing.assign(50, 1);
  const Bytes max = bmsPayload(fifty);
  TEST_ASSERT_TRUE(parseBmsValues(Packet { max.data(), max.size() }, b));
  TEST_ASSERT_EQUAL_UINT(50, b.balancingCount());
}

namespace {
// Runs the loop for ms, feeding VESC values every tick (so the link stays up) and BMS values when given.
struct BmsRig {
  Rig rig;
  Telemetry t;
  int bmsAsks = 0;
  explicit BmsRig(const TelemetryConfig& cfg = {})
  {
    t.begin(rig.client, cfg);
  }
  void run(uint32_t ms, const Bytes* bms, bool vescAnswers = true)
  {
    const uint32_t end = g_now + ms;
    while (g_now < end) {
      if (vescAnswers)
        rig.feed(frame(setupPayload(SetupSample {}, TELEMETRY_SETUP_MASK, true)));
      if (bms)
        rig.feed(frame(*bms));
      rig.client.poll();
      t.tick();
      bmsAsks += countCommand(rig.written(), Command::BMS_GET_VALUES);
      g_now += 10;
    }
  }
};
}

void test_telemetry_prefers_bms_values_and_falls_back_silently()
{
  BmsRig r;
  r.run(300, nullptr);
  TEST_ASSERT_EQUAL(Link::OK, r.t.link());
  TEST_ASSERT_FALSE(r.t.bmsActive());
  // The VESC's own figures: 71.3 V, -12.5 A, 73.4 %.
  TEST_ASSERT_EQUAL(BatterySource::VESC, r.t.derived().batterySource);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 71.3f, r.t.derived().batteryVoltageV);
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 73.4f, r.t.derived().batteryPercent);

  const Bytes bms = bmsPayload(BmsSample {});
  r.run(200, &bms);
  TEST_ASSERT_TRUE(r.t.bmsActive());
  const Derived& d = r.t.derived();
  TEST_ASSERT_EQUAL(BatterySource::BMS, d.batterySource);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 84.12f, d.batteryVoltageV);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 45.5f, d.batteryCurrentA);
  TEST_ASSERT_FLOAT_WITHIN(0.5f, 84.12f * 45.5f, d.batteryPowerW);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 87.4f, d.batteryPercent);
  // Everything that is not battery data stays the VESC's.
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 50.0f, d.speedKmh);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 63.2f, d.tempMotor);

  // The BMS goes quiet: after bmsStaleMs the VESC's figures are back, without any error state.
  r.run(1200, nullptr);
  TEST_ASSERT_FALSE(r.t.bmsActive());
  TEST_ASSERT_EQUAL(BatterySource::VESC, r.t.derived().batterySource);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 71.3f, r.t.derived().batteryVoltageV);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, 71.3f * -12.5f, r.t.derived().batteryPowerW);
  TEST_ASSERT_EQUAL(Link::OK, r.t.link());
}

void test_telemetry_uses_vesc_soc_until_the_bms_reports_one()
{
  BmsRig r;
  BmsSample s;
  s.soc = 0;
  s.soh = 0;
  const Bytes bms = bmsPayload(s);
  r.run(300, &bms);
  TEST_ASSERT_TRUE(r.t.bmsActive());
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 84.12f, r.t.derived().batteryVoltageV); // voltage already from the BMS
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 73.4f, r.t.derived().batteryPercent); // level still the VESC's
}

void test_telemetry_does_not_ask_for_a_bms_before_the_vesc_answers()
{
  BmsRig r;
  r.run(2000, nullptr, false);
  TEST_ASSERT_EQUAL(0, r.bmsAsks);
}

void test_telemetry_backs_off_while_there_is_no_bms()
{
  BmsRig r;
  const Bytes none = noBmsPayload();
  r.run(61000, &none);
  TEST_ASSERT_FALSE(r.t.bmsActive());
  // The VESC answers a BMS request without a BMS too. Looks at about 0, 1, 3, 7, 15, 30, 45 and 60 s
  // instead of 600 polls.
  TEST_ASSERT_INT_WITHIN(1, 8, r.bmsAsks);
  TEST_ASSERT_EQUAL(BatterySource::VESC, r.t.derived().batterySource);
}

void test_telemetry_polls_the_bms_at_its_own_rate_once_found()
{
  BmsRig r;
  const Bytes bms = bmsPayload(BmsSample {});
  r.run(500, &bms);
  const int before = r.bmsAsks;
  r.run(1000, &bms);
  TEST_ASSERT_INT_WITHIN(1, 10, r.bmsAsks - before); // 100 ms
}

void test_telemetry_drops_a_bms_whose_values_freeze()
{
  BmsRig r;
  const Bytes bms = bmsPayload(BmsSample {});
  r.run(4000, &bms);
  TEST_ASSERT_TRUE(r.t.bmsActive()); // identical replies for 4 s: not yet
  r.run(2000, &bms);
  TEST_ASSERT_FALSE(r.t.bmsActive()); // 6 s: the VESC is repeating a value the BMS no longer updates
  TEST_ASSERT_EQUAL(BatterySource::VESC, r.t.derived().batterySource);

  // A reply that differs brings it back.
  BmsSample moved;
  moved.vTot = 83.9f;
  const Bytes next = bmsPayload(moved);
  r.run(200, &next);
  TEST_ASSERT_TRUE(r.t.bmsActive());
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 83.9f, r.t.derived().batteryVoltageV);
}

void test_telemetry_forgets_the_bms_when_the_vesc_is_lost()
{
  BmsRig r;
  const Bytes bms = bmsPayload(BmsSample {});
  r.run(300, &bms);
  TEST_ASSERT_TRUE(r.t.bmsActive());
  r.run(2600, nullptr, false); // the VESC goes silent
  TEST_ASSERT_EQUAL(Link::LOST, r.t.link());
  TEST_ASSERT_FALSE(r.t.bmsActive());
  // The VESC comes back with no BMS (a swapped controller): the gauge looks again from the start.
  const Bytes none = noBmsPayload();
  r.run(300, &none);
  TEST_ASSERT_EQUAL(BatterySource::VESC, r.t.derived().batterySource);
}

int main(int, char**)
{
  UNITY_BEGIN();
  RUN_TEST(test_reader_latches_failure_past_end);
  RUN_TEST(test_reader_cstring_needs_terminator);
  RUN_TEST(test_writer_refuses_overflow_and_saturates);
  RUN_TEST(test_encode_frame_matches_firmware_layout);
  RUN_TEST(test_encode_frame_uses_16_bit_length_above_255);
  RUN_TEST(test_encode_frame_refuses_empty_oversized_and_small_output);
  RUN_TEST(test_decoder_reads_back_to_back_frames_split_anywhere);
  RUN_TEST(test_decoder_skips_noise_between_frames);
  RUN_TEST(test_decoder_rejects_bad_crc_and_bad_end);
  RUN_TEST(test_decoder_rejects_overlong_length_forms);
  RUN_TEST(test_decoder_skips_frames_longer_than_the_cap);
  RUN_TEST(test_decoder_finds_frame_starting_inside_broken_one);
  RUN_TEST(test_decoder_resync_releases_frame_behind_false_start);
  RUN_TEST(test_parse_firmware_full_and_short);
  RUN_TEST(test_parse_setup_selective_with_telemetry_mask);
  RUN_TEST(test_parse_setup_full_reply);
  RUN_TEST(test_parse_setup_ignores_unknown_mask_bits);
  RUN_TEST(test_parse_setup_refuses_short_selective_reply);
  RUN_TEST(test_parse_values_full_old_firmware);
  RUN_TEST(test_parse_values_refuses_reply_without_fault_field);
  RUN_TEST(test_parse_print_and_ping);
  RUN_TEST(test_encoders_match_firmware_scaling);
  RUN_TEST(test_client_frames_request_with_can_forwarding);
  RUN_TEST(test_client_matches_out_of_order_replies);
  RUN_TEST(test_client_refuses_second_request_for_same_command);
  RUN_TEST(test_client_refuses_when_table_full);
  RUN_TEST(test_client_times_out_and_late_reply_goes_to_listeners);
  RUN_TEST(test_client_timeout_survives_clock_wrap);
  RUN_TEST(test_client_counts_unsolicited_and_delivers_print);
  RUN_TEST(test_client_listen_all_hears_everything);
  RUN_TEST(test_client_handler_may_send_next_request);
  RUN_TEST(test_client_send_takes_no_slot);
  RUN_TEST(test_client_errors_without_stream_or_on_short_write);
  RUN_TEST(test_client_cancel_all_and_restart);
  RUN_TEST(test_client_resyncs_after_idle);
  RUN_TEST(test_telemetry_polls_and_tracks_link);
  RUN_TEST(test_telemetry_skips_poll_while_pending);
  RUN_TEST(test_telemetry_polls_slowly_without_a_vesc);
  RUN_TEST(test_thermal_limits_byte_layout);
  RUN_TEST(test_thermal_limits_f16_layout_of_old_firmware);
  RUN_TEST(test_thermal_limits_unknown_signature_uses_firmware_version);
  RUN_TEST(test_thermal_limits_refuses_implausible_or_short_replies);
  RUN_TEST(test_drive_ramp_matches_vesc);
  RUN_TEST(test_telemetry_reads_limits_once_per_link_up);
  RUN_TEST(test_telemetry_retries_limits_after_timeout_and_stops_on_unreadable_layout);
  RUN_TEST(test_telemetry_refreshes_limits_and_takes_unasked_config);
  RUN_TEST(test_telemetry_trip_survives_vesc_reboot);
  RUN_TEST(test_telemetry_ignores_malformed_values);
  RUN_TEST(test_parse_bms_full_reply);
  RUN_TEST(test_parse_bms_reply_of_a_vesc_without_bms_is_not_present);
  RUN_TEST(test_parse_bms_old_firmware_without_tail_and_without_soc);
  RUN_TEST(test_parse_bms_status_without_terminator_keeps_the_numbers);
  RUN_TEST(test_parse_bms_refuses_short_oversized_and_wrong_replies);
  RUN_TEST(test_telemetry_prefers_bms_values_and_falls_back_silently);
  RUN_TEST(test_telemetry_uses_vesc_soc_until_the_bms_reports_one);
  RUN_TEST(test_telemetry_does_not_ask_for_a_bms_before_the_vesc_answers);
  RUN_TEST(test_telemetry_backs_off_while_there_is_no_bms);
  RUN_TEST(test_telemetry_polls_the_bms_at_its_own_rate_once_found);
  RUN_TEST(test_telemetry_drops_a_bms_whose_values_freeze);
  RUN_TEST(test_telemetry_forgets_the_bms_when_the_vesc_is_lost);
  return UNITY_END();
}
