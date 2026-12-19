#pragma once

// Run-length coding of RGB565 pictures, one row at a time, for the swipe cache (docs/rendering.md, Swipe cache).
// A gauge page is mostly flat colour, so a page packs to a few percent of its 460 KB, and the picture a swipe shows
// is read from that small copy instead of a full-size one in PSRAM.
// Headless: no LVGL or ESP-IDF include, so it is tested natively.
//
// A row is a series of 16-bit words. A header word with bit 15 set is a run: its low 15 bits plus one pixels
// follow as the one pixel word after the header. A header with bit 15 clear is a literal: its value plus one
// pixel words follow. Every row is coded alone and starts at its own word offset, so any rows and any window of
// a row can be read without the rest.

#include <cstddef>
#include <cstdint>

namespace rle565 {

constexpr uint16_t RUN_FLAG = 0x8000;
constexpr int MAX_TOKEN_PIXELS = 0x7FFF; // a literal or a run covers at most this many pixels
constexpr int MIN_RUN = 3; // shorter repeats cost more as a run than inside a literal

// Codes `height` rows of `width` pixels, `stride` pixels apart, into `out` (`capacity` words).
// `rowStart` gets height + 1 word offsets: row y is out[rowStart[y]] to out[rowStart[y + 1]].
// Returns the words used, or 0 when the picture does not fit or the arguments are not usable.
inline size_t encode(const uint16_t* px, int width, int height, int stride, uint16_t* out, size_t capacity,
    uint32_t* rowStart)
{
  if (!px || !out || !rowStart || width <= 0 || height <= 0 || stride < width || width > MAX_TOKEN_PIXELS)
    return 0;
  size_t used = 0;
  for (int y = 0; y < height; y++) {
    rowStart[y] = static_cast<uint32_t>(used);
    const uint16_t* row = px + static_cast<size_t>(y) * static_cast<size_t>(stride);
    int x = 0;
    while (x < width) {
      int run = 1;
      while (x + run < width && row[x + run] == row[x])
        run++;
      if (run >= MIN_RUN) {
        if (used + 2 > capacity)
          return 0;
        out[used++] = static_cast<uint16_t>(RUN_FLAG | (run - 1));
        out[used++] = row[x];
        x += run;
        continue;
      }
      // A literal goes on until the next run of MIN_RUN or more begins
      int n = run;
      while (x + n < width) {
        int ahead = 1;
        while (ahead < MIN_RUN && x + n + ahead < width && row[x + n + ahead] == row[x + n])
          ahead++;
        if (ahead >= MIN_RUN)
          break;
        n += ahead;
      }
      if (x + n > width)
        n = width - x;
      if (used + 1 + static_cast<size_t>(n) > capacity)
        return 0;
      out[used++] = static_cast<uint16_t>(n - 1);
      for (int i = 0; i < n; i++)
        out[used++] = row[x + i];
      x += n;
    }
  }
  rowStart[height] = static_cast<uint32_t>(used);
  return used;
}

// Writes pixels x1 to x2 (inclusive) of row y to `dst`. False when the arguments are out of range or the coded
// row is damaged; `dst` may be partly written then.
inline bool decodeRow(const uint16_t* data, size_t words, const uint32_t* rowStart, int width, int height, int y,
    int x1, int x2, uint16_t* dst)
{
  if (!data || !rowStart || !dst || y < 0 || y >= height || x1 < 0 || x2 >= width || x1 > x2)
    return false;
  size_t pos = rowStart[y];
  const size_t end = rowStart[y + 1];
  if (pos > end || end > words)
    return false;
  int x = 0;
  while (x <= x2) {
    if (pos >= end)
      return false;
    const uint16_t head = data[pos++];
    if (head & RUN_FLAG) {
      const int count = (head & MAX_TOKEN_PIXELS) + 1;
      if (pos >= end)
        return false;
      const uint16_t value = data[pos++];
      const int from = x > x1 ? x : x1;
      int to = x + count - 1;
      if (to > x2)
        to = x2;
      for (int i = from; i <= to; i++)
        dst[i - x1] = value;
      x += count;
    } else {
      const int count = head + 1;
      if (pos + static_cast<size_t>(count) > end)
        return false;
      const int from = x > x1 ? x : x1;
      int to = x + count - 1;
      if (to > x2)
        to = x2;
      for (int i = from; i <= to; i++)
        dst[i - x1] = data[pos + static_cast<size_t>(i - x)];
      pos += static_cast<size_t>(count);
      x += count;
    }
  }
  return true;
}

}
