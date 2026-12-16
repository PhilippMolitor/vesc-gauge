// VESC profile tests: GET_MCCONF_TEMP and SET_MCCONF_TEMP, applying a profile with read-back, the tap-twice
// store, polling (docs/vesc.md, Profiles). Payloads are built with the VESC firmware's own buffer helpers (buffer.h).

#include <cmath>
#include <vector>

#include <unity.h>

#include "VESC.h"
#include "buffer.h"

#include "TestStream.h"

using namespace vesc;

namespace {

uint32_t g_now = 1000;
uint32_t fakeClock() { return g_now; }

using Bytes = std::vector<uint8_t>;

Bytes frame(const Bytes& payload)
{
  Bytes out(payload.size() + MAX_FRAME_OVERHEAD);
  const size_t n = encodeFrame(payload.data(), payload.size(), out.data(), out.size());
  out.resize(n);
  return out;
}

// The limits of a pocket bike VESC as GET_MCCONF_TEMP reports them: stored values with scales at 1.
McconfTemp baseLimits()
{
  McconfTemp m;
  m.currentMinScale = 1.0f;
  m.currentMaxScale = 1.0f;
  m.minErpm = -100000.0f;
  m.maxErpm = 100000.0f;
  m.minDuty = 0.005f;
  m.maxDuty = 0.95f;
  m.wattMin = -1500000.0f;
  m.wattMax = 1500000.0f;
  m.inCurrentMin = -60.0f;
  m.inCurrentMax = 80.0f;
  m.hasInCurrent = true;
  return m;
}

// COMM_GET_MCCONF_TEMP reply, built the way commands.c builds it.
Bytes mcconfTempPayload(const McconfTemp& m, bool withInCurrent = true)
{
  uint8_t buf[64];
  int32_t i = 0;
  buf[i++] = static_cast<uint8_t>(Command::GET_MCCONF_TEMP);
  buffer_append_float32_auto(buf, m.currentMinScale, &i);
  buffer_append_float32_auto(buf, m.currentMaxScale, &i);
  buffer_append_float32_auto(buf, m.minErpm, &i);
  buffer_append_float32_auto(buf, m.maxErpm, &i);
  buffer_append_float32_auto(buf, m.minDuty, &i);
  buffer_append_float32_auto(buf, m.maxDuty, &i);
  buffer_append_float32_auto(buf, m.wattMin, &i);
  buffer_append_float32_auto(buf, m.wattMax, &i);
  if (withInCurrent) {
    buffer_append_float32_auto(buf, m.inCurrentMin, &i);
    buffer_append_float32_auto(buf, m.inCurrentMax, &i);
  }
  buf[i++] = 14; // motor poles, then gear ratio and wheel diameter: the profile code ignores them
  buffer_append_float32_auto(buf, 1.0f, &i);
  buffer_append_float32_auto(buf, 0.3f, &i);
  return Bytes(buf, buf + i);
}

Packet packetOf(const Bytes& b)
{
  Packet p;
  p.data = b.data();
  p.size = b.size();
  return p;
}

struct Rig {
  TestStream stream;
  Client client;
  ProfileSwitcher sw;
  Decoder decoder;
  Rig()
  {
    g_now = 1000;
    client.begin(&stream, fakeClock);
    sw.begin(client);
  }
  void feed(const Bytes& payload) { stream.test.addReadBufferData(frame(payload)); }
  // Payloads of every frame written since the last call.
  std::vector<Bytes> sent()
  {
    const Bytes w = stream.test.getWriteBufferData();
    stream.test.clearWriteBuffer();
    std::vector<Bytes> got;
    decoder.reset();
    decoder.setSink([&](const uint8_t* p, size_t n) { got.emplace_back(p, p + n); });
    decoder.push(w.data(), w.size());
    return got;
  }
  void tick(bool linkOk = true)
  {
    client.poll();
    sw.tick(linkOk);
  }
};

// The fields of a SET_MCCONF_TEMP payload as the VESC firmware reads them.
struct SetFrame {
  bool store, forward, ack, divide;
  float v[10];
  size_t floats;
};

SetFrame readSet(const Bytes& payload)
{
  SetFrame s {};
  TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(Command::SET_MCCONF_TEMP), payload[0]);
  s.store = payload[1] != 0;
  s.forward = payload[2] != 0;
  s.ack = payload[3] != 0;
  s.divide = payload[4] != 0;
  int32_t i = 5;
  s.floats = (payload.size() - 5) / 4;
  for (size_t k = 0; k < s.floats && k < 10; k++)
    s.v[k] = buffer_get_float32_auto(payload.data(), &i);
  return s;
}

