#pragma once

// Presence of an optional part (docs/architecture.md, Optional parts).
// The integrator may leave out any part: an absent part is a normal state, not an error.
// Presence decides when to look for the part again and reports only the moments it appears or goes,
// so the glue code logs once per change and never retries in a tight loop.
// Headless: no Arduino, no I2C. The caller does the probing and tells Presence what happened.

#include <cstdint>

namespace module {

struct PresenceConfig {
  uint32_t firstRetryMs { 5000 }; // wait before the first look after a failed probe
  uint32_t maxRetryMs { 60000 }; // the wait doubles after each failed look, up to this
  uint8_t failuresToLose { 3 }; // consecutive failed transfers before a present part counts as gone
};

enum class Change : uint8_t {
  NONE,
  FOUND, // was absent or unknown, answered now
  LOST, // was present, stopped answering
};

class Presence {
  public:
  explicit Presence(const PresenceConfig& config = PresenceConfig {}) noexcept
      : m_config(config)
  {
  }

  bool present() const noexcept { return m_present; }

  // True when the caller should probe now: the part is absent and the back-off has run out.
  bool shouldProbe(uint32_t nowMs) const noexcept
  {
    return !m_present && (!m_probed || static_cast<uint32_t>(nowMs - m_lastProbeMs) >= m_waitMs);
  }

  // Result of a probe. A failure doubles the wait before the next one.
  Change probed(bool answered, uint32_t nowMs) noexcept
  {
    const bool first = !m_probed;
    m_probed = true;
    m_lastProbeMs = nowMs;
    if (answered) {
      m_present = true;
      m_failures = 0;
      m_waitMs = m_config.firstRetryMs;
      return Change::FOUND;
    }
    m_waitMs = first ? m_config.firstRetryMs : grow(m_waitMs);
    return Change::NONE;
  }

  // Result of a transfer with a present part. A short glitch is tolerated; a run of failures is a loss.
  Change transferred(bool ok, uint32_t nowMs) noexcept
  {
    if (!m_present)
      return Change::NONE;
    if (ok) {
      m_failures = 0;
      return Change::NONE;
    }
    if (++m_failures < m_config.failuresToLose)
      return Change::NONE;
    m_present = false;
    m_failures = 0;
    m_lastProbeMs = nowMs;
    m_waitMs = m_config.firstRetryMs;
    return Change::LOST;
  }

  // Wait before the next probe, for logs.
  uint32_t retryMs() const noexcept { return m_waitMs; }

  private:
  uint32_t grow(uint32_t wait) const noexcept
  {
    const uint32_t doubled = wait > m_config.maxRetryMs / 2 ? m_config.maxRetryMs : wait * 2;
    return doubled < m_config.firstRetryMs ? m_config.firstRetryMs : doubled;
  }

  PresenceConfig m_config;
  bool m_present { false };
  bool m_probed { false };
  uint8_t m_failures { 0 };
  uint32_t m_lastProbeMs { 0 };
  uint32_t m_waitMs { 0 };
};

}
