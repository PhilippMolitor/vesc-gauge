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

void test_three_digit_speeds_are_flagged_per_unit()
{
  auto in = riding();
  in.speedKmh = 99.4f; // 99 km/h, 28 m/s, 62 mph
  auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(0, v.speedWideKmh);
  TEST_ASSERT_EQUAL(0, v.speedWideMs);
  TEST_ASSERT_EQUAL(0, v.speedWideMph);
  in.speedKmh = 99.6f; // rounds to 100
  TEST_ASSERT_EQUAL(1, compute(in, Scales {}).speedWideKmh);
  in.speedKmh = 165; // 165 km/h, 46 m/s, 103 mph
  v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(1, v.speedWideKmh);
  TEST_ASSERT_EQUAL(0, v.speedWideMs);
  TEST_ASSERT_EQUAL(1, v.speedWideMph);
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

  in.tempMotorC = 80; // full power up to the ramp start
  TEST_ASSERT_EQUAL(0, compute(in, s).tempMotorState);
  in.tempMotorC = 80.5f;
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

void test_stats_page_for_scroll()
{
  // BMS answers: BMS, live, session from the left
  TEST_ASSERT_EQUAL(STATS_BMS, statsPageForScroll(0, 480, true));
  TEST_ASSERT_EQUAL(STATS_LIVE, statsPageForScroll(480, 480, true));
  TEST_ASSERT_EQUAL(STATS_SESSION, statsPageForScroll(960, 480, true));
  TEST_ASSERT_EQUAL(STATS_SESSION, statsPageForScroll(5000, 480, true));
  // no BMS: live, session
  TEST_ASSERT_EQUAL(STATS_LIVE, statsPageForScroll(0, 480, false));
  TEST_ASSERT_EQUAL(STATS_SESSION, statsPageForScroll(480, 480, false));
  TEST_ASSERT_EQUAL(STATS_SESSION, statsPageForScroll(5000, 480, false));
  TEST_ASSERT_EQUAL(STATS_LIVE, statsPageForScroll(-300, 480, false));
  TEST_ASSERT_EQUAL(STATS_BMS, statsPageForScroll(0, 0, true));
}

void test_stats_position()
{
  TEST_ASSERT_EQUAL(0, statsPosition(STATS_BMS, true));
  TEST_ASSERT_EQUAL(1, statsPosition(STATS_LIVE, true));
  TEST_ASSERT_EQUAL(2, statsPosition(STATS_SESSION, true));
  // the BMS goes quiet: its page falls back to live, the others shift left
  TEST_ASSERT_EQUAL(0, statsPosition(STATS_BMS, false));
  TEST_ASSERT_EQUAL(0, statsPosition(STATS_LIVE, false));
  TEST_ASSERT_EQUAL(1, statsPosition(STATS_SESSION, false));
  TEST_ASSERT_EQUAL(0, statsPosition(99, false));
  TEST_ASSERT_EQUAL(1, statsPosition(-1, true));
}

void test_stats_position_and_scroll_agree()
{
  for (int bms = 0; bms < 2; bms++) {
    for (int id = STATS_LIVE; id <= STATS_SESSION; id++)
      TEST_ASSERT_EQUAL(id, statsPageForScroll(statsPosition(id, bms != 0) * 480, 480, bms != 0));
  }
  TEST_ASSERT_EQUAL(STATS_BMS, statsPageForScroll(statsPosition(STATS_BMS, true) * 480, 480, true));
}

void test_currents_are_rounded()
{
  auto in = riding();
  in.motorCurrentA = 120.6f;
  in.batteryCurrentA = -14.4f;
  const auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(121, v.motorA);
  TEST_ASSERT_EQUAL(-14, v.batteryA);
}

void test_session_counts_ride_time_only_while_moving()
{
  Session ses;
  auto in = riding();
  ses.update(in, 0);
  ses.update(in, 500);
  ses.update(in, 1000);
  in.speedKmh = 1; // standing
  ses.update(in, 2000);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, ses.stats().movingS);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 48.4f / 3600.0f, ses.stats().movingKm);
}

void test_session_caps_a_long_gap()
{
  Session ses;
  auto in = riding();
  ses.update(in, 0);
  ses.update(in, 60000); // the task stalled for a minute
  TEST_ASSERT_FLOAT_WITHIN(0.001f, SESSION_MAX_STEP_MS / 1000.0f, ses.stats().movingS);
}

void test_session_handles_clock_wraparound()
{
  Session ses;
  auto in = riding();
  ses.update(in, 0xFFFFFF00u);
  ses.update(in, 0x00000064u); // 356 ms later
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.356f, ses.stats().movingS);
}

