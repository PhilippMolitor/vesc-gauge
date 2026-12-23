#include <cmath>
#include <vector>

#include <unity.h>

#include "logic/automations/automations.h"

using namespace automations;

void setUp() { }
void tearDown() { }

namespace {

// Drives an engine on a fake clock at 4 Hz, the rate the firmware uses.
struct Rig {
  Engine engine;
  Inputs in;
  uint32_t now = 0;
  std::vector<uint8_t> sent;

  Rig()
  {
    in.link = Link::OK;
    in.temp_motor_c = 30;
    in.temp_fet_c = 30;
  }

  std::vector<uint8_t> tick()
  {
    wled_wizmote_cmd out[MAX_COMMANDS];
    size_t n = engine.update(in, now, out, MAX_COMMANDS);
    std::vector<uint8_t> cmds(out, out + n);
    sent.insert(sent.end(), cmds.begin(), cmds.end());
    now += 250;
    return cmds;
  }

  void run_ms(uint32_t ms)
  {
    for (uint32_t i = 0; i < ms / 250; i++)
      tick();
  }
};

void assert_cmds(std::vector<uint8_t> expected, std::vector<uint8_t> actual)
{
  TEST_ASSERT_EQUAL_MESSAGE(expected.size(), actual.size(), "command count");
  if (!expected.empty())
    TEST_ASSERT_EQUAL_UINT8_ARRAY(expected.data(), actual.data(), expected.size());
}

void assert_state(State expected, State actual)
{
  TEST_ASSERT_EQUAL_STRING(state_name(expected), state_name(actual));
}

} // namespace

static void test_boot_waits_for_idle_delay_then_sends_full_look()
{
  Rig r;
  r.run_ms(5000);
  assert_state(State::NONE, r.engine.state());
  TEST_ASSERT_TRUE(r.sent.empty());
  // 5 s after boot: idle, power on, preset 1, brightness 3
  assert_cmds({ POWER_ON, PRESET_1, BRIGHTNESS_3 }, r.tick());
  assert_state(State::IDLE, r.engine.state());
  assert_cmds({}, r.tick());
}

static void test_riding_and_fast_with_hysteresis()
{
  Rig r;
  r.in.speed_kmh = 10;
  assert_cmds({ POWER_ON, PRESET_2, BRIGHTNESS_6 }, r.tick());
  assert_state(State::RIDING, r.engine.state());

  r.in.speed_kmh = 40;
  assert_cmds({ PRESET_3, BRIGHTNESS_10 }, r.tick());
  assert_state(State::FAST, r.engine.state());

  r.run_ms(2000);
  r.in.speed_kmh = 38; // within 3 km/h of the threshold: stays fast
  r.tick();
  assert_state(State::FAST, r.engine.state());
  r.in.speed_kmh = 36.9f;
  assert_cmds({ PRESET_2, BRIGHTNESS_6 }, r.tick());
  assert_state(State::RIDING, r.engine.state());
}

static void test_negative_speed_counts_as_moving()
{
  Rig r;
  r.in.speed_kmh = -15;
  r.tick();
  assert_state(State::RIDING, r.engine.state());
}

static void test_min_hold_blocks_lower_priority_only()
{
  Rig r;
  r.in.speed_kmh = 45;
  r.tick();
  assert_state(State::FAST, r.engine.state());
  r.in.speed_kmh = 10; // lower priority: must wait 1 s
  r.tick();
  assert_state(State::FAST, r.engine.state());
  r.run_ms(1000);
  assert_state(State::RIDING, r.engine.state());

  r.in.speed_kmh = 45; // higher priority: at once
  r.tick();
  assert_state(State::FAST, r.engine.state());
}

static void test_idle_after_delay_when_stopping()
{
  Rig r;
  r.in.speed_kmh = 10;
  r.run_ms(2000);
  r.in.speed_kmh = 2.5f; // between leave and enter: still riding
  r.tick();
  assert_state(State::RIDING, r.engine.state());
  r.in.speed_kmh = 0;
  r.run_ms(4750);
  assert_state(State::RIDING, r.engine.state());
  r.run_ms(500);
  assert_state(State::IDLE, r.engine.state());
}

static void test_regen_needs_300ms_and_leaves_at_half()
{
  Rig r;
  r.in.speed_kmh = 20;
  r.tick();
  r.run_ms(1000);
  r.in.battery_power_w = -300;
  r.tick(); // t = 0
  assert_state(State::RIDING, r.engine.state());
  r.tick(); // 250 ms
  assert_state(State::RIDING, r.engine.state());
  assert_cmds({ PRESET_4, BRIGHTNESS_8 }, r.tick()); // 500 ms
  assert_state(State::REGENERATING, r.engine.state());

  r.run_ms(1000);
  r.in.battery_power_w = -200; // still below half the threshold
  r.tick();
  assert_state(State::REGENERATING, r.engine.state());
  r.in.battery_power_w = -100;
  r.tick();
  assert_state(State::RIDING, r.engine.state());
}

