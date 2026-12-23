// Lights and switch logic on the PCF8575 port word (docs/hardware.md, Vehicle IO expander).

#include <cstdint>
#include <initializer_list>

#include <unity.h>

#include "logic/vehicle/vehicle_logic.h"

using namespace vehicle;

namespace {

const PinMap MAP {};

// Port word with every pin high (switches off, active-low) and the given switches pulled low.
uint16_t port(std::initializer_list<uint8_t> pressed)
{
  uint16_t w = 0xFFFF;
  for (uint8_t pin : pressed)
    w = static_cast<uint16_t>(w & ~(1u << pin));
  return w;
}

}

void setUp() { }
void tearDown() { }

void test_decode_active_low_inputs()
{
  Inputs in = decodeInputs(port({ MAP.lightsSwitch, MAP.turnRightSwitch }), MAP);
  TEST_ASSERT_TRUE(in.lights);
  TEST_ASSERT_TRUE(in.turnRight);
  TEST_ASSERT_FALSE(in.turnLeft);
  TEST_ASSERT_FALSE(in.profileUp);

  PinMap high = MAP;
  high.inputsActiveLow = false;
  in = decodeInputs(static_cast<uint16_t>(1u << MAP.turnLeftSwitch), high);
  TEST_ASSERT_TRUE(in.turnLeft);
  TEST_ASSERT_FALSE(in.lights);
}

void test_encode_keeps_inputs_high_and_sets_outputs()
{
  Outputs out;
  out.headlight = true;
  uint16_t w = encodeOutputs(out, MAP);
  TEST_ASSERT_EQUAL_HEX16(MAP.inputMask(), w & MAP.inputMask()); // inputs readable
  TEST_ASSERT_TRUE(w & (1u << MAP.headlight));
  TEST_ASSERT_FALSE(w & (1u << MAP.taillight));

  PinMap low = MAP;
  low.outputsActiveHigh = false;
  w = encodeOutputs(out, low);
  TEST_ASSERT_FALSE(w & (1u << MAP.headlight));
  TEST_ASSERT_TRUE(w & (1u << MAP.taillight));
}

void test_pin_masks_do_not_overlap()
{
  TEST_ASSERT_EQUAL_HEX16(0, MAP.inputMask() & MAP.outputMask());
}

void test_first_read_takes_switches_without_debounce()
{
  Lights l;
  Events e = l.update(port({ MAP.lightsSwitch }), false, 1000);
  TEST_ASSERT_TRUE(l.lightsOn());
  TEST_ASSERT_TRUE(e.lightsChanged);
  TEST_ASSERT_TRUE(l.outputs().headlight);
  TEST_ASSERT_TRUE(l.outputs().taillight);
}

void test_lights_switch_is_debounced()
{
  Lights l;
  l.update(port({}), false, 0);
  Events e = l.update(port({ MAP.lightsSwitch }), false, 10);
  TEST_ASSERT_FALSE(l.lightsOn());
  e = l.update(port({}), false, 15); // bounce back
  e = l.update(port({ MAP.lightsSwitch }), false, 20);
  e = l.update(port({ MAP.lightsSwitch }), false, 45); // 25 ms stable: not yet
  TEST_ASSERT_FALSE(l.lightsOn());
  e = l.update(port({ MAP.lightsSwitch }), false, 50); // 30 ms stable
  TEST_ASSERT_TRUE(l.lightsOn());
  TEST_ASSERT_TRUE(e.lightsChanged);

  e = l.update(port({}), false, 60);
  e = l.update(port({}), false, 90);
  TEST_ASSERT_FALSE(l.lightsOn()); // switching off works: the old code inverted it
  TEST_ASSERT_TRUE(e.lightsChanged);
  TEST_ASSERT_FALSE(l.outputs().headlight);
}

void test_turn_signal_blinks_and_stops_when_released()
{
  Config cfg;
  cfg.debounceMs = 0;
  cfg.blinkPeriodMs = 1000;
  Lights l(MAP, cfg);
  l.update(port({}), false, 0);

  Events e = l.update(port({ MAP.turnLeftSwitch }), false, 100);
  TEST_ASSERT_TRUE(e.turnSignalChanged);
  TEST_ASSERT_EQUAL(TurnSignal::LEFT, l.turnSignal());
  TEST_ASSERT_TRUE(l.outputs().turnLeft); // starts on
  TEST_ASSERT_FALSE(l.outputs().turnRight);

  l.update(port({ MAP.turnLeftSwitch }), false, 599);
  TEST_ASSERT_TRUE(l.outputs().turnLeft);
  l.update(port({ MAP.turnLeftSwitch }), false, 600);
  TEST_ASSERT_FALSE(l.outputs().turnLeft); // off half
  l.update(port({ MAP.turnLeftSwitch }), false, 1100);
  TEST_ASSERT_TRUE(l.outputs().turnLeft);

  e = l.update(port({}), false, 1200);
  TEST_ASSERT_TRUE(e.turnSignalChanged);
  TEST_ASSERT_EQUAL(TurnSignal::OFF, l.turnSignal());
  TEST_ASSERT_FALSE(l.outputs().turnLeft); // released switch turns it off (the old code never did)
}

