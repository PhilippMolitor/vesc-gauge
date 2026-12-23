#include <cstring>

#include <unity.h>

#include "logic/settings/settings_automation.h"
#include "logic/settings/settings_codec.h"
#include "logic/settings/settings_debounce.h"
#include "logic/settings/settings_model.h"

using namespace settings;

void setUp() { }
void tearDown() { }

static Settings custom()
{
  Settings s;
  s.speed_unit = SpeedUnit::MPH;
  s.last_page = 2;
  s.speed_scale_kmh = 120;
  s.power_scale_w = 12000;
  s.regen_scale_w = 3000;
  s.motor_warn_c = 90;
  s.motor_max_c = 110;
  s.fet_warn_c = 75;
  s.fet_max_c = 90;
  s.vesc_can_id = 17;
  s.vesc_profiles[0] = { 20, 30 };
  s.vesc_profiles[3] = { 95, 0 };
  s.vesc_profile_default = 2;
  s.wled_enabled = false;
  s.wled_channel = 6;
  s.auto_enabled = false;
  s.auto_states[3] = { false, 12, AUTO_BRIGHTNESS_KEEP };
  s.auto_states[6] = { true, AUTO_PRESET_KEEP, AUTO_BRIGHTNESS_OFF };
  s.auto_fast_kmh = 55;
  s.auto_regen_w = 1200;
  s.auto_idle_s = 30;
  s.auto_speed_brightness = true;
  return s;
}

static void assert_equal(const Settings& a, const Settings& b)
{
  TEST_ASSERT_EQUAL(static_cast<int>(a.speed_unit), static_cast<int>(b.speed_unit));
  TEST_ASSERT_EQUAL(a.last_page, b.last_page);
  TEST_ASSERT_EQUAL(a.speed_scale_kmh, b.speed_scale_kmh);
  TEST_ASSERT_EQUAL(a.power_scale_w, b.power_scale_w);
  TEST_ASSERT_EQUAL(a.regen_scale_w, b.regen_scale_w);
  TEST_ASSERT_EQUAL(a.motor_warn_c, b.motor_warn_c);
  TEST_ASSERT_EQUAL(a.motor_max_c, b.motor_max_c);
  TEST_ASSERT_EQUAL(a.fet_warn_c, b.fet_warn_c);
  TEST_ASSERT_EQUAL(a.fet_max_c, b.fet_max_c);
  TEST_ASSERT_EQUAL(a.vesc_can_id, b.vesc_can_id);
  for (size_t i = 0; i < PROFILE_COUNT; i++) {
    TEST_ASSERT_EQUAL(a.vesc_profiles[i].motor_percent, b.vesc_profiles[i].motor_percent);
    TEST_ASSERT_EQUAL(a.vesc_profiles[i].brake_percent, b.vesc_profiles[i].brake_percent);
  }
  TEST_ASSERT_EQUAL(a.vesc_profile_default, b.vesc_profile_default);
  TEST_ASSERT_EQUAL(a.wled_enabled, b.wled_enabled);
  TEST_ASSERT_EQUAL(a.wled_channel, b.wled_channel);
  TEST_ASSERT_EQUAL(a.auto_enabled, b.auto_enabled);
  for (size_t i = 0; i < AUTO_STATE_COUNT; i++) {
    TEST_ASSERT_EQUAL(a.auto_states[i].enabled, b.auto_states[i].enabled);
    TEST_ASSERT_EQUAL(a.auto_states[i].preset, b.auto_states[i].preset);
    TEST_ASSERT_EQUAL(a.auto_states[i].brightness, b.auto_states[i].brightness);
  }
  TEST_ASSERT_EQUAL(a.auto_fast_kmh, b.auto_fast_kmh);
  TEST_ASSERT_EQUAL(a.auto_regen_w, b.auto_regen_w);
  TEST_ASSERT_EQUAL(a.auto_idle_s, b.auto_idle_s);
  TEST_ASSERT_EQUAL(a.auto_speed_brightness, b.auto_speed_brightness);
}

static void test_crc32_known_value()
{
  const char* text = "123456789";
  TEST_ASSERT_EQUAL_HEX32(0xCBF43926, crc32(reinterpret_cast<const uint8_t*>(text), 9));
}

static void test_round_trip()
{
  uint8_t buf[BLOB_MAX];
  const Settings in = custom();
  TEST_ASSERT_EQUAL(BLOB_MAX, encode(in, buf, sizeof(buf)));
  Settings out;
  TEST_ASSERT_EQUAL(static_cast<int>(DecodeStatus::OK), static_cast<int>(decode(buf, sizeof(buf), out)));
  assert_equal(in, out);
}

static void test_header_bytes()
{
  uint8_t buf[BLOB_MAX];
  encode(Settings {}, buf, sizeof(buf));
  TEST_ASSERT_EQUAL_MEMORY("VGST", buf, 4);
  TEST_ASSERT_EQUAL(2, buf[4] | (buf[5] << 8));
  TEST_ASSERT_EQUAL(PAYLOAD_SIZE_V2, buf[6] | (buf[7] << 8));
}