Bytes ack() { return Bytes { static_cast<uint8_t>(Command::SET_MCCONF_TEMP) }; }

// Drives one apply to its end with a VESC that takes the write: read, write, ack, read back.
void answerApply(Rig& rig, McconfTemp live, float motor, float brake)
{
  rig.client.poll();
  auto out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(Command::GET_MCCONF_TEMP), out[0][0]);
  rig.feed(mcconfTempPayload(live));
  rig.client.poll();
  out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  rig.feed(ack());
  rig.client.poll();
  out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(Command::GET_MCCONF_TEMP), out[0][0]);
  live.currentMaxScale = motor;
  live.currentMinScale = brake;
  rig.feed(mcconfTempPayload(live));
  rig.client.poll();
}

}

void setUp() { g_now = 1000; }
void tearDown() { }

// ---------- float32_auto ----------

void test_float32_auto_round_trips_and_matches_firmware_buffer()
{
  const float values[] = { 0.0f, 1.0f, -1.0f, 0.85f, 0.005f, 0.95f, -0.5f, 100000.0f, -1500000.0f, 1.0e-5f, 3.14159f };
  for (float v : values) {
    uint8_t mine[4], theirs[4];
    Writer w(mine, sizeof(mine));
    w.f32Auto(v);
    TEST_ASSERT_TRUE(w.ok());
    int32_t i = 0;
    buffer_append_float32_auto(theirs, v, &i);
    for (int b = 0; b < 4; b++)
      TEST_ASSERT_EQUAL_UINT8(theirs[b], mine[b]);

    Reader r(theirs, sizeof(theirs));
    TEST_ASSERT_EQUAL_FLOAT(v, r.f32Auto());
    TEST_ASSERT_TRUE(r.ok());
  }
}

void test_float32_auto_refuses_short_input_and_writes_zero_for_non_numbers()
{
  const uint8_t three[3] = { 1, 2, 3 };
  Reader r(three, sizeof(three));
  r.f32Auto();
  TEST_ASSERT_FALSE(r.ok());

  uint8_t out[4];
  Writer w(out, sizeof(out));
  w.f32Auto(NAN);
  Reader back(out, sizeof(out));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, back.f32Auto());
  uint8_t small[3];
  Writer tiny(small, sizeof(small));
  tiny.f32Auto(1.0f);
  TEST_ASSERT_FALSE(tiny.ok());
}

// ---------- Parser and encoder ----------

void test_parse_mcconf_temp_reads_every_limit()
{
  McconfTemp base = baseLimits();
  base.currentMaxScale = 0.85f;
  base.currentMinScale = 0.5f;
  const Bytes p = mcconfTempPayload(base);
  McconfTemp m;
  TEST_ASSERT_TRUE(parseMcconfTemp(packetOf(p), m));
  TEST_ASSERT_EQUAL_FLOAT(0.5f, m.currentMinScale);
  TEST_ASSERT_EQUAL_FLOAT(0.85f, m.currentMaxScale);
  TEST_ASSERT_EQUAL_FLOAT(-100000.0f, m.minErpm);
  TEST_ASSERT_EQUAL_FLOAT(100000.0f, m.maxErpm);
  TEST_ASSERT_EQUAL_FLOAT(0.005f, m.minDuty);
  TEST_ASSERT_EQUAL_FLOAT(0.95f, m.maxDuty);
  TEST_ASSERT_EQUAL_FLOAT(-1500000.0f, m.wattMin);
  TEST_ASSERT_EQUAL_FLOAT(1500000.0f, m.wattMax);
  TEST_ASSERT_TRUE(m.hasInCurrent);
  TEST_ASSERT_EQUAL_FLOAT(-60.0f, m.inCurrentMin);
  TEST_ASSERT_EQUAL_FLOAT(80.0f, m.inCurrentMax);
}

void test_parse_mcconf_temp_of_older_firmware_has_no_battery_limits()
{
  // 8 floats and nothing else: the optional battery limits are not sent, and nothing after them either.
  Bytes p = mcconfTempPayload(baseLimits(), false);
  p.resize(1 + 8 * 4);
  McconfTemp m;
  TEST_ASSERT_TRUE(parseMcconfTemp(packetOf(p), m));
  TEST_ASSERT_FALSE(m.hasInCurrent);
  TEST_ASSERT_EQUAL_FLOAT(0.95f, m.maxDuty);
}