void test_both_turn_switches_mean_hazard()
{
  Config cfg;
  cfg.debounceMs = 0;
  Lights l(MAP, cfg);
  l.update(port({ MAP.turnLeftSwitch, MAP.turnRightSwitch }), false, 0);
  TEST_ASSERT_EQUAL(TurnSignal::HAZARD, l.turnSignal());
  TEST_ASSERT_TRUE(l.outputs().turnLeft);
  TEST_ASSERT_TRUE(l.outputs().turnRight);
}

void test_switching_sides_restarts_blink_on()
{
  Config cfg;
  cfg.debounceMs = 0;
  cfg.blinkPeriodMs = 1000;
  Lights l(MAP, cfg);
  l.update(port({ MAP.turnLeftSwitch }), false, 0);
  l.update(port({ MAP.turnLeftSwitch }), false, 700); // left in its off half
  l.update(port({ MAP.turnRightSwitch }), false, 710);
  TEST_ASSERT_EQUAL(TurnSignal::RIGHT, l.turnSignal());
  TEST_ASSERT_TRUE(l.outputs().turnRight);
  TEST_ASSERT_FALSE(l.outputs().turnLeft);
}

void test_profile_buttons_fire_once_per_press()
{
  Config cfg;
  cfg.debounceMs = 0;
  Lights l(MAP, cfg);
  l.update(port({ MAP.profileUpButton }), false, 0); // held at boot: no event
  Events e = l.update(port({ MAP.profileUpButton }), false, 10);
  TEST_ASSERT_FALSE(e.profileUp);
  e = l.update(port({}), false, 20);
  e = l.update(port({ MAP.profileUpButton }), false, 30);
  TEST_ASSERT_TRUE(e.profileUp);
  e = l.update(port({ MAP.profileUpButton }), false, 40);
  TEST_ASSERT_FALSE(e.profileUp);
  e = l.update(port({ MAP.profileDownButton }), false, 50);
  TEST_ASSERT_TRUE(e.profileDown);
}

void test_brake_light_follows_braking_flag()
{
  Lights l;
  Events e = l.update(port({}), true, 0);
  TEST_ASSERT_TRUE(l.outputs().brakeLight);
  e = l.update(port({}), false, 10);
  TEST_ASSERT_TRUE(e.brakeChanged);
  TEST_ASSERT_FALSE(l.outputs().brakeLight);
}

void test_brake_detector_hysteresis_and_link()
{
  BrakeDetector b(-3.0f, -1.0f);
  TEST_ASSERT_FALSE(b.update(-2.0f, true));
  TEST_ASSERT_TRUE(b.update(-3.5f, true));
  TEST_ASSERT_TRUE(b.update(-1.5f, true)); // still braking inside the band
  TEST_ASSERT_FALSE(b.update(-0.5f, true));
  TEST_ASSERT_TRUE(b.update(-10.0f, true));
  TEST_ASSERT_FALSE(b.update(-10.0f, false)); // link not ok: off
}

int main(int, char**)
{
  UNITY_BEGIN();
  RUN_TEST(test_decode_active_low_inputs);
  RUN_TEST(test_encode_keeps_inputs_high_and_sets_outputs);
  RUN_TEST(test_pin_masks_do_not_overlap);
  RUN_TEST(test_first_read_takes_switches_without_debounce);
  RUN_TEST(test_lights_switch_is_debounced);
  RUN_TEST(test_turn_signal_blinks_and_stops_when_released);
  RUN_TEST(test_both_turn_switches_mean_hazard);
  RUN_TEST(test_switching_sides_restarts_blink_on);
  RUN_TEST(test_profile_buttons_fire_once_per_press);
  RUN_TEST(test_brake_light_follows_braking_flag);
  RUN_TEST(test_brake_detector_hysteresis_and_link);
  return UNITY_END();
}
