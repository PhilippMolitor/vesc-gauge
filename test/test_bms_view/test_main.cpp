#include <cmath>
#include <cstring>
#include <limits>

#include <unity.h>

#include "logic/dashboard/bms_view.h"

using namespace dash;

void setUp() { }
void tearDown() { }

static BmsInput pack20()
{
  BmsInput in;
  in.present = true;
  in.packV = 71.43f;
  in.currentA = 29.44f;
  in.hasSoc = true;
  in.soc = 0.724f;
  in.soh = 0.98f;
  in.cellCount = 20;
  for (int i = 0; i < 20; i++)
    in.cellV[i] = 3.570f + 0.001f * static_cast<float>(i % 5);
  in.tempCount = 4;
  in.temps[0] = 27.2f;
  in.temps[1] = 28.0f;
  in.temps[2] = 29.4f;
  in.temps[3] = 28.4f;
  in.tempMaxCell = 29.4f;
  in.canId = 10;
  std::strcpy(in.status, "OK");
  return in;
}

void test_absent_bms_shows_dashes_and_a_note()
{
  BmsInput in = pack20();
  in.present = false;
  const BmsView v = computeBms(in);
  TEST_ASSERT_FALSE(v.present);
  TEST_ASSERT_EQUAL(0, v.cellCount);
  TEST_ASSERT_EQUAL_STRING("--", v.pack);
  TEST_ASSERT_EQUAL_STRING("--", v.amps);
  TEST_ASSERT_EQUAL_STRING("--", v.soc);
  TEST_ASSERT_EQUAL_STRING("--", v.soh);
  TEST_ASSERT_EQUAL_STRING("--", v.cellMin);
  TEST_ASSERT_EQUAL_STRING("--", v.cellMax);
  TEST_ASSERT_EQUAL_STRING("--", v.delta);
  TEST_ASSERT_EQUAL_STRING("--", v.hot);
  TEST_ASSERT_EQUAL_STRING("--", v.bal);
  TEST_ASSERT_EQUAL_STRING("NO BMS", v.status);
  TEST_ASSERT_EQUAL_STRING("", v.cells);
}

void test_tiles_are_formatted()
{
  const BmsView v = computeBms(pack20());
  TEST_ASSERT_TRUE(v.present);
  TEST_ASSERT_EQUAL_STRING("71.4", v.pack);
  TEST_ASSERT_EQUAL_STRING("29.4", v.amps);
  TEST_ASSERT_EQUAL_STRING("72", v.soc);
  TEST_ASSERT_EQUAL_STRING("98", v.soh);
  TEST_ASSERT_EQUAL_STRING("3.570", v.cellMin);
  TEST_ASSERT_EQUAL_STRING("3.574", v.cellMax);
  TEST_ASSERT_EQUAL_STRING("4", v.delta);
  TEST_ASSERT_EQUAL_STRING("29\xC2\xB0", v.hot);
  TEST_ASSERT_EQUAL_STRING("20", v.cells);
  TEST_ASSERT_EQUAL_STRING("20 CELLS \xC2\xB7 3570-3574 MV", v.range);
  TEST_ASSERT_EQUAL_STRING("T 27\xC2\xB0 28\xC2\xB0 29\xC2\xB0 28\xC2\xB0", v.temps);
  TEST_ASSERT_EQUAL_STRING("BMS 10 \xC2\xB7 OK", v.status);
}

void test_unknown_soc_shows_dashes()
{
  BmsInput in = pack20();
  in.hasSoc = false;
  const BmsView v = computeBms(in);
  TEST_ASSERT_EQUAL_STRING("--", v.soc);
  TEST_ASSERT_EQUAL_STRING("--", v.soh);
}

void test_even_pack_has_no_warning_states()
{
  const BmsView v = computeBms(pack20());
  TEST_ASSERT_FALSE(v.uneven);
  TEST_ASSERT_EQUAL(0, v.minState);
  TEST_ASSERT_EQUAL(0, v.deltaState);
  TEST_ASSERT_EQUAL(0, v.balState);
}

void test_a_weak_cell_marks_the_pack_uneven()
{
  BmsInput in = pack20();
  in.cellV[7] = 3.524f; // 50 mV below the highest cell, 3.574
  const BmsView v = computeBms(in);
  TEST_ASSERT_EQUAL(50, v.deltaMv);
  TEST_ASSERT_TRUE(v.uneven);
  TEST_ASSERT_EQUAL(2, v.minState);
  TEST_ASSERT_EQUAL(1, v.deltaState);
  in.cellV[7] = 3.525f; // 49 mV: still even
  TEST_ASSERT_FALSE(computeBms(in).uneven);
}

