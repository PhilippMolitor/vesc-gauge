#include "dashboard.h"

#include <cmath>
#include <cstdio>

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

  // Drive power left on a linear ramp, as the VESC computes it (mc_interface.c, update_override_limits).
  int rampPowerPercent(float c, float warn, float max) noexcept
  {
    if (!(max > warn))
      return c >= max ? 0 : 100;
    if (c <= warn)
      return 100;
    if (c >= max)
      return 0;
    // Round up, so a sliver of power still reads as derating, not cut off. The small offset keeps float
    // noise (40.000002) from rounding a whole percent up.
    return clampInt(static_cast<int>(std::ceil((max - c) / (max - warn) * 100.0f - 0.001f)), 1, 99);
  }

  int thermalOf(int powerPercent) noexcept
  {
    if (powerPercent >= 100)
      return static_cast<int>(Thermal::NORMAL);
    return static_cast<int>(powerPercent > 0 ? Thermal::DERATING : Thermal::CUT_OFF);
  }

  float round1(float v) noexcept { return std::round(finite(v) * 10.0f) / 10.0f; }

}

Values compute(const Input& in, const Scales& s, const SessionStats& ses) noexcept
{
  Values v;

  const float kmh = std::fabs(finite(in.speedKmh));
  v.speedKmh = std::round(kmh);
  v.speedMs = std::round(kmh / 3.6f);
  v.speedMph = std::round(kmh * 0.621371f);
  v.speedPercent = percentOf(kmh, s.speedKmh);
  v.speedWideMs = v.speedMs >= SPEED_WIDE ? 1 : 0;
  v.speedWideKmh = v.speedKmh >= SPEED_WIDE ? 1 : 0;
  v.speedWideMph = v.speedMph >= SPEED_WIDE ? 1 : 0;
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
  v.tempMotorPowerPercent = rampPowerPercent(motor, s.motorWarnC, s.motorMaxC);
  v.tempFetPowerPercent = rampPowerPercent(fet, s.fetWarnC, s.fetMaxC);
  v.tempMotorState = thermalOf(v.tempMotorPowerPercent);
  v.tempFetState = thermalOf(v.tempFetPowerPercent);
  const bool fetLimits = v.tempFetPowerPercent < v.tempMotorPowerPercent;
  v.thermalPowerPercent = fetLimits ? v.tempFetPowerPercent : v.tempMotorPowerPercent;
  v.thermalState = thermalOf(v.thermalPowerPercent);
  v.thermalSource = v.thermalPowerPercent >= 100 ? 0 : (fetLimits ? 2 : 1);
  v.tempLimitsVesc = s.limitsFromVesc ? 1 : 0;

  v.batVoltage = round1(in.voltage);
  v.socPercent = clampInt(roundInt(in.batteryPercent), 0, 100);
  v.socState = v.socPercent < SOC_LOW_PERCENT ? 0 : (v.socPercent < SOC_MID_PERCENT ? 1 : 2);

  v.tripKm = round1(in.tripKm);
  v.tripWh = std::round(finite(in.tripWh));
  v.tripWhRegen = std::round(finite(in.tripWhRegen));
  const float km = finite(in.tripKm);
  v.tripWhKm = km >= WH_KM_MIN_KM ? round1((finite(in.tripWh) - finite(in.tripWhRegen)) / km) : 0.0f;

  v.motorA = roundInt(in.motorCurrentA);
  v.batteryA = roundInt(in.batteryCurrentA);

  const int link = static_cast<int>(in.link);
  v.link = clampInt(link, 0, 3);

  const float movingS = finite(ses.movingS);
  v.sesTimeS = movingS > 0.0f ? roundInt(std::floor(movingS)) : 0;
  v.sesAvgKmh = movingS >= SESSION_AVG_MIN_S ? round1(finite(ses.movingKm) / (movingS / 3600.0f)) : 0.0f;
  v.sesTopKmh = std::round(finite(ses.topKmh));
  v.sesPeakKw = round1(ses.peakW / 1000.0f);
  v.sesRegenKw = round1(ses.peakRegenW / 1000.0f);
  v.sesMaxMotor = roundInt(ses.maxMotorC);
  v.sesMaxFet = roundInt(ses.maxFetC);
  v.sesMinVolt = round1(ses.minVoltage);

  v.vescTimeS = static_cast<int>(in.vescUptimeMs / 1000u);
  const float vkm = finite(in.vescKm);
  v.vescKm = round1(vkm);
  v.vescWh = std::round(finite(in.vescWh));
  v.vescWhRegen = std::round(finite(in.vescWhRegen));
  v.vescWhKm = vkm >= WH_KM_MIN_KM ? round1((finite(in.vescWh) - finite(in.vescWhRegen)) / vkm) : 0.0f;
  return v;
}

