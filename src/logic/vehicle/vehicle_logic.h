#pragma once

// Lights and handlebar switches on the PCF8575, without the hardware (docs/hardware.md, Vehicle IO
// expander). Raw 16-bit port words in, the port word to write and light states out. Headless.

#include <cstdint>

namespace vehicle {

// Which expander pin does what, and which level means "on". One table, so rewiring is one edit.
struct PinMap {
  uint8_t headlight { 0 };
  uint8_t taillight { 1 };
  uint8_t brakeLight { 2 };
  uint8_t turnLeft { 3 };
  uint8_t turnRight { 4 };

  uint8_t lightsSwitch { 8 };
  uint8_t turnLeftSwitch { 9 };
  uint8_t turnRightSwitch { 10 };
  uint8_t profileUpButton { 11 };
  uint8_t profileDownButton { 12 };

  // Switches pull the pin to ground when on (the PCF8575's weak pull-up holds it high otherwise).
  bool inputsActiveLow { true };
  // A light is on when its pin is driven high.
  bool outputsActiveHigh { true };

  uint16_t outputMask() const noexcept;
  uint16_t inputMask() const noexcept;
};

enum class TurnSignal : uint8_t { OFF, LEFT, RIGHT, HAZARD };

struct Inputs {
  bool lights { false };
  bool turnLeft { false };
  bool turnRight { false };
  bool profileUp { false };
  bool profileDown { false };

  bool operator==(const Inputs& o) const noexcept
  {
    return lights == o.lights && turnLeft == o.turnLeft && turnRight == o.turnRight && profileUp == o.profileUp
        && profileDown == o.profileDown;
  }
  bool operator!=(const Inputs& o) const noexcept { return !(*this == o); }
};

struct Outputs {
  bool headlight { false };
  bool taillight { false };
  bool brakeLight { false };
  bool turnLeft { false }; // the lamp right now, blink phase included
  bool turnRight { false };

  bool operator==(const Outputs& o) const noexcept
  {
    return headlight == o.headlight && taillight == o.taillight && brakeLight == o.brakeLight && turnLeft == o.turnLeft
        && turnRight == o.turnRight;
  }
  bool operator!=(const Outputs& o) const noexcept { return !(*this == o); }
};

Inputs decodeInputs(uint16_t port, const PinMap& map) noexcept;
// The word to write: outputs at their levels, every other pin high so it can be read as an input.
uint16_t encodeOutputs(const Outputs& out, const PinMap& map) noexcept;

// What changed in one update, for the UI and the log.
struct Events {
  bool lightsChanged { false };
  bool turnSignalChanged { false };
  bool brakeChanged { false };
  bool profileUp { false }; // pressed (edge)
  bool profileDown { false };
};

struct Config {
  uint32_t debounceMs { 30 };
  uint32_t blinkPeriodMs { 750 }; // on half, off half; within the 60 to 120 per minute of road rules
};

class Lights {
  public:
  explicit Lights(const PinMap& map = PinMap {}, const Config& config = Config {}) noexcept
      : m_map(map)
      , m_config(config)
  {
  }

  // Feeds one port read. Inputs are debounced: a change counts once it was stable for debounceMs.
  Events update(uint16_t port, bool braking, uint32_t nowMs) noexcept;

  const Inputs& inputs() const noexcept { return m_stable; }
  const Outputs& outputs() const noexcept { return m_out; }
  TurnSignal turnSignal() const noexcept { return m_turn; }
  bool lightsOn() const noexcept { return m_stable.lights; }
  bool braking() const noexcept { return m_braking; }
  uint16_t portWord() const noexcept { return encodeOutputs(m_out, m_map); }
  const PinMap& map() const noexcept { return m_map; }

  private:
  PinMap m_map;
  Config m_config;
  bool m_started { false };
  Inputs m_stable {};
  Inputs m_candidate {};
  uint32_t m_candidateSinceMs { 0 };
  TurnSignal m_turn { TurnSignal::OFF };
  uint32_t m_turnSinceMs { 0 };
  bool m_braking { false };
  Outputs m_out {};
};

// Whether the vehicle is braking, from telemetry: motor current below -thresholdA (regen braking).
// Kept apart so the threshold and its hysteresis are tested.
class BrakeDetector {
  public:
  explicit BrakeDetector(float onBelowA = -3.0f, float offAboveA = -1.0f) noexcept
      : m_on(onBelowA)
      , m_off(offAboveA)
  {
  }
  bool update(float motorCurrentA, bool linkOk) noexcept;
  bool braking() const noexcept { return m_braking; }

  private:
  float m_on;
  float m_off;
  bool m_braking { false };
};

}
