#include <unity.h>

#include "../../src/wled_esp_now/wizmote.h"

void setUp() { }
void tearDown() { }

static void test_packet_layout()
{
  uint8_t buf[wizmote::PACKET_SIZE];
  TEST_ASSERT_EQUAL(13, wizmote::encode(buf, sizeof(buf), 0x04030201, BRIGHTNESS_3));
  const uint8_t expected[] = { 0x81, 0x01, 0x02, 0x03, 0x04, 0x32, 66, 0x01, 90, 0, 0, 0, 0 };
  TEST_ASSERT_EQUAL_UINT8_ARRAY(expected, buf, sizeof(expected));
}

static void test_power_on_program_byte()
{
  uint8_t buf[wizmote::PACKET_SIZE];
  wizmote::encode(buf, sizeof(buf), 1, POWER_ON);
  TEST_ASSERT_EQUAL_HEX8(0x91, buf[0]);
  wizmote::encode(buf, sizeof(buf), 1, POWER_OFF);
  TEST_ASSERT_EQUAL_HEX8(0x81, buf[0]);
}

static void test_refuses_small_buffer()
{
  uint8_t buf[12] = { 0 };
  TEST_ASSERT_EQUAL(0, wizmote::encode(buf, sizeof(buf), 1, POWER_ON));
  TEST_ASSERT_EQUAL(0, wizmote::encode(nullptr, 13, 1, POWER_ON));
}

static void test_preset_and_brightness_codes()
{
  TEST_ASSERT_EQUAL(16, wizmote::preset(1));
  TEST_ASSERT_EQUAL(19, wizmote::preset(4));
  TEST_ASSERT_EQUAL(20, wizmote::preset(5));
  TEST_ASSERT_EQUAL(31, wizmote::preset(16));
  TEST_ASSERT_EQUAL(31, wizmote::preset(200));
  TEST_ASSERT_EQUAL(16, wizmote::preset(0));
  TEST_ASSERT_EQUAL(64, wizmote::brightness(1));
  TEST_ASSERT_EQUAL(73, wizmote::brightness(10));
  TEST_ASSERT_EQUAL(73, wizmote::brightness(11));
  TEST_ASSERT_EQUAL(64, wizmote::brightness(0));
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_packet_layout);
  RUN_TEST(test_power_on_program_byte);
  RUN_TEST(test_refuses_small_buffer);
  RUN_TEST(test_preset_and_brightness_codes);
  return UNITY_END();
}
