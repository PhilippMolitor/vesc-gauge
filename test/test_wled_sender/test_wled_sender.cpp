#include <vector>

#include <unity.h>

#include "logic/automations/wled_sender.h"

using wled::Sender;
using Type = Sender::ActionType;

void setUp() { }
void tearDown() { }

namespace {

struct Radio {
  uint8_t channel = 0;
  std::vector<std::pair<uint8_t, uint8_t>> sends; // channel, button
  std::vector<uint32_t> seqs;
};

// Polls like the main loop: every `step_us`, with the send callback firing `cb_after` polls after a send
// (never when negative). Returns the number of polls until the sender is idle, capped.
int run(Sender& s, Radio& radio, uint32_t& now, int cb_after = 1, uint32_t step_us = 100, int max_polls = 100000)
{
  int since_send = -1;
  for (int i = 0; i < max_polls; i++) {
    const bool tx_done = cb_after >= 0 && since_send >= cb_after;
    auto a = s.poll(now, tx_done);
    if (a.type == Type::SET_CHANNEL) {
      radio.channel = a.channel;
    } else if (a.type == Type::SEND) {
      TEST_ASSERT_EQUAL(13, a.len);
      radio.sends.push_back({ radio.channel, a.packet[6] });
      radio.seqs.push_back(a.packet[1] | (a.packet[2] << 8) | (a.packet[3] << 16) | (uint32_t(a.packet[4]) << 24));
      s.send_result(true, now);
      since_send = 0;
    } else if (since_send >= 0) {
      since_send++;
    }
    if (!s.busy())
      return i;
    now += step_us;
  }
  return max_polls;
}

} // namespace

static void test_fixed_channel_sends_three_repeats_there()
{
  Sender s(41);
  Radio radio;
  uint32_t now = 0;
  s.set_channel(6);
  TEST_ASSERT_TRUE(s.enqueue(POWER_ON));
  run(s, radio, now);
  TEST_ASSERT_EQUAL(3, radio.sends.size());
  for (auto& p : radio.sends) {
    TEST_ASSERT_EQUAL(6, p.first);
    TEST_ASSERT_EQUAL(POWER_ON, p.second);
  }
  for (auto seq : radio.seqs)
    TEST_ASSERT_EQUAL(42u, seq); // repeats share a number: WLED takes the first only
}

static void test_scan_covers_every_channel_in_order()
{
  Sender s;
  Radio radio;
  uint32_t now = 0;
  s.enqueue(PRESET_3);
  run(s, radio, now);
  TEST_ASSERT_EQUAL(14 * 3, radio.sends.size());
  for (size_t i = 0; i < radio.sends.size(); i++)
    TEST_ASSERT_EQUAL(1 + i / 3, radio.sends[i].first);
}

static void test_never_more_than_one_action_per_poll_and_never_blocks()
{
  // poll returns immediately whatever the callback does; a missing callback costs 10 ms of waiting state
  Sender s;
  uint32_t now = 0;
  s.enqueue(POWER_OFF);
  int sends = 0, polls = 0;
  while (s.busy() && polls < 100000) {
    auto a = s.poll(now, false); // the callback never fires
    if (a.type == Type::SEND) {
      sends++;
      s.send_result(true, now);
    }
    polls++;
    now += 1000; // 1 ms loop ticks
  }
  TEST_ASSERT_EQUAL(42, sends);
  TEST_ASSERT_EQUAL(42u, s.timeouts());
  TEST_ASSERT_TRUE(now <= 42u * 11000u + 20000u); // about 10 ms per send, spread over loop ticks
}

static void test_callback_ends_the_wait_early()
{
  Sender s;
  Radio radio;
  uint32_t now = 0;
  s.enqueue(POWER_OFF);
  run(s, radio, now, 1, 100);
  TEST_ASSERT_EQUAL(0u, s.timeouts());
  TEST_ASSERT_TRUE(now < 42u * 1000u); // well under the 420 ms a scan took with timeouts
}

static void test_refused_send_is_not_waited_for()
{
  Sender s;
  uint32_t now = 0;
  s.set_channel(1);
  s.enqueue(POWER_ON);
  int sends = 0;
  for (int i = 0; i < 20 && s.busy(); i++) {
    auto a = s.poll(now, false);
    if (a.type == Type::SEND) {
      sends++;
      s.send_result(false, now);
    }
  }
  TEST_ASSERT_EQUAL(3, sends);
  TEST_ASSERT_FALSE(s.busy());
  TEST_ASSERT_EQUAL(0u, s.timeouts());
}

