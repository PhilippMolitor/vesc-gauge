#include <unity.h>

#include "../../src/utils/fifo.h"

void setUp() { }
void tearDown() { }

static void test_fifo_order()
{
  FastFIFO<int, 4> q;
  int v = 0;
  TEST_ASSERT_FALSE(q.dequeue(&v));
  TEST_ASSERT_TRUE(q.enqueue(1));
  TEST_ASSERT_TRUE(q.enqueue(2));
  TEST_ASSERT_TRUE(q.dequeue(&v));
  TEST_ASSERT_EQUAL(1, v);
  TEST_ASSERT_TRUE(q.dequeue(&v));
  TEST_ASSERT_EQUAL(2, v);
  TEST_ASSERT_FALSE(q.dequeue(&v));
}

static void test_fifo_full_refuses_and_keeps_contents()
{
  FastFIFO<int, 4> q; // holds S - 1 items
  TEST_ASSERT_TRUE(q.enqueue(1));
  TEST_ASSERT_TRUE(q.enqueue(2));
  TEST_ASSERT_TRUE(q.enqueue(3));
  TEST_ASSERT_FALSE(q.enqueue(4));
  int v = 0;
  TEST_ASSERT_TRUE(q.dequeue(&v));
  TEST_ASSERT_EQUAL(1, v);
  TEST_ASSERT_TRUE(q.enqueue(5));
  TEST_ASSERT_TRUE(q.dequeue(&v));
  TEST_ASSERT_EQUAL(2, v);
  TEST_ASSERT_TRUE(q.dequeue(&v));
  TEST_ASSERT_EQUAL(3, v);
  TEST_ASSERT_TRUE(q.dequeue(&v));
  TEST_ASSERT_EQUAL(5, v);
  TEST_ASSERT_FALSE(q.dequeue(&v));
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_fifo_order);
  RUN_TEST(test_fifo_full_refuses_and_keeps_contents);
  return UNITY_END();
}
