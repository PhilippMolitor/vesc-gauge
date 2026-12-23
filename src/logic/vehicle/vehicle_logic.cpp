#include "vehicle_logic.h"

namespace vehicle {

namespace {
  constexpr uint16_t bit(uint8_t pin) { return pin < 16 ? static_cast<uint16_t>(1u << pin) : 0; }

  bool readPin(uint16_t port, uint8_t pin, bool activeLow) noexcept
  {
    const bool high = (port & bit(pin)) != 0;
    return activeLow ? !high : high;
  }
}

uint16_t PinMap::outputMask() const noexcept
{
  return bit(headlight) | bit(taillight) | bit(brakeLight) | bit(turnLeft) | bit(turnRight);
}

uint16_t PinMap::inputMask() const noexcept
{
  return bit(lightsSwitch) | bit(turnLeftSwitch) | bit(turnRightSwitch) | bit(profileUpButton) | bit(profileDownButton);
}

Inputs decodeInputs(uint16_t port, const PinMap& map) noexcept
{
  Inputs in;
  in.lights = readPin(port, map.lightsSwitch, map.inputsActiveLow);
  in.turnLeft = readPin(port, map.turnLeftSwitch, map.inputsActiveLow);
  in.turnRight = readPin(port, map.turnRightSwitch, map.inputsActiveLow);
  in.profileUp = readPin(port, map.profileUpButton, map.inputsActiveLow);
  in.profileDown = readPin(port, map.profileDownButton, map.inputsActiveLow);
  return in;
}

uint16_t encodeOutputs(const Outputs& out, const PinMap& map) noexcept
{
  // Start all high: a PCF8575 pin reads as input only while it is written high.
  uint16_t word = 0xFFFF;
  auto set = [&](uint8_t pin, bool on) {
    const bool high = map.outputsActiveHigh ? on : !on;
    if (high)
      word = static_cast<uint16_t>(word | bit(pin));
    else
      word = static_cast<uint16_t>(word & ~bit(pin));
  };
  set(map.headlight, out.headlight);
  set(map.taillight, out.taillight);
  set(map.brakeLight, out.brakeLight);
  set(map.turnLeft, out.turnLeft);
  set(map.turnRight, out.turnRight);
  return word;
}

Events Lights::update(uint16_t port, bool braking, uint32_t nowMs) noexcept
{
  Events ev;
  const Inputs raw = decodeInputs(port, m_map);
  const Inputs before = m_stable;
  const TurnSignal turnBefore = m_turn;
  const bool brakeBefore = m_braking;

  if (!m_started) {
    // First read: take the switches as they are, no debounce, no button edges.
    m_started = true;
    // A button held at boot counts as held, so releasing and pressing it again is its first press.
    m_stable = raw;
    m_candidate = raw;
    m_candidateSinceMs = nowMs;
  } else {
    if (raw != m_candidate) {
      m_candidate = raw;
      m_candidateSinceMs = nowMs;
    }
    if (m_candidate != m_stable && static_cast<uint32_t>(nowMs - m_candidateSinceMs) >= m_config.debounceMs) {
      ev.profileUp = m_candidate.profileUp && !m_stable.profileUp;
      ev.profileDown = m_candidate.profileDown && !m_stable.profileDown;
      m_stable = m_candidate;
    }
  }

  // Both turn switches on at once (or a hazard switch wired to both): hazard lights.
  TurnSignal turn = TurnSignal::OFF;
  if (m_stable.turnLeft && m_stable.turnRight)
    turn = TurnSignal::HAZARD;
  else if (m_stable.turnLeft)
    turn = TurnSignal::LEFT;
  else if (m_stable.turnRight)
    turn = TurnSignal::RIGHT;
  if (turn != m_turn) {
    m_turn = turn;
    m_turnSinceMs = nowMs; // blink starts with the lamp on
  }

  m_braking = braking;

  const uint32_t half = m_config.blinkPeriodMs / 2 > 0 ? m_config.blinkPeriodMs / 2 : 1;
  const bool blinkOn = m_turn != TurnSignal::OFF && (static_cast<uint32_t>(nowMs - m_turnSinceMs) / half) % 2 == 0;

  m_out.headlight = m_stable.lights;
  m_out.taillight = m_stable.lights;
  m_out.brakeLight = m_braking;
  m_out.turnLeft = blinkOn && (m_turn == TurnSignal::LEFT || m_turn == TurnSignal::HAZARD);
  m_out.turnRight = blinkOn && (m_turn == TurnSignal::RIGHT || m_turn == TurnSignal::HAZARD);

  ev.lightsChanged = m_stable.lights != before.lights;
  ev.turnSignalChanged = m_turn != turnBefore;
  ev.brakeChanged = m_braking != brakeBefore;
  return ev;
}

bool BrakeDetector::update(float motorCurrentA, bool linkOk) noexcept
{
  if (!linkOk) {
    m_braking = false; // no data: do not leave the brake light on
    return m_braking;
  }
  if (!m_braking && motorCurrentA <= m_on)
    m_braking = true;
  else if (m_braking && motorCurrentA >= m_off)
    m_braking = false;
  return m_braking;
}

}
