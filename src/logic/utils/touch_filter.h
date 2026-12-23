#pragma once

// Turns raw touch reads into the state LVGL sees (docs/ui.md, Touch).
// The touch chip answers over I2C that can fail or return a frame without a finger between two frames.
// LVGL takes a released state as a lifted finger and ends the swipe. So while a finger is down, one empty read and a
// short run of failed reads keep the last position and the pressed state; only a run of them lifts the finger.
// Headless: no Arduino, no I2C. The caller does the read and passes what came back.

#include <cstdint>

namespace touch {

enum class Read : uint8_t {
  FINGER, // a valid read with a finger at x, y
  EMPTY, // a valid read with no finger
  FAILED, // the bus failed or the chip sent a frame that makes no sense
};

struct Config {
  uint8_t emptyToRelease { 2 }; // consecutive empty reads that lift a finger
  uint8_t failedToRelease { 4 }; // consecutive failed reads that lift a finger
};

struct State {
  bool pressed { false };
  uint16_t x { 0 };
  uint16_t y { 0 };
};

class Filter {
public:
  explicit Filter(Config config = Config {})
      : m_config(config)
  {
  }

  State update(Read read, uint16_t x, uint16_t y)
  {
    switch (read) {
    case Read::FINGER:
      m_state = State { true, x, y };
      m_empty = 0;
      m_failed = 0;
      break;
    case Read::EMPTY:
      m_failed = 0;
      if (m_state.pressed && ++m_empty >= m_config.emptyToRelease)
        release();
      else if (!m_state.pressed)
        m_empty = 0;
      break;
    case Read::FAILED:
      m_empty = 0;
      if (m_state.pressed && ++m_failed >= m_config.failedToRelease)
        release();
      else if (!m_state.pressed)
        m_failed = 0;
      break;
    }
    return m_state;
  }

private:
  void release()
  {
    m_state.pressed = false;
    m_empty = 0;
    m_failed = 0;
  }

  Config m_config;
  State m_state;
  uint8_t m_empty { 0 };
  uint8_t m_failed { 0 };
};

} // namespace touch
