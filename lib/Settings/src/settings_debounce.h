#pragma once

// Debounced saving: save once nothing changed for a quiet time (docs/settings.md, Storage). Headless.

#include <stdint.h>

namespace settings {

class SaveDebounce {
  public:
  explicit SaveDebounce(uint32_t quiet_ms = 2000)
      : m_quiet_ms(quiet_ms)
  {
  }

  void changed(uint32_t now_ms)
  {
    m_dirty = true;
    m_changed_ms = now_ms;
  }

  // True once per burst of changes, when it is time to save.
  bool due(uint32_t now_ms)
  {
    if (!m_dirty || now_ms - m_changed_ms < m_quiet_ms)
      return false;
    m_dirty = false;
    return true;
  }

  bool dirty() const { return m_dirty; }

  private:
  uint32_t m_quiet_ms;
  bool m_dirty = false;
  uint32_t m_changed_ms = 0;
};

} // namespace settings
