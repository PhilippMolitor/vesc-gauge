#pragma once

// The vehicle's lights and handlebar switches on the PCF8575 (docs/hardware.md, Vehicle IO expander).
// Thin hardware glue around vehicle::Lights; main loop only.
// The expander is optional (docs/architecture.md, Optional parts): without it update() returns at once.

#include <functional>

#include <PCF8575.h>
#include <Wire.h>

#include "logic/utils/module_presence.h"
#include "logic/vehicle/vehicle_logic.h"

class Vehicle {
  public:
  using Listener = std::function<void(const vehicle::Lights& lights, const vehicle::Events& events)>;

  // Look for the expander on every PCF8575 address except 0x20, which the board's own TCA9554 holds.
  static constexpr uint8_t AUTO_ADDRESS = 0;

  explicit Vehicle(TwoWire& wire, uint8_t address = AUTO_ADDRESS, const vehicle::PinMap& map = vehicle::PinMap {});

  // Looks for the expander once and drives every light off when it answers.
  void begin(uint32_t nowMs);

  // Reads the switches, runs the light logic and writes the lamps when they changed. Call at 50 to 100 Hz:
  // the switches are polled, not interrupt-driven, so debounce and blinking need a steady rate.
  // Without an expander this only looks for one again, with a back-off from 5 s to 60 s.
  void update(bool braking, uint32_t nowMs);

  // Called after an update in which a light, the turn signal, the brake light or a button changed.
  void onChange(Listener listener) { m_listener = std::move(listener); }

  bool present() const { return m_presence.present(); }
  uint8_t address() const { return m_address; }
  const vehicle::Lights& lights() const { return m_lights; }

  private:
  void probe(uint32_t nowMs);
  bool tryAddress(uint8_t address);

  PCF8575 m_pcf;
  uint8_t m_configured;
  uint8_t m_address { 0 };
  vehicle::Lights m_lights;
  module::Presence m_presence;
  Listener m_listener;
  bool m_wroteOnce { false };
  bool m_reportedAbsent { false };
  uint16_t m_lastWritten { 0xFFFF };
};
