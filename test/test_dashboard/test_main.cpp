#include <cmath>
#include <limits>

#include <unity.h>

#include "dashboard.h"

using namespace dash;

void setUp() { }
void tearDown() { }

static Input riding()
{
  Input in;
  in.link = Link::OK;
  in.speedKmh = 48.4f;
  in.batteryPowerW = 2100;
  in.batteryPercent = 72.4f;
  in.voltage = 71.43f;
  in.tempMotorC = 58;
  in.tempFetC = 41;
  in.duty = 0.38f;
  return in;
}

void test_speed_is_rounded_in_every_unit()
{
  const auto v = compute(riding(), Scales {});
  TEST_ASSERT_EQUAL_FLOAT(48, v.speedKmh);
  TEST_ASSERT_EQUAL_FLOAT(13, v.speedMs);
  TEST_ASSERT_EQUAL_FLOAT(30, v.speedMph);
  TEST_ASSERT_EQUAL(1, v.moving);
}

void test_speed_percent_follows_the_speed_scale()
{
  Scales s;
  s.speedKmh = 120;
  auto in = riding();
  in.speedKmh = 60;
  TEST_ASSERT_EQUAL(50, compute(in, s).speedPercent);
  in.speedKmh = 200;
  TEST_ASSERT_EQUAL(100, compute(in, s).speedPercent);
  s.speedKmh = 0;
  TEST_ASSERT_EQUAL(0, compute(in, s).speedPercent);
}

void test_rolling_backwards_shows_positive_speed()
{
  auto in = riding();
  in.speedKmh = -12;
  TEST_ASSERT_EQUAL_FLOAT(12, compute(in, Scales {}).speedKmh);
}

void test_standing_still_is_not_moving()
{
  auto in = riding();
  in.speedKmh = MOVING_KMH;
  TEST_ASSERT_EQUAL(0, compute(in, Scales {}).moving);
}

void test_power_bands_follow_the_power_scale()
{
  Scales s;
  s.powerW = 10000;
  auto in = riding();

  in.batteryPowerW = 3900;
  auto v = compute(in, s);
  TEST_ASSERT_EQUAL(39, v.powerPercent);
  TEST_ASSERT_EQUAL(0, v.powerState);
  TEST_ASSERT_EQUAL(0, v.regenPercent);

  in.batteryPowerW = 4000;
  TEST_ASSERT_EQUAL(1, compute(in, s).powerState);

  in.batteryPowerW = 7500;
  TEST_ASSERT_EQUAL(2, compute(in, s).powerState);

  in.batteryPowerW = 25000;
  v = compute(in, s);
  TEST_ASSERT_EQUAL(100, v.powerPercent);
  TEST_ASSERT_EQUAL(2, v.powerState);
  TEST_ASSERT_EQUAL_FLOAT(25.0f, v.powerKw);
}

void test_regen_fills_the_regen_arc_and_empties_the_power_arc()
{
  Scales s;
  s.regenW = 2000;
  auto in = riding();
  in.batteryPowerW = -1500;
  const auto v = compute(in, s);
  TEST_ASSERT_EQUAL(-1, v.powerState);
  TEST_ASSERT_EQUAL(75, v.regenPercent);
  TEST_ASSERT_EQUAL(0, v.powerPercent);
  TEST_ASSERT_EQUAL(-1500, v.powerW);
  TEST_ASSERT_EQUAL_FLOAT(-1.5f, v.powerKw);
}

void test_zero_scale_does_not_divide_by_zero()
{
  Scales s;
  s.powerW = 0;
  s.motorMaxC = 0;
  const auto v = compute(riding(), s);
  TEST_ASSERT_EQUAL(0, v.powerPercent);
  TEST_ASSERT_EQUAL(0, v.tempMotorPercent);
}

void test_temperature_states_and_percent()
{
  Scales s; // motor warn 80, max 100
  auto in = riding();

  in.tempMotorC = 79.9f;
  TEST_ASSERT_EQUAL(0, compute(in, s).tempMotorState);
  in.tempMotorC = 80;
  TEST_ASSERT_EQUAL(1, compute(in, s).tempMotorState);
  in.tempMotorC = 100;
  TEST_ASSERT_EQUAL(2, compute(in, s).tempMotorState);
  in.tempMotorC = 130;
  auto v = compute(in, s);
  TEST_ASSERT_EQUAL(100, v.tempMotorPercent);
  TEST_ASSERT_EQUAL(130, v.tempMotor);

  in.tempFetC = 42.5f; // fet max 85
  v = compute(in, s);
  TEST_ASSERT_EQUAL(50, v.tempFetPercent);
  TEST_ASSERT_EQUAL(0, v.tempFetState);
}

void test_duty_uses_magnitude_and_bands()
{
  auto in = riding();
  in.duty = -0.86f;
  auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(86, v.dutyPercent);
  TEST_ASSERT_EQUAL(1, v.dutyState);
  in.duty = 0.97f;
  TEST_ASSERT_EQUAL(2, compute(in, Scales {}).dutyState);
  in.duty = 3.0f;
  TEST_ASSERT_EQUAL(100, compute(in, Scales {}).dutyPercent);
}