void test_balancing_cells_are_counted_and_only_the_cells_present()
{
  BmsInput in = pack20();
  in.balancing = (1ull << 6) | (1ull << 13) | (1ull << 40); // 40 is past the 20 cells
  const BmsView v = computeBms(in);
  TEST_ASSERT_EQUAL(2, v.balancingCount);
  TEST_ASSERT_EQUAL(3, v.balState);
  TEST_ASSERT_EQUAL_STRING("2", v.bal);
}

void test_hostile_input_is_bounded()
{
  BmsInput in = pack20();
  in.cellCount = 255;
  in.cellV[0] = std::numeric_limits<float>::quiet_NaN();
  in.cellV[1] = 1e9f;
  in.cellV[2] = -5.0f;
  in.packV = std::numeric_limits<float>::infinity();
  in.tempCount = 200;
  in.tempMaxCell = std::numeric_limits<float>::quiet_NaN();
  std::memset(in.status, 0xff, sizeof in.status); // no terminator, not text
  const BmsView v = computeBms(in);
  TEST_ASSERT_EQUAL(BMS_VIEW_MAX_CELLS, v.cellCount);
  TEST_ASSERT_EQUAL(0, v.cellMv[0]);
  TEST_ASSERT_EQUAL(10000, v.cellMv[1]);
  TEST_ASSERT_EQUAL(0, v.cellMv[2]);
  TEST_ASSERT_EQUAL_STRING("0.0", v.pack);
  TEST_ASSERT_EQUAL_STRING("0\xC2\xB0", v.hot);
  TEST_ASSERT_TRUE(std::strlen(v.temps) < sizeof v.temps);
  TEST_ASSERT_TRUE(std::strlen(v.status) < sizeof v.status);
  TEST_ASSERT_NOT_NULL(std::strchr(v.status, '?'));
}

void test_no_cells_reads_as_no_data()
{
  BmsInput in = pack20();
  in.cellCount = 0;
  const BmsView v = computeBms(in);
  TEST_ASSERT_EQUAL_STRING("--", v.cellMin);
  TEST_ASSERT_EQUAL_STRING("NO CELL DATA", v.range);
  TEST_ASSERT_FALSE(v.uneven);
  TEST_ASSERT_EQUAL(0, v.deltaMv);
}

void test_status_is_left_out_when_the_bms_sends_none()
{
  BmsInput in = pack20();
  in.status[0] = '\0';
  TEST_ASSERT_EQUAL_STRING("BMS 10", computeBms(in).status);
}

void test_same_view_compares_equal_and_a_change_does_not()
{
  const BmsView a = computeBms(pack20());
  BmsView b = computeBms(pack20());
  TEST_ASSERT_TRUE(sameBms(a, b));
  BmsInput in = pack20();
  in.cellV[3] += 0.001f;
  b = computeBms(in);
  TEST_ASSERT_FALSE(sameBms(a, b));
}

void test_bar_height_scale()
{
  TEST_ASSERT_EQUAL(BMS_BAR_MIN_PX, bmsBarPx(3560, 3560, 3582, 80));
  TEST_ASSERT_EQUAL(80, bmsBarPx(3582, 3560, 3582, 80));
  TEST_ASSERT_EQUAL(BMS_BAR_MIN_PX, bmsBarPx(3000, 3560, 3582, 80)); // below the scale
  TEST_ASSERT_EQUAL(80, bmsBarPx(4000, 3560, 3582, 80)); // above it
  TEST_ASSERT_EQUAL(46, bmsBarPx(3571, 3560, 3582, 80)); // half way: 12 + 11 * 68 / 22
  TEST_ASSERT_EQUAL(80, bmsBarPx(3570, 3570, 3570, 80)); // flat scale
}

int main(int, char**)
{
  UNITY_BEGIN();
  RUN_TEST(test_absent_bms_shows_dashes_and_a_note);
  RUN_TEST(test_tiles_are_formatted);
  RUN_TEST(test_unknown_soc_shows_dashes);
  RUN_TEST(test_even_pack_has_no_warning_states);
  RUN_TEST(test_a_weak_cell_marks_the_pack_uneven);
  RUN_TEST(test_balancing_cells_are_counted_and_only_the_cells_present);
  RUN_TEST(test_hostile_input_is_bounded);
  RUN_TEST(test_no_cells_reads_as_no_data);
  RUN_TEST(test_status_is_left_out_when_the_bms_sends_none);
  RUN_TEST(test_same_view_compares_equal_and_a_change_does_not);
  RUN_TEST(test_bar_height_scale);
  return UNITY_END();
}
