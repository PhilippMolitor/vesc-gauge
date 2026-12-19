#pragma once

// Turns the VESC BMS values into what the BMS stats page shows (docs/ui.md, BMS page): text for the nine
// tiles, the cell bars and the colour states. Headless: no LVGL, Arduino or VESC include, so the rules are
// tested natively. The glue in src/ui_bindings/ fills BmsInput from vesc::BmsValues and draws a BmsView.

#include <cstddef>
#include <cstdint>

namespace dash {

constexpr size_t BMS_VIEW_MAX_CELLS = 50; // as vesc::BMS_MAX_CELLS
constexpr size_t BMS_VIEW_MAX_TEMPS = 6; // sensor temperatures that fit on one line
// A pack whose cells differ by this much or more counts as uneven: the lowest cell and the spread turn red and amber.
constexpr int BMS_UNEVEN_MV = 50;
// The bars span the lowest cell minus BMS_BAR_BELOW_MV to the highest plus BMS_BAR_ABOVE_MV, so small spreads show.
constexpr int BMS_BAR_BELOW_MV = 10;
constexpr int BMS_BAR_ABOVE_MV = 2;
// A bar is never shorter than this many pixels, so an empty-looking cell is still a cell.
constexpr int BMS_BAR_MIN_PX = 12;

struct BmsInput {
  bool present { false }; // a BMS answers with fresh values (vesc::Telemetry::bmsActive)
  float packV { 0 };
  float currentA { 0 }; // positive while discharging
  bool hasSoc { false };
  float soc { 0 }; // 0 to 1
  float soh { 0 }; // 0 to 1
  uint8_t cellCount { 0 };
  float cellV[BMS_VIEW_MAX_CELLS] {};
  uint64_t balancing { 0 }; // bit n set: cell n is balancing
  uint8_t tempCount { 0 };
  float temps[BMS_VIEW_MAX_TEMPS] {}; // the first sensors, in °C
  float tempMaxCell { 0 }; // °C
  uint8_t canId { 255 };
  char status[48] {}; // the BMS's own status text, any bytes
};

// The colour state of a tile, as the stat_cell_flag component reads it: 0 normal, 1 amber, 2 red, 3 cyan.
struct BmsView {
  bool present { false };
  uint8_t cellCount { 0 };
  uint16_t cellMv[BMS_VIEW_MAX_CELLS] {};
  uint64_t balancing { 0 };
  int minMv { 0 };
  int maxMv { 0 };
  int deltaMv { 0 };
  int balancingCount { 0 };
  bool uneven { false };
  int minState { 0 }; // 2 while uneven
  int deltaState { 0 }; // 1 while uneven
  int balState { 0 }; // 3 while any cell balances
  // Text of the tiles and the lines under the bars. Always terminated.
  char pack[12] {};
  char amps[12] {};
  char soc[8] {};
  char soh[8] {};
  char cellMin[12] {};
  char cellMax[12] {};
  char delta[8] {};
  char hot[8] {};
  char bal[8] {};
  char cells[8] {};
  char range[40] {};
  char temps[40] {};
  char status[48] {};
};

// Pure: same input, same output. Non-finite values count as 0, cell voltages are clamped to 0 to 10 V, and the
// cell count to BMS_VIEW_MAX_CELLS. An input that is not present gives a view with present false, dashes in the
// tiles and "NO BMS" as the status: the page is always there.
BmsView computeBms(const BmsInput& in) noexcept;

// True when both views would draw and write the same.
bool sameBms(const BmsView& a, const BmsView& b) noexcept;

// Height in pixels of the bar of a cell at mv, in a track maxPx tall, for the scale lo to hi.
// BMS_BAR_MIN_PX at lo, maxPx at hi, clamped to that range; a flat scale (hi <= lo) gives maxPx.
int bmsBarPx(int mv, int lo, int hi, int maxPx) noexcept;

}