void test_parse_mcconf_temp_refuses_short_wrong_and_implausible_replies()
{
  McconfTemp m;
  Bytes good = mcconfTempPayload(baseLimits());

  Bytes shortReply(good.begin(), good.begin() + 1 + 7 * 4);
  TEST_ASSERT_FALSE(parseMcconfTemp(packetOf(shortReply), m));

  Bytes wrongCommand = good;
  wrongCommand[0] = static_cast<uint8_t>(Command::GET_MCCONF);
  TEST_ASSERT_FALSE(parseMcconfTemp(packetOf(wrongCommand), m));

  McconfTemp bad = baseLimits();
  bad.currentMaxScale = 1.5f;
  TEST_ASSERT_FALSE(parseMcconfTemp(packetOf(mcconfTempPayload(bad)), m));
  bad = baseLimits();
  bad.currentMinScale = -0.1f;
  TEST_ASSERT_FALSE(parseMcconfTemp(packetOf(mcconfTempPayload(bad)), m));
  bad = baseLimits();
  bad.maxDuty = 7.0f;
  TEST_ASSERT_FALSE(parseMcconfTemp(packetOf(mcconfTempPayload(bad)), m));
  // an infinity cannot be written with buffer_append, so patch the bytes: exponent all ones
  Bytes inf = mcconfTempPayload(baseLimits());
  inf[1 + 7 * 4] = 0xFF;
  inf[1 + 7 * 4 + 1] = 0x80;
  inf[1 + 7 * 4 + 2] = 0;
  inf[1 + 7 * 4 + 3] = 0;
  TEST_ASSERT_FALSE(parseMcconfTemp(packetOf(inf), m));
}

void test_encode_set_mcconf_temp_matches_firmware_layout()
{
  McconfTemp m = baseLimits();
  m.currentMaxScale = 0.6f;
  m.currentMinScale = 0.4f;
  uint8_t body[48];
  const size_t n = encodeSetMcconfTemp(m, true, true, true, body, sizeof(body));
  TEST_ASSERT_EQUAL(4 + 10 * 4, n);
  TEST_ASSERT_EQUAL_UINT8(1, body[0]); // store
  TEST_ASSERT_EQUAL_UINT8(1, body[1]); // forward CAN
  TEST_ASSERT_EQUAL_UINT8(1, body[2]); // ack
  TEST_ASSERT_EQUAL_UINT8(0, body[3]); // do not divide the wattage
  int32_t i = 4;
  TEST_ASSERT_EQUAL_FLOAT(0.4f, buffer_get_float32_auto(body, &i));
  TEST_ASSERT_EQUAL_FLOAT(0.6f, buffer_get_float32_auto(body, &i));
  TEST_ASSERT_EQUAL_FLOAT(-100000.0f, buffer_get_float32_auto(body, &i));
  TEST_ASSERT_EQUAL_FLOAT(100000.0f, buffer_get_float32_auto(body, &i));
  TEST_ASSERT_EQUAL_FLOAT(0.005f, buffer_get_float32_auto(body, &i));
  TEST_ASSERT_EQUAL_FLOAT(0.95f, buffer_get_float32_auto(body, &i));

  m.hasInCurrent = false;
  TEST_ASSERT_EQUAL(4 + 8 * 4, encodeSetMcconfTemp(m, false, false, false, body, sizeof(body)));
  TEST_ASSERT_EQUAL_UINT8(0, body[0]);
  TEST_ASSERT_EQUAL(0, encodeSetMcconfTemp(m, false, false, false, body, 10)); // does not fit
}

void test_profile_from_percent_clamps()
{
  const Profile p = profileFromPercent(85, 100);
  TEST_ASSERT_EQUAL_FLOAT(0.85f, p.motorScale);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, p.brakeScale);
  const Profile q = profileFromPercent(-5, 250);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, q.motorScale);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, q.brakeScale);
}

// ---------- Applying ----------

