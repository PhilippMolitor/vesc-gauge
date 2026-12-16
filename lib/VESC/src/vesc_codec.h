#pragma once

// Bounds-checked big-endian reading and writing, and VESC framing (docs/vesc.md, Framing).
// Headless: standard library only.

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>

#include "vesc_protocol.h"

namespace vesc {

// Reads big-endian values from a byte range. A read past the end returns 0 and latches ok() to false,
// so a parser can read every field and check ok() once at the end.
class Reader {
  public:
  Reader(const uint8_t* data, size_t size) noexcept
      : m_data(data)
      , m_size(data ? size : 0)
  {
  }

  bool ok() const noexcept { return m_ok; }
  size_t position() const noexcept { return m_pos; }
  size_t remaining() const noexcept { return m_ok ? m_size - m_pos : 0; }
  bool atEnd() const noexcept { return remaining() == 0; }

  uint8_t u8() noexcept;
  uint16_t u16() noexcept;
  int16_t i16() noexcept { return static_cast<int16_t>(u16()); }
  uint32_t u32() noexcept;
  int32_t i32() noexcept { return static_cast<int32_t>(u32()); }
  float f16(float scale) noexcept { return static_cast<float>(i16()) / scale; }
  float f32(float scale) noexcept { return static_cast<float>(i32()) / scale; }
  // The VESC's self-scaling float (buffer_get_float32_auto): sign, 8-bit exponent and 23-bit significand.
  float f32Auto() noexcept;
  bool skip(size_t count) noexcept;
  // Copies a NUL-terminated string into out (always terminated, truncated to fit) and moves past its NUL.
  // Fails when no NUL is found before the end.
  bool cstring(char* out, size_t outSize) noexcept;
  // Copies count bytes into out.
  bool bytes(uint8_t* out, size_t count) noexcept;

  private:
  bool take(size_t count) noexcept;

  const uint8_t* m_data;
  size_t m_size;
  size_t m_pos { 0 };
  bool m_ok { true };
};

// Writes big-endian values into a fixed buffer. A write past the capacity is dropped and latches ok() to false.
class Writer {
  public:
  Writer(uint8_t* data, size_t capacity) noexcept
      : m_data(data)
      , m_cap(data ? capacity : 0)
  {
  }

  bool ok() const noexcept { return m_ok; }
  size_t size() const noexcept { return m_pos; }

  void u8(uint8_t value) noexcept;
  void u16(uint16_t value) noexcept;
  void i16(int16_t value) noexcept { u16(static_cast<uint16_t>(value)); }
  void u32(uint32_t value) noexcept;
  void i32(int32_t value) noexcept { u32(static_cast<uint32_t>(value)); }
  // Scaled fixed point, rounded toward zero and saturated to the integer range, as the VESC firmware expects.
  void f16(float value, float scale) noexcept;
  void f32(float value, float scale) noexcept;
  // buffer_append_float32_auto. A value that is not finite is written as 0.
  void f32Auto(float value) noexcept;
  void bytes(const uint8_t* data, size_t count) noexcept;

  private:
  bool room(size_t count) noexcept;

  uint8_t* m_data;
  size_t m_cap;
  size_t m_pos { 0 };
  bool m_ok { true };
};

// CRC-16/XMODEM as the VESC computes it.
uint16_t crc16(const uint8_t* data, size_t size) noexcept;

// Wraps a payload into a frame. Returns the frame size, or 0 when the payload is empty, larger than
// MAX_PAYLOAD or the output is too small.
size_t encodeFrame(const uint8_t* payload, size_t payloadSize, uint8_t* out, size_t outCapacity) noexcept;

// Turns a byte stream into payloads. Every rejected attempt drops exactly one byte, so a frame that
// starts inside a broken one is still found.
class Decoder {
  public:
  // Called for each valid payload. The pointer is only valid during the call.
  using Sink = std::function<void(const uint8_t* payload, size_t size)>;

  struct Counters {
    uint32_t frames { 0 };
    uint32_t crcErrors { 0 }; // header and end byte fine, CRC wrong
    uint32_t framingErrors { 0 }; // bad length form, too long, wrong end byte
    uint32_t droppedBytes { 0 }; // bytes skipped while resyncing, including noise between frames
  };

  void setSink(Sink sink) { m_sink = std::move(sink); }
  void push(uint8_t byte) noexcept;
  void push(const uint8_t* data, size_t size) noexcept;
  void reset() noexcept { m_len = 0; }
  // Gives up on the frame being collected: drops its first byte and looks for a frame in the rest.
  // The client calls this when the line went quiet with bytes buffered, so a corrupt length byte that
  // promised a long frame does not hold back complete frames behind it.
  void resync() noexcept;
  const Counters& counters() const noexcept { return m_counters; }
  size_t buffered() const noexcept { return m_len; }

  private:
  enum class Attempt : uint8_t { NEED_MORE, NOT_A_FRAME, BAD_FRAME, BAD_CRC, FRAME };

  Attempt attempt(size_t& frameSize, size_t& payloadStart, size_t& payloadSize) const noexcept;
  void drop(size_t count) noexcept;
  void scan() noexcept;

  std::array<uint8_t, MAX_FRAME> m_buf {};
  size_t m_len { 0 };
  Sink m_sink;
  Counters m_counters;
};

}