void test_session_keeps_peaks()
{
  Session ses;
  auto in = riding();
  ses.update(in, 0);
  in.speedKmh = 92;
  in.batteryPowerW = 9800;
  in.tempMotorC = 88;
  in.voltage = 63.2f;
  ses.update(in, 50);
  in.speedKmh = 40;
  in.batteryPowerW = -1700;
  in.tempMotorC = 70;
  in.tempFetC = 55;
  in.voltage = 72;
  ses.update(in, 100);
  const auto& s = ses.stats();
  TEST_ASSERT_EQUAL_FLOAT(92, s.topKmh);
  TEST_ASSERT_EQUAL_FLOAT(9800, s.peakW);
  TEST_ASSERT_EQUAL_FLOAT(1700, s.peakRegenW);
  TEST_ASSERT_EQUAL_FLOAT(88, s.maxMotorC);
  TEST_ASSERT_EQUAL_FLOAT(55, s.maxFetC);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 63.2f, s.minVoltage);
}

void test_session_ignores_readings_without_a_healthy_link()
{
  Session ses;
  auto in = riding();
  in.link = Link::STALE;
  in.speedKmh = 150;
  in.voltage = 0;
  ses.update(in, 0);
  ses.update(in, 500);
  in.link = Link::OK;
  in.speedKmh = 20;
  in.voltage = 0; // a missing reading is not sag
  ses.update(in, 1000);
  const auto& s = ses.stats();
  TEST_ASSERT_EQUAL_FLOAT(20, s.topKmh);
  TEST_ASSERT_EQUAL_FLOAT(0, s.minVoltage);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.5f, s.movingS);
}

void test_session_ignores_non_finite_input()
{
  Session ses;
  auto in = riding();
  in.speedKmh = std::numeric_limits<float>::infinity();
  in.batteryPowerW = std::numeric_limits<float>::quiet_NaN();
  in.voltage = std::numeric_limits<float>::quiet_NaN();
  ses.update(in, 0);
  const auto& s = ses.stats();
  TEST_ASSERT_EQUAL_FLOAT(0, s.topKmh);
  TEST_ASSERT_EQUAL_FLOAT(0, s.peakW);
  TEST_ASSERT_EQUAL_FLOAT(0, s.minVoltage);
}

void test_session_values()
{
  SessionStats st;
  st.movingS = 1800.7f; // half an hour
  st.topKmh = 91.6f;
  st.peakW = 11840;
  st.peakRegenW = 1960;
  st.maxMotorC = 88.4f;
  st.maxFetC = 61.5f;
  st.minVoltage = 63.24f;
  st.movingKm = 21;
  const auto in = riding();
  const auto v = compute(in, Scales {}, st);
  TEST_ASSERT_EQUAL(1800, v.sesTimeS);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 42.0f, v.sesAvgKmh);
  TEST_ASSERT_EQUAL_FLOAT(92, v.sesTopKmh);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 11.8f, v.sesPeakKw);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 2.0f, v.sesRegenKw);
  TEST_ASSERT_EQUAL(88, v.sesMaxMotor);
  TEST_ASSERT_EQUAL(62, v.sesMaxFet);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 63.2f, v.sesMinVolt);

  st.movingS = 5; // too short for an average
  TEST_ASSERT_EQUAL_FLOAT(0, compute(in, Scales {}, st).sesAvgKmh);
}