void test_set_reads_writes_without_store_and_verifies()
{
  Rig rig;
  const Profile eco = profileFromPercent(40, 60);
  TEST_ASSERT_TRUE(rig.sw.set(eco));
  TEST_ASSERT_TRUE(rig.sw.busy());
  TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::NONE, rig.sw.outcome());

  rig.client.poll();
  auto out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(91, out[0][0]);
  rig.feed(mcconfTempPayload(baseLimits()));
  rig.client.poll();

  out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  const SetFrame s = readSet(out[0]);
  TEST_ASSERT_FALSE(s.store); // until reboot
  TEST_ASSERT_TRUE(s.forward);
  TEST_ASSERT_TRUE(s.ack);
  TEST_ASSERT_FALSE(s.divide);
  TEST_ASSERT_EQUAL(10, s.floats);
  TEST_ASSERT_EQUAL_FLOAT(0.6f, s.v[0]); // brake
  TEST_ASSERT_EQUAL_FLOAT(0.4f, s.v[1]); // motor
  // everything the profile does not own goes back as the VESC reported it
  TEST_ASSERT_EQUAL_FLOAT(-100000.0f, s.v[2]);
  TEST_ASSERT_EQUAL_FLOAT(100000.0f, s.v[3]);
  TEST_ASSERT_EQUAL_FLOAT(0.005f, s.v[4]);
  TEST_ASSERT_EQUAL_FLOAT(0.95f, s.v[5]);
  TEST_ASSERT_EQUAL_FLOAT(-1500000.0f, s.v[6]);
  TEST_ASSERT_EQUAL_FLOAT(1500000.0f, s.v[7]);
  TEST_ASSERT_EQUAL_FLOAT(-60.0f, s.v[8]);
  TEST_ASSERT_EQUAL_FLOAT(80.0f, s.v[9]);
  TEST_ASSERT_TRUE(rig.sw.busy());

  rig.feed(ack());
  rig.client.poll();
  out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(91, out[0][0]); // read back
  McconfTemp now = baseLimits();
  now.currentMaxScale = 0.4f;
  now.currentMinScale = 0.6f;
  rig.feed(mcconfTempPayload(now));
  rig.client.poll();

  TEST_ASSERT_FALSE(rig.sw.busy());
  TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::DONE, rig.sw.outcome());
  TEST_ASSERT_FALSE(rig.sw.lastWasStore());
  TEST_ASSERT_EQUAL_UINT32(1, rig.sw.finished());
  TEST_ASSERT_TRUE(rig.sw.liveMatches(eco));
  TEST_ASSERT_FALSE(rig.sw.liveMatches(profileFromPercent(100, 100)));
}

void test_set_refuses_a_second_apply_while_busy()
{
  Rig rig;
  TEST_ASSERT_TRUE(rig.sw.set(profileFromPercent(40, 60)));
  TEST_ASSERT_FALSE(rig.sw.set(profileFromPercent(70, 70)));
  TEST_ASSERT_EQUAL(ProfileSwitcher::StoreRequest::BUSY, rig.sw.store(profileFromPercent(70, 70)));
}

void test_store_needs_a_second_tap_for_the_same_profile()
{
  Rig rig;
  const Profile sport = profileFromPercent(85, 100);
  TEST_ASSERT_EQUAL(ProfileSwitcher::StoreRequest::ARMED, rig.sw.store(sport));
  TEST_ASSERT_TRUE(rig.sw.armedFor(sport));
  TEST_ASSERT_FALSE(rig.sw.busy());
  rig.client.poll();
  TEST_ASSERT_TRUE(rig.sent().empty()); // the first tap writes nothing, not even a read

  g_now += 500;
  TEST_ASSERT_EQUAL(ProfileSwitcher::StoreRequest::STARTED, rig.sw.store(sport));
  TEST_ASSERT_FALSE(rig.sw.armedFor(sport));
  rig.client.poll();
  auto out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  rig.feed(mcconfTempPayload(baseLimits()));
  rig.client.poll();
  out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_TRUE(readSet(out[0]).store);
}

void test_store_arming_expires_and_does_not_carry_to_another_profile()
{
  Rig rig;
  const Profile sport = profileFromPercent(85, 100);
  const Profile eco = profileFromPercent(40, 60);
  TEST_ASSERT_EQUAL(ProfileSwitcher::StoreRequest::ARMED, rig.sw.store(sport));
  // another profile: arms that one instead, writes nothing
  TEST_ASSERT_EQUAL(ProfileSwitcher::StoreRequest::ARMED, rig.sw.store(eco));
  TEST_ASSERT_FALSE(rig.sw.armedFor(sport));
  TEST_ASSERT_TRUE(rig.sw.armedFor(eco));
  // too late: arms again
  g_now += 3001;
  TEST_ASSERT_EQUAL(ProfileSwitcher::StoreRequest::ARMED, rig.sw.store(eco));
  rig.client.poll();
  TEST_ASSERT_TRUE(rig.sent().empty());
  // the time out also clears the armed state on a tick
  g_now += 3001;
  rig.tick();
  TEST_ASSERT_FALSE(rig.sw.armedFor(eco));
}

