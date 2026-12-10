#include "dashboard.h"

#include <cmath>

namespace dash {

namespace {

  float finite(float v) noexcept { return std::isfinite(v) ? v : 0.0f; }

  int clampInt(int v, int lo, int hi) noexcept { return v < lo ? lo : (v > hi ? hi : v); }

  // Rounds to the nearest int, saturating instead of overflowing.
  int roundInt(float v) noexcept
  {
    v = finite(v);
    if (v >= 2.0e9f)
      return 2000000000;
    if (v <= -2.0e9f)
      return -2000000000;
    return static_cast<int>(std::lround(v));
  }

  int percentOf(float value, float scale) noexcept
  {
    if (!(scale > 0.0f))
      return 0;
    return clampInt(roundInt(value / scale * 100.0f), 0, 100);
  }

  int tempState(float c, float warn, float max) noexcept
  {
    if (c >= max)
      return 2;
    if (c >= warn)
      return 1;
    return 0;
  }

  float round1(float v) noexcept { return std::round(finite(v) * 10.0f) / 10.0f; }

}

Values compute(const Input& in, const Scales& s) noexcept
{
  Values v;

  const float kmh = std::fabs(finite(in.speedKmh));
  v.speedKmh = std::round(kmh);
  v.speedMs = std::round(kmh / 3.6f);
  v.speedMph = std::round(kmh * 0.621371f);
  v.speedPercent = percentOf(kmh, s.speedKmh);
  v.moving = kmh > MOVING_KMH ? 1 : 0;

  const float powerW = finite(in.batteryPowerW);
  v.powerW = roundInt(powerW);
  v.powerKw = round1(powerW / 1000.0f);
  if (powerW < 0.0f) {
    v.regenPercent = percentOf(-powerW, s.regenW);
    v.powerState = -1;
  } else {
    v.powerPercent = percentOf(powerW, s.powerW);
    v.powerState = v.powerPercent >= POWER_HIGH_PERCENT ? 2 : (v.powerPercent >= POWER_MID_PERCENT ? 1 : 0);
  }

  v.dutyPercent = clampInt(roundInt(std::fabs(finite(in.duty)) * 100.0f), 0, 100);
  v.dutyState = v.dutyPercent >= DUTY_LIMIT_PERCENT ? 2 : (v.dutyPercent >= DUTY_HIGH_PERCENT ? 1 : 0);

  v.fault = in.fault < 0 ? 0 : in.fault;

  const float motor = finite(in.tempMotorC);
  const float fet = finite(in.tempFetC);
  v.tempMotor = roundInt(motor);
  v.tempFet = roundInt(fet);
  v.tempMotorPercent = percentOf(motor, s.motorMaxC);
  v.tempFetPercent = percentOf(fet, s.fetMaxC);
  v.tempMotorState = tempState(motor, s.motorWarnC, s.motorMaxC);
  v.tempFetState = tempState(fet, s.fetWarnC, s.fetMaxC);

  v.batVoltage = round1(in.voltage);
  v.socPercent = clampInt(roundInt(in.batteryPercent), 0, 100);
  v.socState = v.socPercent < SOC_LOW_PERCENT ? 0 : (v.socPercent < SOC_MID_PERCENT ? 1 : 2);

  v.tripKm = round1(in.tripKm);
  v.tripWh = std::round(finite(in.tripWh));
  v.tripWhRegen = std::round(finite(in.tripWhRegen));
  const float km = finite(in.tripKm);
  v.tripWhKm = km >= WH_KM_MIN_KM ? round1((finite(in.tripWh) - finite(in.tripWhRegen)) / km) : 0.0f;

  const int link = static_cast<int>(in.link);
  v.link = clampInt(link, 0, 3);
  return v;
}

int pageForScroll(int32_t scrollX, int32_t pageWidth, int pageCount) noexcept
{
  if (pageWidth <= 0 || pageCount <= 0)
    return 0;
  const int64_t page = (static_cast<int64_t>(scrollX) + pageWidth / 2) / pageWidth;
  if (page < 0)
    return 0;
  if (page >= pageCount)
    return pageCount - 1;
  return static_cast<int>(page);
}

}
