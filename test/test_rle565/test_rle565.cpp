#include <unity.h>

#include <cstdint>
#include <cstring>
#include <vector>

#include "logic/utils/rle565.h"

void setUp() { }
void tearDown() { }

static std::vector<uint16_t> picture(int w, int h, uint32_t seed, int style)
{
  std::vector<uint16_t> px(static_cast<size_t>(w) * h);
  uint32_t s = seed;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      s = s * 1664525u + 1013904223u;
      uint16_t v = 0;
      if (style == 0) // noise
        v = static_cast<uint16_t>(s >> 16);
      else if (style == 1) // mostly flat with a few blobs
        v = ((x / 40 + y / 40) % 5 == 0) ? static_cast<uint16_t>(0xF800 + (s >> 29)) : 0;
      else if (style == 2) // two-pixel repeats, the awkward size for the coder
        v = static_cast<uint16_t>((x / 2) * 7 + y);
      else // vertical stripes
        v = static_cast<uint16_t>(x & 1 ? 0xFFFF : 0);
      px[static_cast<size_t>(y) * w + x] = v;
    }
  }
  return px;
}

static void roundtrip(int w, int h, int style)
{
  const auto px = picture(w, h, 7u + static_cast<uint32_t>(style), style);
  std::vector<uint16_t> coded(static_cast<size_t>(w) * h * 2 + 8);
  std::vector<uint32_t> rows(static_cast<size_t>(h) + 1);
  const size_t used = rle565::encode(px.data(), w, h, w, coded.data(), coded.size(), rows.data());
  TEST_ASSERT_GREATER_THAN(0, used);
  std::vector<uint16_t> row(static_cast<size_t>(w));
  for (int y = 0; y < h; y++) {
    TEST_ASSERT_TRUE(rle565::decodeRow(coded.data(), used, rows.data(), w, h, y, 0, w - 1, row.data()));
    TEST_ASSERT_EQUAL_MEMORY(&px[static_cast<size_t>(y) * w], row.data(), static_cast<size_t>(w) * 2);
  }
}

void test_roundtrip_every_style()
{
  for (int style = 0; style < 4; style++)
    roundtrip(480, 24, style);
}

void test_roundtrip_odd_sizes()
{
  roundtrip(1, 1, 0);
  roundtrip(2, 3, 2);
  roundtrip(3, 3, 1);
  roundtrip(5, 4, 2);
  roundtrip(33, 2, 0);
}

void test_every_window_of_a_row_matches()
{
  const int w = 97, h = 3;
  for (int style = 0; style < 4; style++) {
    const auto px = picture(w, h, 11u, style);
    std::vector<uint16_t> coded(static_cast<size_t>(w) * h * 2 + 8);
    std::vector<uint32_t> rows(h + 1);
    const size_t used = rle565::encode(px.data(), w, h, w, coded.data(), coded.size(), rows.data());
    TEST_ASSERT_GREATER_THAN(0, used);
    std::vector<uint16_t> out(w);
    for (int x1 = 0; x1 < w; x1 += 7) {
      for (int x2 = x1; x2 < w; x2 += 5) {
        TEST_ASSERT_TRUE(rle565::decodeRow(coded.data(), used, rows.data(), w, h, 1, x1, x2, out.data()));
        TEST_ASSERT_EQUAL_MEMORY(&px[static_cast<size_t>(w) + x1], out.data(), static_cast<size_t>(x2 - x1 + 1) * 2);
      }
    }
  }
}

void test_flat_picture_packs_small()
{
  const int w = 480, h = 480;
  std::vector<uint16_t> px(static_cast<size_t>(w) * h, 0);
  std::vector<uint16_t> coded(static_cast<size_t>(w) * h);
  std::vector<uint32_t> rows(h + 1);
  const size_t used = rle565::encode(px.data(), w, h, w, coded.data(), coded.size(), rows.data());
  TEST_ASSERT_EQUAL(static_cast<size_t>(h) * 2, used);
}

