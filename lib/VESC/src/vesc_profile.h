#pragma once

// VESC motor profiles, as the VESC app has them: a set of current limits applied with SET_MCCONF_TEMP,
// either until the VESC reboots ("Set") or written to its flash ("Set as default") (docs/vesc.md, Profiles).
// The client polls the live limits (GET_MCCONF_TEMP) to know which profile runs, and reads them back after
// every write to check that it took. Single-threaded, main loop only. Headless.

#include <cstdint>

#include "vesc_client.h"
#include "vesc_commands.h"

namespace vesc {

// What a profile changes: the motor and the braking (regen) current, each as a share of the VESC's own limit.
struct Profile {
  float motorScale { 1 }; // 0 to 1
  float brakeScale { 1 }; // 0 to 1
};

// A profile from percent values, clamped to 0 to 100.
Profile profileFromPercent(int motorPercent, int brakePercent) noexcept;

struct ProfileConfig {
  uint32_t pollMs { 15000 }; // live limits are read again this often while connected
  uint32_t retryMs { 5000 }; // after a read that failed
  uint32_t readTimeoutMs { 300 };
  uint32_t writeTimeoutMs { 1500 }; // a store erases a flash sector before it answers
  uint32_t armMs { 3000 }; // how long "set as default" waits for its second tap
  float matchTolerance { 0.006f }; // scales closer than this are the same profile
};

class ProfileSwitcher {
  public:
  enum class Phase : uint8_t {
    IDLE,
    POLLING, // reading the live limits on a timer
    READING, // an apply began: reading the live limits to put the profile into
    WRITING, // SET_MCCONF_TEMP sent, waiting for its acknowledgement
    VERIFYING, // reading the limits back to check the write
  };
  enum class Outcome : uint8_t {
    NONE, // nothing applied yet, or one is running
    DONE, // written, read back and equal
    NO_REPLY, // the VESC did not answer in time (also: it does not know GET_MCCONF_TEMP)
    BAD_REPLY, // an answer that is not a plausible set of limits
    MISMATCH, // read back, but the limits are not the profile's
    REFUSED, // the request could not be sent
  };
  enum class StoreRequest : uint8_t {
    ARMED, // first tap: waiting for the second
    STARTED, // second tap in time: the store began
    BUSY, // another operation is running
  };

  // The client must outlive the switcher. Registers no listener; it uses requests only.
  void begin(Client& client, const ProfileConfig& config = {}) noexcept;

  // Starts due reads, expires the arming. Call every loop tick after client.poll(). `linkOk` is the telemetry
  // link: without it nothing is sent and the live limits are forgotten (the VESC may be another one next time).
  void tick(bool linkOk) noexcept;

  // Applies a profile until the VESC reboots. False while another operation is running.
  bool set(const Profile& profile) noexcept;
  // Applies a profile and stores it in the VESC's flash. The first call only arms; the second one for the same
  // profile within armMs writes. Arming is lost when another profile is requested or the time runs out.
  StoreRequest store(const Profile& profile) noexcept;
  bool armedFor(const Profile& profile) const noexcept;
  void disarm() noexcept { m_armed = false; }

  Phase phase() const noexcept { return m_phase; }
  bool busy() const noexcept { return m_phase == Phase::READING || m_phase == Phase::WRITING || m_phase == Phase::VERIFYING; }
  // Result of the last apply, and whether it was a store. NONE while one runs.
  Outcome outcome() const noexcept { return m_outcome; }
  bool lastWasStore() const noexcept { return m_lastStore; }
  // Counts finished applies, successful or not: compare to know one just ended.
  uint32_t finished() const noexcept { return m_finished; }

  // The live limits, once read. Forgotten when the link is lost.
  bool hasLive() const noexcept { return m_hasLive; }
  const McconfTemp& live() const noexcept { return m_live; }
  // Counts live reads: compare to know whether the limits were read again.
  uint32_t liveSequence() const noexcept { return m_liveSequence; }
  bool liveMatches(const Profile& profile) const noexcept;

  private:
  void startRead() noexcept;
  void onRead(Status status, const Packet& reply) noexcept;
  void onWrite(Status status, const Packet& reply) noexcept;
  void writeProfile() noexcept;
  void finish(Outcome outcome) noexcept;
  bool matches(const McconfTemp& limits, const Profile& profile) const noexcept;
  static Outcome failure(Status status) noexcept;

  Client* m_client { nullptr };
  ProfileConfig m_config {};
  Phase m_phase { Phase::IDLE };
  Outcome m_outcome { Outcome::NONE };
  bool m_lastStore { false };
  uint32_t m_finished { 0 };

  Profile m_target {};
  bool m_store { false };

  bool m_armed { false };
  Profile m_armedProfile {};
  uint32_t m_armedMs { 0 };

  McconfTemp m_live {};
  bool m_hasLive { false };
  uint32_t m_liveSequence { 0 };
  uint32_t m_lastReadMs { 0 }; // start of the last read
  bool m_polledOnce { false };
  bool m_lastReadFailed { false };
  uint8_t m_failedReads { 0 }; // in a row, while no limits are known
  bool m_unsupported { false }; // the VESC never answered GET_MCCONF_TEMP: stop asking until the link comes back
  bool m_linkWasOk { false };
};

}