void test_format_duration()
{
  char buf[16];
  TEST_ASSERT_EQUAL(7, formatDuration(0, buf, sizeof buf));
  TEST_ASSERT_EQUAL_STRING("0:00:00", buf);
  formatDuration(3723, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("1:02:03", buf);
  formatDuration(-5, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("0:00:00", buf);
  formatDuration(1000000, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("99:59:59", buf);
  char tiny[4];
  TEST_ASSERT_EQUAL(3, formatDuration(3723, tiny, sizeof tiny));
  TEST_ASSERT_EQUAL_STRING("1:0", tiny);
  TEST_ASSERT_EQUAL(0, formatDuration(1, nullptr, 8));
}

void test_vesc_counters()
{
  auto in = riding();
  in.vescUptimeMs = 3723999;
  in.vescKm = 18.46f;
  in.vescWh = 402.6f;
  in.vescWhRegen = 39.4f;
  auto v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(3723, v.vescTimeS);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 18.5f, v.vescKm);
  TEST_ASSERT_EQUAL_FLOAT(403, v.vescWh);
  TEST_ASSERT_EQUAL_FLOAT(39, v.vescWhRegen);
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 19.7f, v.vescWhKm);

  in.vescUptimeMs = 0xFFFFFFFFu; // the largest uptime still fits an int
  in.vescKm = 0.05f; // too short for energy per km
  v = compute(in, Scales {});
  TEST_ASSERT_EQUAL(4294967, v.vescTimeS);
  TEST_ASSERT_EQUAL_FLOAT(0, v.vescWhKm);
}

void test_thermal_power_follows_the_ramp()
{
  Scales s; // motor 80 to 100, fet 70 to 85
  auto in = riding();
  in.tempFetC = 40;

  in.tempMotorC = 60;
  auto v = compute(in, s);
  TEST_ASSERT_EQUAL(100, v.tempMotorPowerPercent);
  TEST_ASSERT_EQUAL(0, v.thermalState);
  TEST_ASSERT_EQUAL(100, v.thermalPowerPercent);
  TEST_ASSERT_EQUAL(0, v.thermalSource);

  in.tempMotorC = 90; // halfway down the ramp
  v = compute(in, s);
  TEST_ASSERT_EQUAL(50, v.tempMotorPowerPercent);
  TEST_ASSERT_EQUAL(1, v.thermalState);
  TEST_ASSERT_EQUAL(50, v.thermalPowerPercent);
  TEST_ASSERT_EQUAL(1, v.thermalSource);

  in.tempMotorC = 99.9f; // a sliver of power is still derating, not cut off
  v = compute(in, s);
  TEST_ASSERT_EQUAL(1, v.tempMotorPowerPercent);
  TEST_ASSERT_EQUAL(1, v.thermalState);

  in.tempMotorC = 100;
  v = compute(in, s);
  TEST_ASSERT_EQUAL(0, v.thermalPowerPercent);
  TEST_ASSERT_EQUAL(2, v.thermalState);
}

void test_thermal_takes_the_lower_of_motor_and_fet()
{
  Scales s;
  auto in = riding();
  in.tempMotorC = 85; // 75 %
  in.tempFetC = 79; // 40 %
  const auto v = compute(in, s);
  TEST_ASSERT_EQUAL(75, v.tempMotorPowerPercent);
  TEST_ASSERT_EQUAL(40, v.tempFetPowerPercent);
  TEST_ASSERT_EQUAL(40, v.thermalPowerPercent);
  TEST_ASSERT_EQUAL(2, v.thermalSource);
  TEST_ASSERT_EQUAL(1, v.tempFetState);
}

void test_thermal_flags_vesc_limits_and_survives_a_flat_ramp()
{
  Scales s;
  s.limitsFromVesc = true;
  s.motorWarnC = 90;
  s.motorMaxC = 90; // start equals end: a step, no division by zero
  auto in = riding();
  in.tempMotorC = 89;
  auto v = compute(in, s);
  TEST_ASSERT_EQUAL(1, v.tempLimitsVesc);
  TEST_ASSERT_EQUAL(100, v.tempMotorPowerPercent);
  in.tempMotorC = 90;
  v = compute(in, s);
  TEST_ASSERT_EQUAL(0, v.tempMotorPowerPercent);
  TEST_ASSERT_EQUAL(2, v.tempMotorState);
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_stats_page_for_scroll);
  RUN_TEST(test_stats_position);
  RUN_TEST(test_stats_position_and_scroll_agree);
  RUN_TEST(test_speed_is_rounded_in_every_unit);
  RUN_TEST(test_speed_percent_follows_the_speed_scale);
  RUN_TEST(test_three_digit_speeds_are_flagged_per_unit);
  RUN_TEST(test_rolling_backwards_shows_positive_speed);
  RUN_TEST(test_standing_still_is_not_moving);
  RUN_TEST(test_power_bands_follow_the_power_scale);
  RUN_TEST(test_regen_fills_the_regen_arc_and_empties_the_power_arc);
  RUN_TEST(test_zero_scale_does_not_divide_by_zero);
  RUN_TEST(test_temperature_states_and_percent);
  RUN_TEST(test_thermal_power_follows_the_ramp);
  RUN_TEST(test_thermal_takes_the_lower_of_motor_and_fet);
  RUN_TEST(test_thermal_flags_vesc_limits_and_survives_a_flat_ramp);
  RUN_TEST(test_duty_uses_magnitude_and_bands);
  RUN_TEST(test_battery_bands_and_voltage);
  RUN_TEST(test_energy_per_km_is_net_and_hidden_for_short_trips);
  RUN_TEST(test_non_finite_input_is_treated_as_zero);
  RUN_TEST(test_huge_power_saturates_instead_of_overflowing);
  RUN_TEST(test_link_and_fault_pass_through);
  RUN_TEST(test_page_for_scroll);
  RUN_TEST(test_currents_are_rounded);
  RUN_TEST(test_session_counts_ride_time_only_while_moving);
  RUN_TEST(test_session_caps_a_long_gap);
  RUN_TEST(test_session_handles_clock_wraparound);
  RUN_TEST(test_session_keeps_peaks);
  RUN_TEST(test_session_ignores_readings_without_a_healthy_link);
  RUN_TEST(test_session_ignores_non_finite_input);
  RUN_TEST(test_session_values);
  RUN_TEST(test_format_duration);
  RUN_TEST(test_vesc_counters);
  return UNITY_END();
}
