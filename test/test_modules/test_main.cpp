#include <unity.h>

#include "module_presence.h"

using module::Change;
using module::Presence;
using module::PresenceConfig;

void setUp() { }
void tearDown() { }

static PresenceConfig config()
{
  PresenceConfig c;
  c.firstRetryMs = 1000;
  c.maxRetryMs = 8000;
  c.failuresToLose = 3;
  return c;
}

void test_probes_once_at_start()
{
  Presence p(config());
  TEST_ASSERT_FALSE(p.present());
  TEST_ASSERT_TRUE(p.shouldProbe(0));
}

void test_found_on_first_probe()
{
  Presence p(config());
  TEST_ASSERT_EQUAL(Change::FOUND, p.probed(true, 0));
  TEST_ASSERT_TRUE(p.present());
  TEST_ASSERT_FALSE(p.shouldProbe(100000));
}

void test_absent_part_backs_off_and_stays_quiet()
{
  Presence p(config());
  TEST_ASSERT_EQUAL(Change::NONE, p.probed(false, 0));
  TEST_ASSERT_FALSE(p.shouldProbe(999));
  TEST_ASSERT_TRUE(p.shouldProbe(1000));

  // Waits grow 1 s, 2 s, 4 s, 8 s, then stay at 8 s.
  uint32_t now = 1000;
  const uint32_t waits[] = { 2000, 4000, 8000, 8000, 8000 };
  for (uint32_t wait : waits) {
    TEST_ASSERT_EQUAL(Change::NONE, p.probed(false, now));
    TEST_ASSERT_EQUAL_UINT32(wait, p.retryMs());
    TEST_ASSERT_FALSE(p.shouldProbe(now + wait - 1));
    TEST_ASSERT_TRUE(p.shouldProbe(now + wait));
    now += wait;
  }
}

void test_found_after_back_off()
{
  Presence p(config());
  p.probed(false, 0);
  p.probed(false, 1000);
  TEST_ASSERT_EQUAL(Change::FOUND, p.probed(true, 3000));
  TEST_ASSERT_TRUE(p.present());
}

void test_single_glitch_is_tolerated()
{
  Presence p(config());
  p.probed(true, 0);
  TEST_ASSERT_EQUAL(Change::NONE, p.transferred(false, 10));
  TEST_ASSERT_EQUAL(Change::NONE, p.transferred(false, 20));
  TEST_ASSERT_EQUAL(Change::NONE, p.transferred(true, 30));
  TEST_ASSERT_EQUAL(Change::NONE, p.transferred(false, 40));
  TEST_ASSERT_EQUAL(Change::NONE, p.transferred(false, 50));
  TEST_ASSERT_TRUE(p.present());
}

void test_run_of_failures_loses_once_then_backs_off()
{
  Presence p(config());
  p.probed(true, 0);
  p.transferred(false, 10);
  p.transferred(false, 20);
  TEST_ASSERT_EQUAL(Change::LOST, p.transferred(false, 30));
  TEST_ASSERT_FALSE(p.present());
  TEST_ASSERT_EQUAL(Change::NONE, p.transferred(false, 40));
  TEST_ASSERT_FALSE(p.shouldProbe(1029));
  TEST_ASSERT_TRUE(p.shouldProbe(1030));
}

void test_back_off_survives_clock_wrap()
{
  Presence p(config());
  p.probed(false, 0xFFFFFF00u);
  TEST_ASSERT_FALSE(p.shouldProbe(0x00000100u));
  TEST_ASSERT_TRUE(p.shouldProbe(0xFFFFFF00u + 1000u));
}

int main(int, char**)
{
  UNITY_BEGIN();
  RUN_TEST(test_probes_once_at_start);
  RUN_TEST(test_found_on_first_probe);
  RUN_TEST(test_absent_part_backs_off_and_stays_quiet);
  RUN_TEST(test_found_after_back_off);
  RUN_TEST(test_single_glitch_is_tolerated);
  RUN_TEST(test_run_of_failures_loses_once_then_backs_off);
  RUN_TEST(test_back_off_survives_clock_wrap);
  return UNITY_END();
}