static void test_encode_refuses_small_buffer()
{
  uint8_t buf[BLOB_MAX - 1];
  TEST_ASSERT_EQUAL(0, encode(Settings {}, buf, sizeof(buf)));
}

static void expect_defaults(DecodeStatus expected, const uint8_t* buf, size_t len)
{
  Settings out = custom();
  TEST_ASSERT_EQUAL(static_cast<int>(expected), static_cast<int>(decode(buf, len, out)));
  assert_equal(Settings {}, out);
}

static void test_rejects_empty_and_short()
{
  uint8_t buf[BLOB_MAX];
  encode(custom(), buf, sizeof(buf));
  expect_defaults(DecodeStatus::EMPTY, nullptr, 0);
  expect_defaults(DecodeStatus::EMPTY, buf, 0);
  expect_defaults(DecodeStatus::BAD_LENGTH, buf, HEADER_SIZE - 1);
  for (size_t len = HEADER_SIZE; len < BLOB_MAX; len++)
    expect_defaults(DecodeStatus::BAD_LENGTH, buf, len);
}

static void test_rejects_bad_magic_and_crc()
{
  uint8_t buf[BLOB_MAX];
  encode(custom(), buf, sizeof(buf));
  buf[0] ^= 0xFF;
  expect_defaults(DecodeStatus::BAD_MAGIC, buf, sizeof(buf));
  buf[0] ^= 0xFF;
  buf[HEADER_SIZE + 3] ^= 0x01;
  expect_defaults(DecodeStatus::BAD_CRC, buf, sizeof(buf));
}

static void test_rejects_wrong_payload_length_field()
{
  uint8_t buf[BLOB_MAX + 4] = { 0 };
  encode(custom(), buf, sizeof(buf));
  buf[6] = 200; // claims a longer payload than the version has
  expect_defaults(DecodeStatus::BAD_LENGTH, buf, BLOB_MAX);
  expect_defaults(DecodeStatus::BAD_LENGTH, buf, sizeof(buf));
}

static void test_newer_version_gives_defaults()
{
  uint8_t buf[BLOB_MAX];
  encode(custom(), buf, sizeof(buf));
  buf[4] = 3;
  expect_defaults(DecodeStatus::TOO_NEW, buf, sizeof(buf));
}

static void test_unknown_old_version_rejected()
{
  uint8_t buf[BLOB_MAX];
  encode(custom(), buf, sizeof(buf));
  buf[4] = 0;
  expect_defaults(DecodeStatus::BAD_LENGTH, buf, sizeof(buf));
}

static void test_decode_clamps_out_of_range_values()
{
  uint8_t buf[BLOB_MAX];
  encode(Settings {}, buf, sizeof(buf));
  uint8_t* p = buf + HEADER_SIZE;
  p[0] = 9; // speed unit
  p[2] = 1; // speed scale 1 km/h
  p[3] = 0;
  p[14] = 99; // channel
  p[17] = 40; // idle state preset
  p[18] = 200; // idle state brightness
  p[PAYLOAD_SIZE_V1] = 0; // eco profile: motor 0 %
  p[PAYLOAD_SIZE_V1 + 1] = 200; // eco profile: brake 200 %
  p[PAYLOAD_SIZE_V1 + 8] = 9; // default slot
  const uint32_t crc = crc32(p, PAYLOAD_SIZE_V2);
  buf[8] = crc;
  buf[9] = crc >> 8;
  buf[10] = crc >> 16;
  buf[11] = crc >> 24;

  Settings out;
  TEST_ASSERT_EQUAL(static_cast<int>(DecodeStatus::OK), static_cast<int>(decode(buf, sizeof(buf), out)));
  TEST_ASSERT_EQUAL(static_cast<int>(SpeedUnit::KMH), static_cast<int>(out.speed_unit));
  TEST_ASSERT_EQUAL(Limits::SPEED_SCALE_MIN, out.speed_scale_kmh);
  TEST_ASSERT_EQUAL(Limits::CHANNEL_MAX, out.wled_channel);
  TEST_ASSERT_EQUAL(AUTO_PRESET_MAX, out.auto_states[0].preset);
  TEST_ASSERT_EQUAL(AUTO_BRIGHTNESS_KEEP, out.auto_states[0].brightness);
  TEST_ASSERT_EQUAL(Limits::PROFILE_MOTOR_MIN, out.vesc_profiles[0].motor_percent);
  TEST_ASSERT_EQUAL(Limits::PROFILE_BRAKE_MAX, out.vesc_profiles[0].brake_percent);
  TEST_ASSERT_EQUAL(PROFILE_NONE, out.vesc_profile_default);
}

// A blob a version 1 firmware wrote: its 42 payload bytes under a version 1 header.
static size_t encode_v1(const Settings& s, uint8_t* out)
{
  uint8_t v2[BLOB_MAX];
  encode(s, v2, sizeof(v2));
  memcpy(out + HEADER_SIZE, v2 + HEADER_SIZE, PAYLOAD_SIZE_V1);
  memcpy(out, "VGST", 4);
  out[4] = 1;
  out[5] = 0;
  out[6] = PAYLOAD_SIZE_V1;
  out[7] = 0;
  const uint32_t crc = crc32(out + HEADER_SIZE, PAYLOAD_SIZE_V1);
  out[8] = crc;
  out[9] = crc >> 8;
  out[10] = crc >> 16;
  out[11] = crc >> 24;
  return HEADER_SIZE + PAYLOAD_SIZE_V1;
}