static void test_buttons_go_out_in_order_with_rising_numbers()
{
  Sender s(0xFFFFFFFFu); // wraps
  Radio radio;
  uint32_t now = 0;
  s.set_channel(3);
  s.enqueue(POWER_ON);
  s.enqueue(PRESET_2);
  s.enqueue(BRIGHTNESS_7);
  run(s, radio, now);
  TEST_ASSERT_EQUAL(9, radio.sends.size());
  TEST_ASSERT_EQUAL(POWER_ON, radio.sends[0].second);
  TEST_ASSERT_EQUAL(PRESET_2, radio.sends[3].second);
  TEST_ASSERT_EQUAL(BRIGHTNESS_7, radio.sends[6].second);
  TEST_ASSERT_EQUAL(0u, radio.seqs[0]);
  TEST_ASSERT_EQUAL(1u, radio.seqs[3]);
  TEST_ASSERT_EQUAL(2u, radio.seqs[6]);
}

static void test_channel_is_set_only_when_it_changes()
{
  Sender s;
  uint32_t now = 0;
  s.set_channel(9);
  s.enqueue(POWER_ON);
  s.enqueue(POWER_OFF);
  int sets = 0;
  for (int i = 0; i < 1000 && s.busy(); i++) {
    auto a = s.poll(now, true);
    if (a.type == Type::SET_CHANNEL)
      sets++;
    if (a.type == Type::SEND)
      s.send_result(true, now);
    now += 100;
  }
  TEST_ASSERT_EQUAL(1, sets);
}

static void test_queue_full_refuses_and_clear_stops()
{
  Sender s;
  for (size_t i = 0; i < Sender::QUEUE_SIZE - 1; i++)
    TEST_ASSERT_TRUE(s.enqueue(POWER_ON));
  TEST_ASSERT_FALSE(s.enqueue(POWER_OFF));
  TEST_ASSERT_EQUAL(Sender::QUEUE_SIZE - 1, s.queued());
  uint32_t now = 0;
  s.poll(now, false);
  TEST_ASSERT_TRUE(s.busy());
  s.clear();
  TEST_ASSERT_FALSE(s.busy());
  TEST_ASSERT_EQUAL(Type::NONE, s.poll(now, false).type);
}

static void test_invalid_channel_ignored_and_change_applies_to_next_button()
{
  Sender s;
  s.set_channel(15);
  TEST_ASSERT_EQUAL(0, s.channel());
  s.set_channel(4);
  Radio radio;
  uint32_t now = 0;
  s.enqueue(POWER_ON);
  s.poll(now, false); // starts the button on channel 4
  s.set_channel(0);
  run(s, radio, now);
  s.enqueue(POWER_OFF);
  radio.sends.clear();
  run(s, radio, now);
  TEST_ASSERT_EQUAL(42, radio.sends.size()); // the next one scans
}

static void test_clock_wraparound_in_wait()
{
  Sender s;
  s.set_channel(2);
  uint32_t now = 0xFFFFFFFFu - 3000;
  s.enqueue(POWER_ON);
  int sends = 0;
  for (int i = 0; i < 1000 && s.busy(); i++) {
    auto a = s.poll(now, false);
    if (a.type == Type::SEND) {
      sends++;
      s.send_result(true, now);
    }
    now += 1000;
  }
  TEST_ASSERT_EQUAL(3, sends);
  TEST_ASSERT_FALSE(s.busy());
}

int main()
{
  UNITY_BEGIN();
  RUN_TEST(test_fixed_channel_sends_three_repeats_there);
  RUN_TEST(test_scan_covers_every_channel_in_order);
  RUN_TEST(test_never_more_than_one_action_per_poll_and_never_blocks);
  RUN_TEST(test_callback_ends_the_wait_early);
  RUN_TEST(test_refused_send_is_not_waited_for);
  RUN_TEST(test_buttons_go_out_in_order_with_rising_numbers);
  RUN_TEST(test_channel_is_set_only_when_it_changes);
  RUN_TEST(test_queue_full_refuses_and_clear_stops);
  RUN_TEST(test_invalid_channel_ignored_and_change_applies_to_next_button);
  RUN_TEST(test_clock_wraparound_in_wait);
  return UNITY_END();
}