void test_set_clears_arming_so_a_stale_tap_cannot_store()
{
  Rig rig;
  const Profile sport = profileFromPercent(85, 100);
  rig.sw.store(sport);
  TEST_ASSERT_TRUE(rig.sw.set(sport));
  TEST_ASSERT_FALSE(rig.sw.armedFor(sport));
}

void test_apply_reports_mismatch_when_the_read_back_differs()
{
  Rig rig;
  TEST_ASSERT_TRUE(rig.sw.set(profileFromPercent(40, 60)));
  // the VESC acknowledges but still runs the old limits
  answerApply(rig, baseLimits(), 1.0f, 1.0f);
  TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::MISMATCH, rig.sw.outcome());
  TEST_ASSERT_EQUAL_UINT32(1, rig.sw.finished());
  TEST_ASSERT_FALSE(rig.sw.busy());
}

void test_apply_fails_with_no_reply_at_each_step()
{
  {
    Rig rig; // no answer to the read
    rig.sw.set(profileFromPercent(40, 60));
    rig.client.poll();
    rig.sent();
    g_now += 300;
    rig.client.poll();
    TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::NO_REPLY, rig.sw.outcome());
    TEST_ASSERT_FALSE(rig.sw.busy());
    // nothing was written
    TEST_ASSERT_TRUE(rig.sent().empty());
  }
  {
    Rig rig; // read answered, the write never acknowledged
    rig.sw.set(profileFromPercent(40, 60));
    rig.client.poll();
    rig.sent();
    rig.feed(mcconfTempPayload(baseLimits()));
    rig.client.poll();
    TEST_ASSERT_EQUAL(1, rig.sent().size());
    g_now += 1499;
    rig.client.poll();
    TEST_ASSERT_TRUE(rig.sw.busy());
    g_now += 1;
    rig.client.poll();
    TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::NO_REPLY, rig.sw.outcome());
    TEST_ASSERT_FALSE(rig.sw.busy());
  }
  {
    Rig rig; // written, but the read back never comes
    rig.sw.set(profileFromPercent(40, 60));
    rig.client.poll();
    rig.sent();
    rig.feed(mcconfTempPayload(baseLimits()));
    rig.client.poll();
    rig.sent();
    rig.feed(ack());
    rig.client.poll();
    rig.sent();
    g_now += 300;
    rig.client.poll();
    TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::NO_REPLY, rig.sw.outcome());
  }
}

void test_apply_refuses_a_reply_that_is_not_a_limit_set()
{
  Rig rig;
  rig.sw.set(profileFromPercent(40, 60));
  rig.client.poll();
  rig.sent();
  McconfTemp bad = baseLimits();
  bad.currentMaxScale = 9.0f;
  rig.feed(mcconfTempPayload(bad));
  rig.client.poll();
  TEST_ASSERT_EQUAL(ProfileSwitcher::Outcome::BAD_REPLY, rig.sw.outcome());
  TEST_ASSERT_TRUE(rig.sent().empty()); // nothing is written on top of values that look wrong
}

void test_apply_forwards_through_a_can_id()
{
  Rig rig;
  rig.client.setCanId(12);
  rig.sw.set(profileFromPercent(40, 60));
  rig.client.poll();
  const auto out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(Command::FORWARD_CAN), out[0][0]);
  TEST_ASSERT_EQUAL_UINT8(12, out[0][1]);
  TEST_ASSERT_EQUAL_UINT8(91, out[0][2]);
}

// ---------- Polling ----------

void test_polls_the_live_limits_on_link_up_and_then_every_interval()
{
  Rig rig;
  rig.tick(false);
  TEST_ASSERT_TRUE(rig.sent().empty()); // no link: nothing sent

  rig.tick(true);
  auto out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(91, out[0][0]); // only ever a read
  McconfTemp m = baseLimits();
  m.currentMaxScale = 0.4f;
  m.currentMinScale = 0.6f;
  rig.feed(mcconfTempPayload(m));
  rig.tick(true);
  TEST_ASSERT_TRUE(rig.sw.hasLive());
  TEST_ASSERT_EQUAL_UINT32(1, rig.sw.liveSequence());
  TEST_ASSERT_TRUE(rig.sw.liveMatches(profileFromPercent(40, 60)));
  TEST_ASSERT_FALSE(rig.sw.busy());

  g_now += 14999;
  rig.tick(true);
  TEST_ASSERT_TRUE(rig.sent().empty());
  g_now += 1;
  rig.tick(true);
  TEST_ASSERT_EQUAL(1, rig.sent().size());
}

