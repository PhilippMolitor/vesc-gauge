#include "bms_view.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace dash {

namespace {

float finite(float v) noexcept
{
  return std::isfinite(v) ? v : 0.0f;
}

int roundInt(float v, int lo, int hi) noexcept
{
  const float r = std::round(finite(v));
  if (r <= static_cast<float>(lo))
    return lo;
  if (r >= static_cast<float>(hi))
    return hi;
  return static_cast<int>(r);
}

int toMv(float v) noexcept
{
  float x = finite(v);
  if (x < 0.0f)
    x = 0.0f;
  if (x > 10.0f)
    x = 10.0f;
  return static_cast<int>(std::lround(x * 1000.0f));
}

// A BMS's status text is any bytes: keep printable ASCII, turn the rest into '?', and cut it short.
void cleanStatus(const char* in, size_t inSize, char* out, size_t outSize) noexcept
{
  size_t n = 0;
  for (size_t i = 0; i < inSize && in[i] != '\0' && n + 1 < outSize; i++) {
    const unsigned char c = static_cast<unsigned char>(in[i]);
    out[n++] = (c >= 0x20 && c <= 0x7e) ? static_cast<char>(c) : '?';
  }
  out[n] = '\0';
}

}

BmsView computeBms(const BmsInput& in) noexcept
{
  BmsView v;
  if (!in.present) {
    // The page is always there: with no BMS it shows dashes and a note
    char* const tiles[] = { v.pack, v.amps, v.soc, v.soh, v.cellMin, v.cellMax, v.delta, v.hot, v.bal };
    for (char* tile : tiles)
      std::strcpy(tile, "--");
    std::strcpy(v.status, "NO BMS");
    return v;
  }
  v.present = true;

  const size_t n = in.cellCount > BMS_VIEW_MAX_CELLS ? BMS_VIEW_MAX_CELLS : in.cellCount;
  v.cellCount = static_cast<uint8_t>(n);
  v.balancing = in.balancing;
  int lo = 0, hi = 0;
  for (size_t i = 0; i < n; i++) {
    const int mv = toMv(in.cellV[i]);
    v.cellMv[i] = static_cast<uint16_t>(mv);
    if (i == 0 || mv < lo)
      lo = mv;
    if (i == 0 || mv > hi)
      hi = mv;
    if (i < 64 && ((in.balancing >> i) & 1u))
      v.balancingCount++;
  }
  v.minMv = lo;
  v.maxMv = hi;
  v.deltaMv = n > 0 ? hi - lo : 0;
  v.uneven = n > 0 && v.deltaMv >= BMS_UNEVEN_MV;
  v.minState = v.uneven ? 2 : 0;
  v.deltaState = v.uneven ? 1 : 0;
  v.balState = v.balancingCount > 0 ? 3 : 0;

  std::snprintf(v.pack, sizeof v.pack, "%.1f", static_cast<double>(finite(in.packV)));
  std::snprintf(v.amps, sizeof v.amps, "%.1f", static_cast<double>(finite(in.currentA)));
  if (in.hasSoc) {
    std::snprintf(v.soc, sizeof v.soc, "%d", roundInt(finite(in.soc) * 100.0f, 0, 100));
    std::snprintf(v.soh, sizeof v.soh, "%d", roundInt(finite(in.soh) * 100.0f, 0, 100));
  } else {
    std::snprintf(v.soc, sizeof v.soc, "--");
    std::snprintf(v.soh, sizeof v.soh, "--");
  }
  if (n > 0) {
    std::snprintf(v.cellMin, sizeof v.cellMin, "%d.%03d", lo / 1000, lo % 1000);
    std::snprintf(v.cellMax, sizeof v.cellMax, "%d.%03d", hi / 1000, hi % 1000);
    std::snprintf(v.delta, sizeof v.delta, "%d", v.deltaMv);
    std::snprintf(v.cells, sizeof v.cells, "%u", static_cast<unsigned>(n));
    std::snprintf(v.range, sizeof v.range, "%u CELLS \xC2\xB7 %d-%d MV", static_cast<unsigned>(n), lo, hi);
  } else {
    std::snprintf(v.cellMin, sizeof v.cellMin, "--");
    std::snprintf(v.cellMax, sizeof v.cellMax, "--");
    std::snprintf(v.delta, sizeof v.delta, "--");
    std::snprintf(v.cells, sizeof v.cells, "0");
    std::snprintf(v.range, sizeof v.range, "NO CELL DATA");
  }
  std::snprintf(v.hot, sizeof v.hot, "%d\xC2\xB0", roundInt(in.tempMaxCell, -99, 999));
  std::snprintf(v.bal, sizeof v.bal, "%d", v.balancingCount);

  const size_t t = in.tempCount > BMS_VIEW_MAX_TEMPS ? BMS_VIEW_MAX_TEMPS : in.tempCount;
  size_t len = 0;
  v.temps[0] = '\0';
  for (size_t i = 0; i < t; i++) {
    const int c = roundInt(in.temps[i], -99, 999);
    const int w = std::snprintf(v.temps + len, sizeof v.temps - len, i == 0 ? "T %d\xC2\xB0" : " %d\xC2\xB0", c);
    if (w < 0 || static_cast<size_t>(w) >= sizeof v.temps - len)
      break;
    len += static_cast<size_t>(w);
  }

  char text[48];
  cleanStatus(in.status, sizeof in.status, text, sizeof text);
  if (text[0] != '\0')
    std::snprintf(v.status, sizeof v.status, "BMS %u \xC2\xB7 %.30s", static_cast<unsigned>(in.canId), text);
  else
    std::snprintf(v.status, sizeof v.status, "BMS %u", static_cast<unsigned>(in.canId));
  return v;
}

bool sameBms(const BmsView& a, const BmsView& b) noexcept
{
  if (a.present != b.present || a.cellCount != b.cellCount || a.balancing != b.balancing || a.minMv != b.minMv
    || a.maxMv != b.maxMv || a.deltaMv != b.deltaMv || a.balancingCount != b.balancingCount || a.uneven != b.uneven
    || a.minState != b.minState || a.deltaState != b.deltaState || a.balState != b.balState)
    return false;
  if (std::memcmp(a.cellMv, b.cellMv, sizeof(uint16_t) * a.cellCount) != 0)
    return false;
  return std::strcmp(a.pack, b.pack) == 0 && std::strcmp(a.amps, b.amps) == 0 && std::strcmp(a.soc, b.soc) == 0
    && std::strcmp(a.soh, b.soh) == 0 && std::strcmp(a.cellMin, b.cellMin) == 0 && std::strcmp(a.cellMax, b.cellMax) == 0
    && std::strcmp(a.delta, b.delta) == 0 && std::strcmp(a.hot, b.hot) == 0 && std::strcmp(a.bal, b.bal) == 0
    && std::strcmp(a.cells, b.cells) == 0 && std::strcmp(a.range, b.range) == 0 && std::strcmp(a.temps, b.temps) == 0
    && std::strcmp(a.status, b.status) == 0;
}

int bmsBarPx(int mv, int lo, int hi, int maxPx) noexcept
{
  if (maxPx <= BMS_BAR_MIN_PX || hi <= lo)
    return maxPx;
  if (mv <= lo)
    return BMS_BAR_MIN_PX;
  if (mv >= hi)
    return maxPx;
  return BMS_BAR_MIN_PX + static_cast<int>(static_cast<int64_t>(mv - lo) * (maxPx - BMS_BAR_MIN_PX) / (hi - lo));
}

}
