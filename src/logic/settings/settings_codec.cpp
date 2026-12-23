#include "settings_codec.h"

namespace settings {

const char* decode_status_name(DecodeStatus status)
{
  switch (status) {
  case DecodeStatus::OK:
    return "ok";
  case DecodeStatus::MIGRATED:
    return "migrated";
  case DecodeStatus::EMPTY:
    return "empty";
  case DecodeStatus::BAD_MAGIC:
    return "bad magic";
  case DecodeStatus::BAD_LENGTH:
    return "bad length";
  case DecodeStatus::BAD_CRC:
    return "bad crc";
  case DecodeStatus::TOO_NEW:
    return "too new";
  }
  return "?";
}

uint32_t crc32(const uint8_t* data, size_t len)
{
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (int b = 0; b < 8; b++)
      crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}

namespace {

class Writer {
  public:
  Writer(uint8_t* buf, size_t cap)
      : m_buf(buf)
      , m_cap(cap)
  {
  }
  void u8(uint8_t v)
  {
    if (m_pos < m_cap)
      m_buf[m_pos] = v;
    m_pos++;
  }
  void u16(uint16_t v)
  {
    u8(static_cast<uint8_t>(v));
    u8(static_cast<uint8_t>(v >> 8));
  }
  void u32(uint32_t v)
  {
    u16(static_cast<uint16_t>(v));
    u16(static_cast<uint16_t>(v >> 16));
  }
  size_t pos() const { return m_pos; }

  private:
  uint8_t* m_buf;
  size_t m_cap;
  size_t m_pos = 0;
};

class Reader {
  public:
  Reader(const uint8_t* buf, size_t len)
      : m_buf(buf)
      , m_len(len)
  {
  }
  uint8_t u8() { return m_pos < m_len ? m_buf[m_pos++] : 0; }
  uint16_t u16()
  {
    uint16_t lo = u8();
    return static_cast<uint16_t>(lo | (u8() << 8));
  }
  uint32_t u32()
  {
    uint32_t lo = u16();
    return lo | (static_cast<uint32_t>(u16()) << 16);
  }
  bool flag() { return u8() != 0; }

  private:
  const uint8_t* m_buf;
  size_t m_len;
  size_t m_pos = 0;
};

void write_payload_v1(const Settings& s, Writer& w)
{
  w.u8(static_cast<uint8_t>(s.speed_unit));
  w.u8(s.last_page);
  w.u16(s.speed_scale_kmh);
  w.u16(s.power_scale_w);
  w.u16(s.regen_scale_w);
  w.u8(s.motor_warn_c);
  w.u8(s.motor_max_c);
  w.u8(s.fet_warn_c);
  w.u8(s.fet_max_c);
  w.u8(s.vesc_can_id);
  w.u8(s.wled_enabled);
  w.u8(s.wled_channel);
  w.u8(s.auto_enabled);
  for (const auto& a : s.auto_states) {
    w.u8(a.enabled);
    w.u8(a.preset);
    w.u8(a.brightness);
  }
  w.u8(s.auto_fast_kmh);
  w.u16(s.auto_regen_w);
  w.u8(s.auto_idle_s);
  w.u8(s.auto_speed_brightness);
}

void read_payload_v1(Reader& r, Settings& s)
{
  s.speed_unit = static_cast<SpeedUnit>(r.u8());
  s.last_page = r.u8();
  s.speed_scale_kmh = r.u16();
  s.power_scale_w = r.u16();
  s.regen_scale_w = r.u16();
  s.motor_warn_c = r.u8();
  s.motor_max_c = r.u8();
  s.fet_warn_c = r.u8();
  s.fet_max_c = r.u8();
  s.vesc_can_id = r.u8();
  s.wled_enabled = r.flag();
  s.wled_channel = r.u8();
  s.auto_enabled = r.flag();
  for (auto& a : s.auto_states) {
    a.enabled = r.flag();
    a.preset = r.u8();
    a.brightness = r.u8();
  }
  s.auto_fast_kmh = r.u8();
  s.auto_regen_w = r.u16();
  s.auto_idle_s = r.u8();
  s.auto_speed_brightness = r.flag();
}

// Version 2 adds the VESC profiles after the version 1 fields.
void write_payload_v2(const Settings& s, Writer& w)
{
  write_payload_v1(s, w);
  for (const auto& p : s.vesc_profiles) {
    w.u8(p.motor_percent);
    w.u8(p.brake_percent);
  }
  w.u8(s.vesc_profile_default);
}

void read_payload_v2(Reader& r, Settings& s)
{
  read_payload_v1(r, s);
  for (auto& p : s.vesc_profiles) {
    p.motor_percent = r.u8();
    p.brake_percent = r.u8();
  }
  s.vesc_profile_default = r.u8();
}

// Payload size of each known version, index = version. 0: unknown.
size_t payload_size(uint16_t version)
{
  switch (version) {
  case 1:
    return PAYLOAD_SIZE_V1;
  case 2:
    return PAYLOAD_SIZE_V2;
  default:
    return 0;
  }
}

} // namespace

size_t encode(const Settings& s, uint8_t* out, size_t cap)
{
  if (out == nullptr || cap < BLOB_MAX)
    return 0;

  Writer payload(out + HEADER_SIZE, cap - HEADER_SIZE);
  write_payload_v2(s, payload);

  Writer header(out, HEADER_SIZE);
  header.u32(MAGIC);
  header.u16(VERSION);
  header.u16(static_cast<uint16_t>(payload.pos()));
  header.u32(crc32(out + HEADER_SIZE, payload.pos()));
  return HEADER_SIZE + payload.pos();
}

DecodeStatus decode(const uint8_t* in, size_t len, Settings& out)
{
  out = Settings {};
  if (in == nullptr || len == 0)
    return DecodeStatus::EMPTY;
  if (len < HEADER_SIZE)
    return DecodeStatus::BAD_LENGTH;

  Reader header(in, HEADER_SIZE);
  if (header.u32() != MAGIC)
    return DecodeStatus::BAD_MAGIC;
  const uint16_t version = header.u16();
  const uint16_t payload_len = header.u16();
  const uint32_t crc = header.u32();

  if (version > VERSION)
    return DecodeStatus::TOO_NEW;
  const size_t expected = payload_size(version);
  if (expected == 0 || payload_len != expected || len != HEADER_SIZE + expected)
    return DecodeStatus::BAD_LENGTH;
  if (crc32(in + HEADER_SIZE, payload_len) != crc)
    return DecodeStatus::BAD_CRC;

  Settings s;
  Reader payload(in + HEADER_SIZE, payload_len);
  // Each version reads its own layout; fields a version does not have keep their defaults, which is the
  // whole migration from version 1 to 2.
  switch (version) {
  case 1:
    read_payload_v1(payload, s);
    break;
  case 2:
    read_payload_v2(payload, s);
    break;
  default:
    return DecodeStatus::BAD_LENGTH;
  }

  clamp(s);
  out = s;
  return version == VERSION ? DecodeStatus::OK : DecodeStatus::MIGRATED;
}

} // namespace settings
