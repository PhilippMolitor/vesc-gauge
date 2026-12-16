#include "vesc_codec.h"

#include <cmath>
#include <cstring>
#include <limits>

#include "crc.h"

namespace vesc {

// Reader

bool Reader::take(size_t count) noexcept
{
  if (!m_ok || count > m_size - m_pos) {
    m_ok = false;
    return false;
  }
  return true;
}

uint8_t Reader::u8() noexcept
{
  if (!take(1))
    return 0;
  return m_data[m_pos++];
}

uint16_t Reader::u16() noexcept
{
  if (!take(2))
    return 0;
  const uint16_t value = static_cast<uint16_t>((static_cast<uint16_t>(m_data[m_pos]) << 8) | m_data[m_pos + 1]);
  m_pos += 2;
  return value;
}

uint32_t Reader::u32() noexcept
{
  if (!take(4))
    return 0;
  const uint32_t value = (static_cast<uint32_t>(m_data[m_pos]) << 24)
      | (static_cast<uint32_t>(m_data[m_pos + 1]) << 16)
      | (static_cast<uint32_t>(m_data[m_pos + 2]) << 8)
      | static_cast<uint32_t>(m_data[m_pos + 3]);
  m_pos += 4;
  return value;
}

float Reader::f32Auto() noexcept
{
  const uint32_t res = u32();
  int e = static_cast<int>((res >> 23) & 0xFF);
  const uint32_t sig = res & 0x7FFFFF;
  float value = 0.0f;
  if (e != 0 || sig != 0) {
    value = static_cast<float>(sig) / (8388608.0f * 2.0f) + 0.5f;
    e -= 126;
  }
  if ((res & (1u << 31)) != 0)
    value = -value;
  return std::ldexp(value, e);
}

bool Reader::skip(size_t count) noexcept
{
  if (!take(count))
    return false;
  m_pos += count;
  return true;
}

bool Reader::bytes(uint8_t* out, size_t count) noexcept
{
  if (!take(count))
    return false;
  if (out && count > 0)
    std::memcpy(out, m_data + m_pos, count);
  m_pos += count;
  return true;
}

bool Reader::cstring(char* out, size_t outSize) noexcept
{
  if (!m_ok)
    return false;
  const size_t rest = m_size - m_pos;
  const void* nul = rest > 0 ? std::memchr(m_data + m_pos, 0, rest) : nullptr;
  if (!nul) {
    m_ok = false;
    if (out && outSize > 0)
      out[0] = '\0';
    return false;
  }
  const size_t len = static_cast<size_t>(static_cast<const uint8_t*>(nul) - (m_data + m_pos));
  if (out && outSize > 0) {
    const size_t copy = len < outSize - 1 ? len : outSize - 1;
    std::memcpy(out, m_data + m_pos, copy);
    out[copy] = '\0';
  }
  m_pos += len + 1;
  return true;
}

// Writer

bool Writer::room(size_t count) noexcept
{
  if (!m_ok || count > m_cap - m_pos) {
    m_ok = false;
    return false;
  }
  return true;
}

void Writer::u8(uint8_t value) noexcept
{
  if (room(1))
    m_data[m_pos++] = value;
}

void Writer::u16(uint16_t value) noexcept
{
  if (!room(2))
    return;
  m_data[m_pos++] = static_cast<uint8_t>(value >> 8);
  m_data[m_pos++] = static_cast<uint8_t>(value);
}

void Writer::u32(uint32_t value) noexcept
{
  if (!room(4))
    return;
  m_data[m_pos++] = static_cast<uint8_t>(value >> 24);
  m_data[m_pos++] = static_cast<uint8_t>(value >> 16);
  m_data[m_pos++] = static_cast<uint8_t>(value >> 8);
  m_data[m_pos++] = static_cast<uint8_t>(value);
}

namespace {
  template <typename T>
  T saturate(float value) noexcept
  {
    if (std::isnan(value))
      return 0;
    const float lo = static_cast<float>(std::numeric_limits<T>::min());
    const float hi = static_cast<float>(std::numeric_limits<T>::max());
    if (value <= lo)
      return std::numeric_limits<T>::min();
    if (value >= hi)
      return std::numeric_limits<T>::max();
    return static_cast<T>(value);
  }
}

void Writer::f16(float value, float scale) noexcept
{
  i16(saturate<int16_t>(value * scale));
}

void Writer::f32Auto(float value) noexcept
{
  if (!std::isfinite(value) || std::fabs(value) < 1.5e-38f)
    value = 0.0f;
  int e = 0;
  const float sig = std::frexp(value, &e);
  const float sigAbs = std::fabs(sig);
  uint32_t sigI = 0;
  if (sigAbs >= 0.5f) {
    sigI = static_cast<uint32_t>((sigAbs - 0.5f) * 2.0f * 8388608.0f);
    e += 126;
  }
  uint32_t res = (static_cast<uint32_t>(e & 0xFF) << 23) | (sigI & 0x7FFFFF);
  if (sig < 0.0f)
    res |= 1u << 31;
  u32(res);
}

void Writer::f32(float value, float scale) noexcept
{
  i32(saturate<int32_t>(value * scale));
}

void Writer::bytes(const uint8_t* data, size_t count) noexcept
{
  if (count == 0)
    return;
  if (!data) {
    m_ok = false;
    return;
  }
  if (!room(count))
    return;
  std::memcpy(m_data + m_pos, data, count);
  m_pos += count;
}

// Framing

uint16_t crc16(const uint8_t* data, size_t size) noexcept
{
  return ::crc16(data, size);
}

size_t encodeFrame(const uint8_t* payload, size_t payloadSize, uint8_t* out, size_t outCapacity) noexcept
{
  if (!payload || payloadSize == 0 || payloadSize > MAX_PAYLOAD)
    return 0;
  Writer w(out, outCapacity);
  if (payloadSize <= 255) {
    w.u8(FRAME_START_SHORT);
    w.u8(static_cast<uint8_t>(payloadSize));
  } else {
    w.u8(FRAME_START_MEDIUM);
    w.u16(static_cast<uint16_t>(payloadSize));
  }
  w.bytes(payload, payloadSize);
  w.u16(crc16(payload, payloadSize));
  w.u8(FRAME_END);
  return w.ok() ? w.size() : 0;
}

Decoder::Attempt Decoder::attempt(size_t& frameSize, size_t& payloadStart, size_t& payloadSize) const noexcept
{
  if (m_len == 0)
    return Attempt::NEED_MORE;

  const uint8_t start = m_buf[0];
  if (start != FRAME_START_SHORT && start != FRAME_START_MEDIUM && start != FRAME_START_LONG)
    return Attempt::NOT_A_FRAME;

  // The start byte equals the header size: 2, 3 or 4 bytes.
  const size_t header = start;
  if (m_len < header)
    return Attempt::NEED_MORE;

  size_t len = 0;
  if (start == FRAME_START_SHORT) {
    len = m_buf[1];
    if (len < 1)
      return Attempt::BAD_FRAME;
  } else if (start == FRAME_START_MEDIUM) {
    len = (static_cast<size_t>(m_buf[1]) << 8) | m_buf[2];
    // Same limit as the VESC firmware's packet.c: a shorter payload uses the short form.
    if (len < 255)
      return Attempt::BAD_FRAME;
  } else {
    len = (static_cast<size_t>(m_buf[1]) << 16) | (static_cast<size_t>(m_buf[2]) << 8) | m_buf[3];
    if (len < 65535)
      return Attempt::BAD_FRAME;
  }

  if (len > MAX_PAYLOAD)
    return Attempt::BAD_FRAME;

  const size_t total = header + len + 3;
  if (m_len < total)
    return Attempt::NEED_MORE;

  if (m_buf[total - 1] != FRAME_END)
    return Attempt::BAD_FRAME;

  const uint16_t expected = static_cast<uint16_t>((static_cast<uint16_t>(m_buf[header + len]) << 8) | m_buf[header + len + 1]);
  if (crc16(m_buf.data() + header, len) != expected)
    return Attempt::BAD_CRC;

  frameSize = total;
  payloadStart = header;
  payloadSize = len;
  return Attempt::FRAME;
}

void Decoder::drop(size_t count) noexcept
{
  if (count >= m_len) {
    m_len = 0;
    return;
  }
  std::memmove(m_buf.data(), m_buf.data() + count, m_len - count);
  m_len -= count;
}

void Decoder::push(uint8_t byte) noexcept
{
  // Cannot happen with the length cap below (a full buffer always decides), but never write past the end.
  if (m_len >= m_buf.size()) {
    drop(1);
    m_counters.droppedBytes++;
  }
  m_buf[m_len++] = byte;
  scan();
}

void Decoder::resync() noexcept
{
  if (m_len == 0)
    return;
  m_counters.droppedBytes++;
  drop(1);
  scan();
}

void Decoder::scan() noexcept
{
  // Each pass either waits for more bytes or removes at least one, so this ends.
  while (m_len > 0) {
    size_t frameSize = 0;
    size_t payloadStart = 0;
    size_t payloadSize = 0;
    const Attempt result = attempt(frameSize, payloadStart, payloadSize);

    if (result == Attempt::NEED_MORE)
      return;

    if (result == Attempt::FRAME) {
      m_counters.frames++;
      if (m_sink)
        m_sink(m_buf.data() + payloadStart, payloadSize);
      drop(frameSize);
      continue;
    }

    if (result == Attempt::BAD_CRC)
      m_counters.crcErrors++;
    else if (result == Attempt::BAD_FRAME)
      m_counters.framingErrors++;
    m_counters.droppedBytes++;
    drop(1);
  }
}

void Decoder::push(const uint8_t* data, size_t size) noexcept
{
  if (!data)
    return;
  for (size_t i = 0; i < size; i++)
    push(data[i]);
}

}
