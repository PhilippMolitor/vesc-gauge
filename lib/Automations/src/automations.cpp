#include "automations.h"

#include <math.h>

namespace automations {

const char* state_name(State state)
{
  switch (state) {
  case State::IDLE:
    return "idle";
  case State::RIDING:
    return "riding";
  case State::FAST:
    return "fast";
  case State::REGENERATING:
    return "regen";
  case State::OVERHEATED:
    return "hot";
  case State::LINK_LOST:
    return "link_lost";
  case State::FAULT:
    return "fault";
  default:
    return "none";
  }
}

static float finite_or(float value, float fallback)
{
  return isfinite(value) ? value : fallback;
}

void Engine::configure(const Config& config)
{
  m_config = config;
  if (!isfinite(m_config.fast_kmh) || m_config.fast_kmh < RIDING_ENTER_KMH + FAST_HYSTERESIS_KMH)
    m_config.fast_kmh = RIDING_ENTER_KMH + FAST_HYSTERESIS_KMH;
  if (!isfinite(m_config.regen_w) || m_config.regen_w < 1.0f)
    m_config.regen_w = 1.0f;
  for (auto& s : m_config.states) {
    if (s.look.preset > WLED_ESP_NOW_COUNT_PRESETS)
      s.look.preset = PRESET_KEEP;
    if (s.look.brightness > BRIGHTNESS_KEEP)
      s.look.brightness = BRIGHTNESS_KEEP;
  }
}

void Engine::update_conditions(const Inputs& in, uint32_t now)
{
  const float speed = fabsf(finite_or(in.speed_kmh, 0.0f));
  const float power = finite_or(in.battery_power_w, 0.0f);
  const float motor = finite_or(in.temp_motor_c, 0.0f);
  const float fet = finite_or(in.temp_fet_c, 0.0f);

  if (!m_started) {
    m_started = true;
    m_still_since_ms = now;
  }

  // fault: holds while reported, then for FAULT_CLEAR_MS
  if (in.fault_code != 0) {
    m_fault = true;
    m_fault_seen_ms = now;
  } else if (m_fault && now - m_fault_seen_ms >= FAULT_CLEAR_MS) {
    m_fault = false;
  }

  m_link_lost = in.link == Link::LOST;

  // hot: enter at a warn limit, leave when both are HOT_HYSTERESIS_C below
  if (motor >= m_config.motor_warn_c || fet >= m_config.fet_warn_c)
    m_hot = true;
  else if (motor < m_config.motor_warn_c - HOT_HYSTERESIS_C && fet < m_config.fet_warn_c - HOT_HYSTERESIS_C)
    m_hot = false;

  // regen: enter after REGEN_ENTER_MS at or below -threshold, leave above half of it
  if (power <= -m_config.regen_w) {
    if (!m_regen_pending) {
      m_regen_pending = true;
      m_regen_since_ms = now;
    }
    if (now - m_regen_since_ms >= REGEN_ENTER_MS)
      m_regen = true;
  } else {
    m_regen_pending = false;
    if (power > -m_config.regen_w / 2.0f)
      m_regen = false;
  }

  // fast and riding, with hysteresis
  if (speed >= m_config.fast_kmh)
    m_fast = true;
  else if (speed < m_config.fast_kmh - FAST_HYSTERESIS_KMH)
    m_fast = false;

  if (speed >= RIDING_ENTER_KMH)
    m_riding = true;
  else if (speed < RIDING_LEAVE_KMH)
    m_riding = false;

  if (m_riding)
    m_still_since_ms = now;
}

State Engine::candidate(uint32_t now) const
{
  if (m_fault && enabled(State::FAULT))
    return State::FAULT;
  if (m_link_lost && enabled(State::LINK_LOST))
    return State::LINK_LOST;
  if (m_hot && enabled(State::OVERHEATED))
    return State::OVERHEATED;
  if (m_regen && enabled(State::REGENERATING))
    return State::REGENERATING;
  if (m_fast && enabled(State::FAST))
    return State::FAST;
  if (m_riding && enabled(State::RIDING))
    return State::RIDING;
  if (!m_riding && enabled(State::IDLE) && now - m_still_since_ms >= m_config.idle_delay_ms)
    return State::IDLE;
  return m_state; // nothing applies yet: keep the current look
}

Look Engine::target_look(const Inputs& in) const
{
  Look look = m_config.states[static_cast<size_t>(m_state)].look;

  if (m_state == State::RIDING && m_config.speed_brightness
      && look.brightness >= 1 && look.brightness <= BRIGHTNESS_MAX) {
    const float speed = fabsf(finite_or(in.speed_kmh, 0.0f));
    float t = (speed - RIDING_ENTER_KMH) / (m_config.fast_kmh - RIDING_ENTER_KMH);
    if (t < 0.0f)
      t = 0.0f;
    if (t > 1.0f)
      t = 1.0f;
    const float level = look.brightness + (BRIGHTNESS_MAX - look.brightness) * t;
    // hysteresis: keep the level already sent while the exact value is close to it
    const uint8_t sent = m_output.brightness;
    if (sent >= look.brightness && sent <= BRIGHTNESS_MAX && fabsf(level - sent) < 0.75f)
      look.brightness = sent;
    else
      look.brightness = static_cast<uint8_t>(lroundf(level));
  }
  return look;
}

size_t Engine::emit(const Look& look, wled_wizmote_cmd* out, size_t cap)
{
  size_t n = 0;
  auto push = [&](wled_wizmote_cmd cmd) {
    if (out != nullptr && n < cap)
      out[n++] = cmd;
  };

  if (look.brightness == BRIGHTNESS_OFF) {
    if (m_output.power != Power::OFF) {
      push(POWER_OFF);
      m_output.power = Power::OFF;
    }
    return n;
  }

  if (m_output.power != Power::ON) {
    push(POWER_ON);
    m_output.power = Power::ON;
  }
  if (look.preset != PRESET_KEEP && look.preset != m_output.preset) {
    push(wizmote::preset(look.preset));
    m_output.preset = look.preset;
  }
  if (look.brightness != BRIGHTNESS_KEEP && look.brightness != m_output.brightness) {
    push(wizmote::brightness(look.brightness));
    m_output.brightness = look.brightness;
  }
  return n;
}

size_t Engine::update(const Inputs& inputs, uint32_t now, wled_wizmote_cmd* out, size_t cap)
{
  update_conditions(inputs, now);

  State next = candidate(now);
  if (next != m_state) {
    const bool higher = m_state == State::NONE || static_cast<uint8_t>(next) > static_cast<uint8_t>(m_state);
    const bool held = now - m_state_since_ms >= MIN_HOLD_MS;
    // a state that was turned off is left at once
    const bool current_off = m_state != State::NONE && !enabled(m_state);
    if (higher || held || current_off) {
      m_state = next;
      m_state_since_ms = now;
      m_paused = false;
    }
  }

  if (!m_config.enabled) {
    // forget what WLED shows, so turning automations on again sends the full look
    m_output = Output {};
    return 0;
  }
  if (m_paused || m_state == State::NONE)
    return 0;
  return emit(target_look(inputs), out, cap);
}

void Engine::pause_until_state_change()
{
  m_paused = true;
  m_output = Output {};
}

size_t Engine::test_look(State state, wled_wizmote_cmd* out, size_t cap)
{
  if (state == State::NONE)
    return 0;
  m_output = Output {};
  size_t n = emit(m_config.states[static_cast<size_t>(state)].look, out, cap);
  pause_until_state_change();
  return n;
}

} // namespace automations