void Session::update(const Input& in, uint32_t nowMs) noexcept
{
  uint32_t stepMs = 0;
  if (m_started) {
    stepMs = nowMs - m_lastMs; // unsigned: correct across wraparound
    if (stepMs > SESSION_MAX_STEP_MS)
      stepMs = SESSION_MAX_STEP_MS;
  }
  m_started = true;
  m_lastMs = nowMs;

  if (in.link != Link::OK)
    return;

  const float kmh = std::fabs(finite(in.speedKmh));
  if (kmh > MOVING_KMH) {
    const float stepS = static_cast<float>(stepMs) / 1000.0f;
    m_stats.movingS += stepS;
    m_stats.movingKm += kmh * stepS / 3600.0f;
  }
  if (kmh > m_stats.topKmh)
    m_stats.topKmh = kmh;

  const float w = finite(in.batteryPowerW);
  if (w > m_stats.peakW)
    m_stats.peakW = w;
  if (-w > m_stats.peakRegenW)
    m_stats.peakRegenW = -w;

  const float motor = finite(in.tempMotorC);
  const float fet = finite(in.tempFetC);
  if (motor > m_stats.maxMotorC)
    m_stats.maxMotorC = motor;
  if (fet > m_stats.maxFetC)
    m_stats.maxFetC = fet;

  const float volt = finite(in.voltage);
  if (volt > SESSION_MIN_VALID_V && (m_stats.minVoltage <= 0.0f || volt < m_stats.minVoltage))
    m_stats.minVoltage = volt;
}

void Session::reset() noexcept
{
  m_stats = {};
  m_started = false;
  m_lastMs = 0;
}

size_t formatDuration(int seconds, char* out, size_t size) noexcept
{
  if (!out || size == 0)
    return 0;
  constexpr int MAX_S = 99 * 3600 + 59 * 60 + 59;
  const int t = seconds < 0 ? 0 : (seconds > MAX_S ? MAX_S : seconds);
  const int n = std::snprintf(out, size, "%d:%02d:%02d", t / 3600, (t / 60) % 60, t % 60);
  if (n < 0) {
    out[0] = '\0';
    return 0;
  }
  return static_cast<size_t>(n) < size ? static_cast<size_t>(n) : size - 1;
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

int statsPageForScroll(int32_t scrollX, int32_t pageWidth, bool bmsPresent) noexcept
{
  const int pages = bmsPresent ? 3 : 2;
  const int pos = pageForScroll(scrollX, pageWidth, pages);
  if (!bmsPresent)
    return pos == 0 ? STATS_LIVE : STATS_SESSION;
  return pos == 0 ? STATS_BMS : (pos == 1 ? STATS_LIVE : STATS_SESSION);
}

int statsPosition(int pageId, bool bmsPresent) noexcept
{
  const int shift = bmsPresent ? 1 : 0;
  if (pageId == STATS_BMS)
    return bmsPresent ? 0 : 0; // without a BMS the page is live, the first one
  if (pageId == STATS_SESSION)
    return 1 + shift;
  return shift;
}

}