void test_noise_never_grows_past_a_word_per_pixel_plus_headers()
{
  const int w = 480, h = 8;
  const auto px = picture(w, h, 3u, 0);
  std::vector<uint16_t> coded(static_cast<size_t>(w + 2) * h);
  std::vector<uint32_t> rows(h + 1);
  const size_t used = rle565::encode(px.data(), w, h, w, coded.data(), coded.size(), rows.data());
  TEST_ASSERT_GREATER_THAN(0, used);
  TEST_ASSERT_LESS_OR_EQUAL(static_cast<size_t>(w + 2) * h, used);
}

void test_encode_reports_a_full_buffer()
{
  const auto px = picture(64, 4, 5u, 0);
  std::vector<uint16_t> coded(10);
  std::vector<uint32_t> rows(5);
  TEST_ASSERT_EQUAL(0, rle565::encode(px.data(), 64, 4, 64, coded.data(), coded.size(), rows.data()));
}

void test_encode_refuses_bad_arguments()
{
  uint16_t px[4] = {};
  uint16_t out[16];
  uint32_t rows[3];
  TEST_ASSERT_EQUAL(0, rle565::encode(nullptr, 2, 2, 2, out, 16, rows));
  TEST_ASSERT_EQUAL(0, rle565::encode(px, 0, 2, 2, out, 16, rows));
  TEST_ASSERT_EQUAL(0, rle565::encode(px, 2, 2, 1, out, 16, rows));
  TEST_ASSERT_EQUAL(0, rle565::encode(px, 2, 2, 2, out, 16, nullptr));
}

void test_decode_survives_damaged_data()
{
  const int w = 40, h = 2;
  const auto px = picture(w, h, 9u, 1);
  std::vector<uint16_t> coded(static_cast<size_t>(w) * h * 2);
  std::vector<uint32_t> rows(h + 1);
  const size_t used = rle565::encode(px.data(), w, h, w, coded.data(), coded.size(), rows.data());
  std::vector<uint16_t> out(w);

  // A run that claims more pixels than the row has is clipped, not overrun
  std::vector<uint16_t> bad(coded.begin(), coded.begin() + static_cast<long>(used));
  bad[rows[0]] = static_cast<uint16_t>(rle565::RUN_FLAG | 0x7FFE);
  TEST_ASSERT_TRUE(rle565::decodeRow(bad.data(), used, rows.data(), w, h, 0, 0, w - 1, out.data()));

  // A literal that runs past its row is refused
  bad = std::vector<uint16_t>(coded.begin(), coded.begin() + static_cast<long>(used));
  bad[rows[0]] = 0x7FFE;
  TEST_ASSERT_FALSE(rle565::decodeRow(bad.data(), used, rows.data(), w, h, 0, 0, w - 1, out.data()));

  // A row that ends early is refused
  TEST_ASSERT_FALSE(rle565::decodeRow(coded.data(), rows[0] + 1, rows.data(), w, h, 0, 0, w - 1, out.data()));

  // Row offsets outside the data are refused
  std::vector<uint32_t> badRows = rows;
  badRows[1] = static_cast<uint32_t>(used + 100);
  TEST_ASSERT_FALSE(rle565::decodeRow(coded.data(), used, badRows.data(), w, h, 0, 0, w - 1, out.data()));

  // Bad windows and rows
  TEST_ASSERT_FALSE(rle565::decodeRow(coded.data(), used, rows.data(), w, h, 0, 5, 4, out.data()));
  TEST_ASSERT_FALSE(rle565::decodeRow(coded.data(), used, rows.data(), w, h, 0, 0, w, out.data()));
  TEST_ASSERT_FALSE(rle565::decodeRow(coded.data(), used, rows.data(), w, h, h, 0, 0, out.data()));
  TEST_ASSERT_FALSE(rle565::decodeRow(coded.data(), used, rows.data(), w, h, -1, 0, 0, out.data()));
}

int main(int, char**)
{
  UNITY_BEGIN();
  RUN_TEST(test_roundtrip_every_style);
  RUN_TEST(test_roundtrip_odd_sizes);
  RUN_TEST(test_every_window_of_a_row_matches);
  RUN_TEST(test_flat_picture_packs_small);
  RUN_TEST(test_noise_never_grows_past_a_word_per_pixel_plus_headers);
  RUN_TEST(test_encode_reports_a_full_buffer);
  RUN_TEST(test_encode_refuses_bad_arguments);
  RUN_TEST(test_decode_survives_damaged_data);
  return UNITY_END();
}