void test_forgets_the_live_limits_when_the_link_drops_and_reads_again_on_return()
{
  Rig rig;
  rig.tick(true);
  rig.sent();
  rig.feed(mcconfTempPayload(baseLimits()));
  rig.tick(true);
  TEST_ASSERT_TRUE(rig.sw.hasLive());

  rig.tick(false);
  TEST_ASSERT_FALSE(rig.sw.hasLive());
  TEST_ASSERT_FALSE(rig.sw.liveMatches(profileFromPercent(100, 100)));
  g_now += 10;
  rig.tick(true);
  TEST_ASSERT_EQUAL(1, rig.sent().size()); // at once, not after the interval
}

void test_stops_asking_a_vesc_that_never_answers_until_the_link_returns()
{
  Rig rig;
  for (int attempt = 0; attempt < 3; attempt++) {
    rig.tick(true);
    TEST_ASSERT_EQUAL(1, rig.sent().size());
    g_now += 300;
    rig.tick(true); // timeout
    g_now += 5000; // retry wait
  }
  rig.tick(true);
  TEST_ASSERT_TRUE(rig.sent().empty());
  g_now += 60000;
  rig.tick(true);
  TEST_ASSERT_TRUE(rig.sent().empty());

  rig.tick(false);
  rig.tick(true);
  TEST_ASSERT_EQUAL(1, rig.sent().size());
}

void test_a_poll_in_flight_becomes_the_applys_read()
{
  Rig rig;
  rig.tick(true);
  TEST_ASSERT_EQUAL(1, rig.sent().size());
  TEST_ASSERT_TRUE(rig.sw.set(profileFromPercent(40, 60)));
  rig.client.poll();
  TEST_ASSERT_TRUE(rig.sent().empty()); // no second read: the one in flight serves
  rig.feed(mcconfTempPayload(baseLimits()));
  rig.client.poll();
  const auto out = rig.sent();
  TEST_ASSERT_EQUAL(1, out.size());
  TEST_ASSERT_EQUAL_UINT8(48, out[0][0]);
}

int main(int, char**)
{
  UNITY_BEGIN();
  RUN_TEST(test_float32_auto_round_trips_and_matches_firmware_buffer);
  RUN_TEST(test_float32_auto_refuses_short_input_and_writes_zero_for_non_numbers);
  RUN_TEST(test_parse_mcconf_temp_reads_every_limit);
  RUN_TEST(test_parse_mcconf_temp_of_older_firmware_has_no_battery_limits);
  RUN_TEST(test_parse_mcconf_temp_refuses_short_wrong_and_implausible_replies);
  RUN_TEST(test_encode_set_mcconf_temp_matches_firmware_layout);
  RUN_TEST(test_profile_from_percent_clamps);
  RUN_TEST(test_set_reads_writes_without_store_and_verifies);
  RUN_TEST(test_set_refuses_a_second_apply_while_busy);
  RUN_TEST(test_store_needs_a_second_tap_for_the_same_profile);
  RUN_TEST(test_store_arming_expires_and_does_not_carry_to_another_profile);
  RUN_TEST(test_set_clears_arming_so_a_stale_tap_cannot_store);
  RUN_TEST(test_apply_reports_mismatch_when_the_read_back_differs);
  RUN_TEST(test_apply_fails_with_no_reply_at_each_step);
  RUN_TEST(test_apply_refuses_a_reply_that_is_not_a_limit_set);
  RUN_TEST(test_apply_forwards_through_a_can_id);
  RUN_TEST(test_polls_the_live_limits_on_link_up_and_then_every_interval);
  RUN_TEST(test_forgets_the_live_limits_when_the_link_drops_and_reads_again_on_return);
  RUN_TEST(test_stops_asking_a_vesc_that_never_answers_until_the_link_returns);
  RUN_TEST(test_a_poll_in_flight_becomes_the_applys_read);
  return UNITY_END();
}