static void test_version_1_blob_migrates_with_default_profiles()
{
  uint8_t buf[BLOB_MAX];
  const size_t len = encode_v1(custom(), buf);
  Settings out;
  TEST_ASSERT_EQUAL(static_cast<int>(DecodeStatus::MIGRATED), static_cast<int>(decode(buf, len, out)));

  // everything version 1 knew comes through; the profiles are the defaults
  Settings expected = custom();
  expected.vesc_profiles[0] = Settings {}.vesc_profiles[0];
  expected.vesc_profiles[3] = Settings {}.vesc_profiles[3];
  expected.vesc_profile_default = PROFILE_NONE;
  assert_equal(expected, out);
  TEST_ASSERT_EQUAL(17, out.vesc_can_id);

  // a version 1 blob of the wrong length is still refused
  expect_defaults(DecodeStatus::BAD_LENGTH, buf, len - 1);
}

static void test_defaults_hold_four_profiles_in_range()
{
  Settings d;
  TEST_ASSERT_FALSE(clamp(d));
  TEST_ASSERT_EQUAL(4, PROFILE_COUNT);
  TEST_ASSERT_EQUAL(PROFILE_NONE, d.vesc_profile_default);
  for (const auto& p : d.vesc_profiles) {
    TEST_ASSERT_TRUE(p.motor_percent >= Limits::PROFILE_MOTOR_MIN && p.motor_percent <= Limits::PROFILE_MOTOR_MAX);
    TEST_ASSERT_TRUE(p.brake_percent <= Limits::PROFILE_BRAKE_MAX);
  }
}

static void test_clamp_keeps_max_above_warn()
{
  Settings s;
  s.motor_warn_c = 120;
  s.motor_max_c = 100;
  TEST_ASSERT_TRUE(clamp(s));
  TEST_ASSERT_EQUAL(120, s.motor_max_c);
  TEST_ASSERT_FALSE(clamp(s));
  Settings d;
  TEST_ASSERT_FALSE(clamp(d));
}

static void test_automation_config()
{
  Settings s = custom();
  s.wled_enabled = true;
  s.auto_enabled = true;
  automations::Config c = automation_config(s);
  TEST_ASSERT_TRUE(c.enabled);
  TEST_ASSERT_FALSE(c.states[3].enabled);
  TEST_ASSERT_EQUAL(12, c.states[3].look.preset);
  TEST_ASSERT_EQUAL(30000u, c.idle_delay_ms);
  TEST_ASSERT_EQUAL_FLOAT(55.0f, c.fast_kmh);
  TEST_ASSERT_EQUAL_FLOAT(90.0f, c.motor_warn_c);
  s.wled_enabled = false;
  TEST_ASSERT_FALSE(automation_config(s).enabled);
}

static void test_defaults_match_automation_defaults()
{
  automations::Config from_settings = automation_config(Settings {});
  automations::Config defaults;
  for (size_t i = 0; i < AUTO_STATE_COUNT; i++) {
    TEST_ASSERT_EQUAL(defaults.states[i].look.preset, from_settings.states[i].look.preset);
    TEST_ASSERT_EQUAL(defaults.states[i].look.brightness, from_settings.states[i].look.brightness);
  }
  TEST_ASSERT_EQUAL_FLOAT(defaults.fast_kmh, from_settings.fast_kmh);
  TEST_ASSERT_EQUAL(defaults.idle_delay_ms, from_settings.idle_delay_ms);
}

static void test_debounce()
{
  SaveDebounce d(2000);
  TEST_ASSERT_FALSE(d.due(5000));
  d.changed(1000);
  TEST_ASSERT_FALSE(d.due(2500));
  d.changed(2500); // still dragging
  TEST_ASSERT_FALSE(d.due(4000));
  TEST_ASSERT_TRUE(d.due(4500));
  TEST_ASSERT_FALSE(d.due(9000)); // once per burst
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_crc32_known_value);
  RUN_TEST(test_round_trip);
  RUN_TEST(test_header_bytes);
  RUN_TEST(test_encode_refuses_small_buffer);
  RUN_TEST(test_rejects_empty_and_short);
  RUN_TEST(test_rejects_bad_magic_and_crc);
  RUN_TEST(test_rejects_wrong_payload_length_field);
  RUN_TEST(test_newer_version_gives_defaults);
  RUN_TEST(test_unknown_old_version_rejected);
  RUN_TEST(test_decode_clamps_out_of_range_values);
  RUN_TEST(test_version_1_blob_migrates_with_default_profiles);
  RUN_TEST(test_defaults_hold_four_profiles_in_range);
  RUN_TEST(test_clamp_keeps_max_above_warn);
  RUN_TEST(test_automation_config);
  RUN_TEST(test_defaults_match_automation_defaults);
  RUN_TEST(test_debounce);
  return UNITY_END();
}
