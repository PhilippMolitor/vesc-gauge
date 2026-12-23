#include <unity.h>

#include "logic/utils/boot_windows.h"

void setUp() { }
void tearDown() { }

static void test_no_work_while_the_boot_screen_moves()
{
  TEST_ASSERT_FALSE(boot::mayWork(0));
  TEST_ASSERT_FALSE(boot::mayWork(699));
  TEST_ASSERT_FALSE(boot::mayWork(1000));
  TEST_ASSERT_FALSE(boot::mayWork(2499));
  TEST_ASSERT_FALSE(boot::mayWork(3000));
  TEST_ASSERT_FALSE(boot::mayWork(3499));
}

static void test_work_while_the_boot_screen_stands_still()
{
  TEST_ASSERT_TRUE(boot::mayWork(700));
  TEST_ASSERT_TRUE(boot::mayWork(999));
  TEST_ASSERT_TRUE(boot::mayWork(2500));
  TEST_ASSERT_TRUE(boot::mayWork(2999));
}

static void test_late_work_is_never_refused()
{
  TEST_ASSERT_TRUE(boot::mayWork(3500));
  TEST_ASSERT_TRUE(boot::mayWork(8000));
  TEST_ASSERT_TRUE(boot::mayWork(UINT32_MAX));
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_no_work_while_the_boot_screen_moves);
  RUN_TEST(test_work_while_the_boot_screen_stands_still);
  RUN_TEST(test_late_work_is_never_refused);
  return UNITY_END();
}
