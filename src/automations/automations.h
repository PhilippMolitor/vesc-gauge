#pragma once

// WLED automations: pick one look from what the vehicle is doing (docs/wled.md, Automations).
// Headless: fed with plain telemetry values and the time, returns WiZmote button codes.

#include <stddef.h>
#include <stdint.h>

#include "../wled_esp_now/wizmote.h"

namespace automations {

// Ordered by priority: a higher value wins. Also the index into Config::states.
enum class State : uint8_t {
  IDLE = 0,
  RIDING,
  FAST,
  REGEN,
  HOT,
  LINK_LOST,
  FAULT,
  NONE, // nothing chosen yet (boot) or every state turned off
};

static constexpr size_t STATE_COUNT = static_cast<size_t>(State::NONE);

const char* state_name(State state);

// The VESC link as telemetry reports it (docs/architecture.md, Link state).
enum class Link : uint8_t {
  WAITING,
  OK,
  STALE,
  LOST,
};

// What the automations read. The telemetry module fills it; nothing else is needed.
struct Inputs {
  float speed_kmh = 0.0f; // absolute value is used
  float battery_power_w = 0.0f; // negative while regenerating
  float temp_motor_c = 0.0f;
  float temp_fet_c = 0.0f;
  uint8_t fault_code = 0; // 0: no fault
  Link link = Link::WAITING;
};

// Brightness of a look: OFF, a level 1 to 10, or KEEP (send nothing).
static constexpr uint8_t BRIGHTNESS_OFF = 0;
static constexpr uint8_t BRIGHTNESS_MAX = 10;
static constexpr uint8_t BRIGHTNESS_KEEP = 11;
// Preset of a look: 1 to 16, or KEEP (send nothing).
static constexpr uint8_t PRESET_KEEP = 0;

struct Look {
  uint8_t preset = PRESET_KEEP;
  uint8_t brightness = BRIGHTNESS_KEEP;
};

struct StateConfig {
  bool enabled = true;
  Look look;
};

struct Config {
  bool enabled = true;
  StateConfig states[STATE_COUNT] = {
    { true, { 1, 3 } }, // idle
    { true, { 2, 6 } }, // riding
    { true, { 3, 10 } }, // fast
    { true, { 4, 8 } }, // regen
    { true, { 5, 10 } }, // hot
    { true, { PRESET_KEEP, 2 } }, // link lost
    { true, { 6, 10 } }, // fault
  };
  float fast_kmh = 40.0f;
  float regen_w = 300.0f;
  uint32_t idle_delay_ms = 5000;
  bool speed_brightness = false;
  float motor_warn_c = 80.0f;
  float fet_warn_c = 70.0f;
};

// Enough room for one update: power, preset, brightness.
static constexpr size_t MAX_COMMANDS = 3;

class Engine {
  public:
  static constexpr float RIDING_ENTER_KMH = 3.0f;
  static constexpr float RIDING_LEAVE_KMH = 2.0f;
  static constexpr float FAST_HYSTERESIS_KMH = 3.0f;
  static constexpr float HOT_HYSTERESIS_C = 5.0f;
  static constexpr uint32_t FAULT_CLEAR_MS = 2000;
  static constexpr uint32_t REGEN_ENTER_MS = 300;
  static constexpr uint32_t MIN_HOLD_MS = 1000;

  void configure(const Config& config);
  const Config& config() const { return m_config; }

  // Evaluates the rules. Writes the commands needed to reach the chosen look into `out`
  // (at most `cap`, MAX_COMMANDS is always enough) and returns how many. 0 when nothing changed.
  size_t update(const Inputs& inputs, uint32_t now_ms, wled_wizmote_cmd* out, size_t cap);

  // The rider used the manual controls: stop sending until the state changes, then send the full look.
  void pause_until_state_change();
  bool paused() const { return m_paused; }

  // The whole look of `state` (power on, preset, brightness), for the settings screen's test button.
  // Pauses like manual control. Returns the number of commands written.
  size_t test_look(State state, wled_wizmote_cmd* out, size_t cap);

  State state() const { return m_state; }

  private:
  enum class Power : uint8_t { UNKNOWN, ON, OFF };

  struct Output {
    Power power = Power::UNKNOWN;
    uint8_t preset = PRESET_KEEP; // PRESET_KEEP: unknown
    uint8_t brightness = BRIGHTNESS_KEEP; // BRIGHTNESS_KEEP: unknown
  };

  void update_conditions(const Inputs& inputs, uint32_t now_ms);
  State candidate(uint32_t now_ms) const;
  Look target_look(const Inputs& inputs) const;
  size_t emit(const Look& look, wled_wizmote_cmd* out, size_t cap);
  bool enabled(State s) const { return m_config.states[static_cast<size_t>(s)].enabled; }

  Config m_config;
  State m_state = State::NONE;
  uint32_t m_state_since_ms = 0;
  bool m_paused = false;
  Output m_output;

  // condition latches, updated every tick whether the state is enabled or not
  bool m_started = false;
  bool m_fault = false;
  uint32_t m_fault_seen_ms = 0;
  bool m_link_lost = false;
  bool m_hot = false;
  bool m_regen = false;
  bool m_regen_pending = false;
  uint32_t m_regen_since_ms = 0;
  bool m_fast = false;
  bool m_riding = false;
  uint32_t m_still_since_ms = 0;
};

} // namespace automations