static void test_short_regen_spike_is_ignored()
{
  Rig r;
  r.in.speed_kmh = 20;
  r.tick();
  r.in.battery_power_w = -1000;
  r.tick();
  r.in.battery_power_w = 100;
  r.tick();
  r.in.battery_power_w = -1000;
  r.tick();
  r.in.battery_power_w = 100;
  r.tick();
  assert_state(State::RIDING, r.engine.state());
}

static void test_hot_from_either_sensor_with_hysteresis()
{
  Rig r;
  r.in.speed_kmh = 20;
  r.tick();
  r.in.temp_fet_c = 70;
  assert_cmds({ PRESET_5, BRIGHTNESS_10 }, r.tick());
  assert_state(State::OVERHEATED, r.engine.state());
  r.run_ms(2000);
  r.in.temp_fet_c = 66; // not 5 below yet
  r.tick();
  assert_state(State::OVERHEATED, r.engine.state());
  r.in.temp_fet_c = 64;
  r.tick();
  assert_state(State::RIDING, r.engine.state());

  r.in.temp_motor_c = 80;
  r.tick();
  assert_state(State::OVERHEATED, r.engine.state());
}

static void test_link_lost_keeps_preset_and_dims()
{
  Rig r;
  r.in.speed_kmh = 20;
  r.tick();
  r.in.link = Link::STALE;
  r.tick();
  assert_state(State::RIDING, r.engine.state());
  r.in.link = Link::LOST;
  assert_cmds({ BRIGHTNESS_2 }, r.tick());
  assert_state(State::LINK_LOST, r.engine.state());
}

static void test_fault_holds_two_seconds_after_clearing()
{
  Rig r;
  r.in.speed_kmh = 20;
  r.tick();
  r.in.fault_code = 3;
  assert_cmds({ PRESET_6, BRIGHTNESS_10 }, r.tick());
  r.in.fault_code = 0;
  r.run_ms(1750);
  assert_state(State::FAULT, r.engine.state());
  r.run_ms(500);
  assert_state(State::RIDING, r.engine.state());
}

static void test_disabled_state_is_skipped()
{
  Rig r;
  Config c;
  c.states[static_cast<size_t>(State::FAST)].enabled = false;
  r.engine.configure(c);
  r.in.speed_kmh = 60;
  r.tick();
  assert_state(State::RIDING, r.engine.state());
}

static void test_disabling_current_state_leaves_it_at_once()
{
  Rig r;
  r.in.speed_kmh = 60;
  r.tick();
  assert_state(State::FAST, r.engine.state());
  Config c;
  c.states[static_cast<size_t>(State::FAST)].enabled = false;
  r.engine.configure(c);
  r.tick();
  assert_state(State::RIDING, r.engine.state());
}

static void test_brightness_off_sends_only_power_off()
{
  Rig r;
  Config c;
  c.states[static_cast<size_t>(State::IDLE)].look = { 1, BRIGHTNESS_OFF };
  c.idle_delay_ms = 1000;
  r.engine.configure(c);
  r.in.speed_kmh = 10;
  r.tick();
  r.in.speed_kmh = 0;
  r.run_ms(750);
  assert_cmds({ POWER_OFF }, r.tick());
  assert_state(State::IDLE, r.engine.state());
  assert_cmds({}, r.tick());
  r.in.speed_kmh = 10; // back on: WLED restores the preset and brightness it had
  assert_cmds({ POWER_ON }, r.tick());
}

static void test_keep_sends_nothing_for_that_part()
{
  Rig r;
  Config c;
  c.states[static_cast<size_t>(State::RIDING)].look = { PRESET_KEEP, BRIGHTNESS_KEEP };
  r.engine.configure(c);
  r.in.speed_kmh = 10;
  assert_cmds({ POWER_ON }, r.tick());
}

static void test_automations_off_sends_nothing_and_resends_on_return()
{
  Rig r;
  Config c;
  c.enabled = false;
  r.engine.configure(c);
  r.in.speed_kmh = 10;
  r.run_ms(2000);
  TEST_ASSERT_TRUE(r.sent.empty());
  c.enabled = true;
  r.engine.configure(c);
  assert_cmds({ POWER_ON, PRESET_2, BRIGHTNESS_6 }, r.tick());
}

static void test_manual_pause_until_state_change()
{
  Rig r;
  r.in.speed_kmh = 10;
  r.tick();
  r.engine.pause_until_state_change();
  r.run_ms(2000);
  TEST_ASSERT_TRUE(r.engine.paused());
  assert_cmds({}, r.tick());
  r.in.speed_kmh = 45;
  // full look again: WLED may show anything after manual use
  assert_cmds({ POWER_ON, PRESET_3, BRIGHTNESS_10 }, r.tick());
  TEST_ASSERT_FALSE(r.engine.paused());
}

