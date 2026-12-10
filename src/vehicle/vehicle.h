#pragma once

// The vehicle's lights and handlebar switches on the PCF8575 (docs/hardware.md, Vehicle IO expander).
// Thin hardware glue around vehicle::Lights; main loop only.

#include <functional>

#include <PCF8575.h>
#include <Wire.h>

#include "vehicle_logic.h"

class Vehicle {
  public:
  using Listener = std::function<void(const vehicle::Lights& lights, const vehicle::Events& events)>;

  Vehicle(uint8_t address, TwoWire& wire, const vehicle::PinMap& map = vehicle::PinMap {});

  // Probes the expander and drives every light off. Returns whether it answered; update() keeps retrying.
  bool begin();

  // Reads the switches, runs the light logic and writes the lamps when they changed. Call at 50 to 100 Hz:
  // the switches are polled, not interrupt-driven, so debounce and blinking need a steady rate.
  void update(bool braking, uint32_t nowMs);

  // Called after an update in which a light, the turn signal, the brake light or a button changed.
  void onChange(Listener listener) { m_listener = std::move(listener); }

  bool present() const { return m_present; }
  const vehicle::Lights& lights() const { return m_lights; }

  private:
  bool probe();

  PCF8575 m_pcf;
  vehicle::Lights m_lights;
  Listener m_listener;
  bool m_present { false };
  bool m_wroteOnce { false };
  uint16_t m_lastWritten { 0xFFFF };
  uint32_t m_lastProbeMs { 0 };
};