void test_battery_bands_and_voltage()
{
  auto in = riding();
  auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(72, v.socPercent);
  TEST_ASSERT_EQUAL(2, v.socState);
  TEST_ASSERT_EQUAL_FLOAT(71.4f, v.batVoltage);
  in.batteryPercent = 19;
  TEST_ASSERT_EQUAL(0, compute(in, Scales {}).socState);
  in.batteryPercent = 20;
  TEST_ASSERT_EQUAL(1, compute(in, Scales {}).socState);
  in.batteryPercent = 140;
  TEST_ASSERT_EQUAL(100, compute(in, Scales {}).socPercent);
}

void test_energy_per_km_is_net_and_hidden_for_short_trips()
{
  auto in = riding();
  in.tripWh = 330;
  in.tripWhRegen = 30;
  in.tripKm = 0.05f;
  TEST_ASSERT_EQUAL_FLOAT(0, compute(in, Scales {}).tripWhKm);
  in.tripKm = 12;
  const auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL_FLOAT(25.0f, v.tripWhKm);
  TEST_ASSERT_EQUAL_FLOAT(330, v.tripWh);
  TEST_ASSERT_EQUAL_FLOAT(30, v.tripWhRegen);
  TEST_ASSERT_EQUAL_FLOAT(12, v.tripKm);
}

void test_non_finite_input_is_treated_as_zero()
{
  const float nan = std::numeric_limits<float>::quiet_NaN();
  const float inf = std::numeric_limits<float>::infinity();
  Input in;
  in.speedKmh = nan;
  in.batteryPowerW = inf;
  in.batteryPercent = nan;
  in.voltage = -inf;
  in.tempMotorC = nan;
  in.duty = nan;
  in.tripKm = inf;
  in.tripWh = nan;
  const auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL_FLOAT(0, v.speedKmh);
  TEST_ASSERT_EQUAL(0, v.powerW);
  TEST_ASSERT_EQUAL(0, v.powerPercent);
  TEST_ASSERT_EQUAL(0, v.socPercent);
  TEST_ASSERT_EQUAL_FLOAT(0, v.batVoltage);
  TEST_ASSERT_EQUAL(0, v.tempMotor);
  TEST_ASSERT_EQUAL(0, v.dutyPercent);
  TEST_ASSERT_EQUAL_FLOAT(0, v.tripWhKm);
  TEST_ASSERT_FALSE(std::isnan(v.tripKm));
}

void test_huge_power_saturates_instead_of_overflowing()
{
  auto in = riding();
  in.batteryPowerW = 1e30f;
  TEST_ASSERT_EQUAL(2000000000, compute(in, Scales {}).powerW);
}

void test_link_and_fault_pass_through()
{
  auto in = riding();
  in.link = Link::LOST;
  in.fault = 7;
  auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(3, v.link);
  TEST_ASSERT_EQUAL(7, v.fault);
  in.fault = -3;
  TEST_ASSERT_EQUAL(0, compute(in, Scales {}).fault);
}

void test_page_for_scroll()
{
  TEST_ASSERT_EQUAL(0, pageForScroll(0, 480, 4));
  TEST_ASSERT_EQUAL(1, pageForScroll(480, 480, 4));
  TEST_ASSERT_EQUAL(1, pageForScroll(700, 480, 4));
  TEST_ASSERT_EQUAL(2, pageForScroll(721, 480, 4));
  TEST_ASSERT_EQUAL(3, pageForScroll(5000, 480, 4));
  TEST_ASSERT_EQUAL(0, pageForScroll(-300, 480, 4));
  TEST_ASSERT_EQUAL(3, pageForScroll(INT32_MAX, 480, 4));
  TEST_ASSERT_EQUAL(0, pageForScroll(INT32_MIN, 480, 4));
  TEST_ASSERT_EQUAL(0, pageForScroll(480, 0, 4));
  TEST_ASSERT_EQUAL(0, pageForScroll(480, 480, 0));
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_speed_is_rounded_in_every_unit);
  RUN_TEST(test_speed_percent_follows_the_speed_scale);
  RUN_TEST(test_rolling_backwards_shows_positive_speed);
  RUN_TEST(test_standing_still_is_not_moving);
  RUN_TEST(test_power_bands_follow_the_power_scale);
  RUN_TEST(test_regen_fills_the_regen_arc_and_empties_the_power_arc);
  RUN_TEST(test_zero_scale_does_not_divide_by_zero);
  RUN_TEST(test_temperature_states_and_percent);
  RUN_TEST(test_duty_uses_magnitude_and_bands);
  RUN_TEST(test_battery_bands_and_voltage);
  RUN_TEST(test_energy_per_km_is_net_and_hidden_for_short_trips);
  RUN_TEST(test_non_finite_input_is_treated_as_zero);
  RUN_TEST(test_huge_power_saturates_instead_of_overflowing);
  RUN_TEST(test_link_and_fault_pass_through);
  RUN_TEST(test_page_for_scroll);
  return UNITY_END();
}