static void test_test_look_sends_full_look_and_pauses()
{
  Rig r;
  r.in.speed_kmh = 10;
  r.tick();
  wled_wizmote_cmd out[MAX_COMMANDS];
  size_t n = r.engine.test_look(State::OVERHEATED, out, MAX_COMMANDS);
  assert_cmds({ POWER_ON, PRESET_5, BRIGHTNESS_10 }, std::vector<uint8_t>(out, out + n));
  TEST_ASSERT_TRUE(r.engine.paused());
  TEST_ASSERT_EQUAL(0, r.engine.test_look(State::NONE, out, MAX_COMMANDS));
}

static void test_speed_brightness_scales_with_hysteresis()
{
  Rig r;
  Config c;
  c.speed_brightness = true; // riding level 6 at 3 km/h up to 10 at 40 km/h
  r.engine.configure(c);
  r.in.speed_kmh = 3;
  assert_cmds({ POWER_ON, PRESET_2, BRIGHTNESS_6 }, r.tick());
  r.in.speed_kmh = 21.5f; // exactly level 8
  assert_cmds({ BRIGHTNESS_8 }, r.tick());
  r.in.speed_kmh = 23.5f; // 8.2: close to 8, no command
  assert_cmds({}, r.tick());
  r.in.speed_kmh = 21.0f; // 7.9: still 8
  assert_cmds({}, r.tick());
  r.in.speed_kmh = 35.0f; // 9.46: far enough from 8
  assert_cmds({ BRIGHTNESS_9 }, r.tick());
  r.in.speed_kmh = 80.0f;
  assert_cmds({ PRESET_3, BRIGHTNESS_10 }, r.tick()); // fast now: its own look
  assert_state(State::FAST, r.engine.state());
}

static void test_garbage_inputs_do_not_break()
{
  Rig r;
  r.in.speed_kmh = NAN;
  r.in.battery_power_w = INFINITY;
  r.in.temp_motor_c = NAN;
  r.run_ms(6000);
  assert_state(State::IDLE, r.engine.state());

  Config c;
  c.fast_kmh = NAN;
  c.regen_w = -5;
  c.states[0].look = { 99, 99 };
  r.engine.configure(c);
  TEST_ASSERT_EQUAL(PRESET_KEEP, r.engine.config().states[0].look.preset);
  TEST_ASSERT_EQUAL(BRIGHTNESS_KEEP, r.engine.config().states[0].look.brightness);
  TEST_ASSERT_TRUE(r.engine.config().fast_kmh >= 6.0f);
  r.run_ms(1000);

  wled_wizmote_cmd out[1];
  r.in.speed_kmh = 60;
  TEST_ASSERT_TRUE(r.engine.update(r.in, r.now, out, 1) <= 1);
  TEST_ASSERT_EQUAL(0, r.engine.update(r.in, r.now, nullptr, 0));
}

static void test_clock_wraparound()
{
  Rig r;
  r.now = 0xFFFFFFFFu - 1000;
  r.in.speed_kmh = 10;
  r.tick();
  r.in.speed_kmh = 0;
  r.run_ms(6000); // crosses the wrap
  assert_state(State::IDLE, r.engine.state());
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_boot_waits_for_idle_delay_then_sends_full_look);
  RUN_TEST(test_riding_and_fast_with_hysteresis);
  RUN_TEST(test_negative_speed_counts_as_moving);
  RUN_TEST(test_min_hold_blocks_lower_priority_only);
  RUN_TEST(test_idle_after_delay_when_stopping);
  RUN_TEST(test_regen_needs_300ms_and_leaves_at_half);
  RUN_TEST(test_short_regen_spike_is_ignored);
  RUN_TEST(test_hot_from_either_sensor_with_hysteresis);
  RUN_TEST(test_link_lost_keeps_preset_and_dims);
  RUN_TEST(test_fault_holds_two_seconds_after_clearing);
  RUN_TEST(test_disabled_state_is_skipped);
  RUN_TEST(test_disabling_current_state_leaves_it_at_once);
  RUN_TEST(test_brightness_off_sends_only_power_off);
  RUN_TEST(test_keep_sends_nothing_for_that_part);
  RUN_TEST(test_automations_off_sends_nothing_and_resends_on_return);
  RUN_TEST(test_manual_pause_until_state_change);
  RUN_TEST(test_test_look_sends_full_look_and_pauses);
  RUN_TEST(test_speed_brightness_scales_with_hysteresis);
  RUN_TEST(test_garbage_inputs_do_not_break);
  RUN_TEST(test_clock_wraparound);
  return UNITY_END();
}
