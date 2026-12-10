#include "wled_service.h"

#include <Arduino.h>
#include <esp_log.h>

#include "../settings/automation_config.h"
#include "../telemetry/telemetry.h"
#include "../utils/fifo.h"
#include "wled_esp_now.h"

static const char* LOG_TAG = "wled";

static automations::Engine state_engine;
static FastFIFO<wled_wizmote_cmd, 16> state_queue;
static bool state_enabled = true;
static uint8_t state_channel = 0xFF;

static void enqueue(const wled_wizmote_cmd* cmds, size_t n)
{
  if (!state_enabled)
    return;
  for (size_t i = 0; i < n; i++) {
    if (!state_queue.enqueue(cmds[i]))
      ESP_LOGW(LOG_TAG, "queue full, dropped %d", cmds[i]);
  }
}

static automations::Link map_link(vesc::Link link)
{
  switch (link) {
  case vesc::Link::OK:
    return automations::Link::OK;
  case vesc::Link::STALE:
    return automations::Link::STALE;
  case vesc::Link::LOST:
    return automations::Link::LOST;
  default:
    return automations::Link::WAITING;
  }
}

void wled_service_apply(const settings::Settings& s)
{
  state_enabled = s.wled_enabled;
  if (!state_enabled) {
    wled_wizmote_cmd dropped;
    while (state_queue.dequeue(&dropped)) { }
  }
  if (s.wled_channel != state_channel) {
    if (wled_esp_now_channel_set(s.wled_channel) == 0)
      state_channel = s.wled_channel;
  }
  state_engine.configure(settings::automation_config(s));
}

void wled_service_automations_tick()
{
  const auto& t = telemetry_get();
  const auto& d = t.derived();

  automations::Inputs in;
  in.link = map_link(t.link());
  if (t.hasValues()) {
    in.speed_kmh = d.speedAbsKmh;
    in.battery_power_w = d.batteryPowerW;
    in.temp_motor_c = d.tempMotor;
    in.temp_fet_c = d.tempFet;
    in.fault_code = static_cast<uint8_t>(d.fault);
  }

  const auto before = state_engine.state();
  wled_wizmote_cmd cmds[automations::MAX_COMMANDS];
  const size_t n = state_engine.update(in, millis(), cmds, automations::MAX_COMMANDS);
  if (state_engine.state() != before)
    ESP_LOGI(LOG_TAG, "state %s -> %s", automations::state_name(before), automations::state_name(state_engine.state()));
  enqueue(cmds, n);
}

void wled_service_send_tick()
{
  wled_wizmote_cmd cmd;
  if (state_enabled && state_queue.dequeue(&cmd))
    wled_esp_now_wizmote_cmd(cmd);
}

void wled_service_manual_power(bool on)
{
  state_engine.pause_until_state_change();
  const wled_wizmote_cmd cmd = on ? POWER_ON : POWER_OFF;
  enqueue(&cmd, 1);
}

void wled_service_manual_brightness(uint8_t level)
{
  state_engine.pause_until_state_change();
  const wled_wizmote_cmd cmd = wizmote::brightness(level);
  enqueue(&cmd, 1);
}

void wled_service_test(automations::State state)
{
  wled_wizmote_cmd cmds[automations::MAX_COMMANDS];
  const size_t n = state_engine.test_look(state, cmds, automations::MAX_COMMANDS);
  enqueue(cmds, n);
}

automations::State wled_service_state()
{
  return state_engine.state();
}

void wled_service_mac_string(char* out, size_t cap)
{
  if (out == nullptr || cap == 0)
    return;
  uint8_t mac[6];
  wled_esp_now_mac_get(mac);
  snprintf(out, cap, "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}
