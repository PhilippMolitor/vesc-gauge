#include "wled_esp_now.h"

#include <esp_check.h>
#include <esp_log.h>
#include <esp_mac.h>
#include <esp_now.h>
#include <esp_random.h>
#include <esp_wifi.h>

#include <atomic>

#include "logic/automations/wled_sender.h"

static const char* LOG_TAG = "wled_esp_now";

static constexpr uint8_t wled_broadcast_addr[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };


static bool state_initialized = false;
static esp_now_peer_info_t state_espnow_peer_info;
// written by the send callback on the Wi-Fi task, read by wled_esp_now_tick on the loop
static std::atomic<bool> state_tx_ack { false };

static void wled_tx_cb(const esp_now_send_info_t* tx_info, esp_now_send_status_t status)
{
  ESP_LOGV(LOG_TAG, "tx status: %s", status == ESP_NOW_SEND_SUCCESS ? "success" : "fail");
  state_tx_ack = true;
}

// WLED drops a packet whose number equals the last one it took, which is how it ignores the repeats.
// A random start keeps the first packet after a reboot from matching the last one before it.
static wled::Sender state_sender;
static bool state_sender_seeded = false;

uint8_t wled_esp_now_init()
{
  if (state_initialized) {
    ESP_LOGE(LOG_TAG, "already initialized");
    return 1;
  }

  // without this, wifi won't work properly
  ESP_ERROR_CHECK(esp_event_loop_create_default());

  // initialize wifi
  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  cfg.nvs_enable = 0;
  ESP_RETURN_ON_ERROR(esp_wifi_init(&cfg), LOG_TAG, "failed to configure wifi");
  ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), LOG_TAG, "failed to set wifi storage");
  ESP_RETURN_ON_ERROR(esp_wifi_set_mode(wifi_mode_t::WIFI_MODE_STA), LOG_TAG, "failed to set wifi mode");
  ESP_RETURN_ON_ERROR(esp_wifi_start(), LOG_TAG, "failed to start wifi");
  ESP_RETURN_ON_ERROR(esp_wifi_set_max_tx_power(15 * 4), LOG_TAG, "failed to set tx power"); // 1 = 0.25dBm

  // start esp_now and register esp_now callbacks
  ESP_RETURN_ON_ERROR(esp_now_init(), LOG_TAG, "failed to initialize esp_now");
  ESP_RETURN_ON_ERROR(esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE), LOG_TAG, "failed to set wifi channel to %d", state_espnow_peer_info.channel);
  esp_now_register_send_cb(wled_tx_cb);

  // add peer
  memcpy(state_espnow_peer_info.peer_addr, wled_broadcast_addr, 6);
  state_espnow_peer_info.channel = 0;
  state_espnow_peer_info.encrypt = false;
  ESP_RETURN_ON_ERROR(esp_now_add_peer(&state_espnow_peer_info), LOG_TAG, "failed to add peer");

  // log mac address and state
  uint8_t mac_addr[6];
  wled_esp_now_mac_get(mac_addr);
  ESP_LOGI(LOG_TAG, "initialized, mac: %02x%02x%02x%02x%02x%02x",
      mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

  if (!state_sender_seeded) {
    state_sender = wled::Sender(esp_random());
    state_sender_seeded = true;
  }

  state_initialized = true;
  return 0;
}

uint8_t wled_esp_now_channel_set(const uint8_t channel)
{
  if (!state_initialized) {
    ESP_LOGE(LOG_TAG, "not initialized");
    return 1;
  }

  if (channel < WLED_ESP_NOW_CHANNEL_MIN - 1 || channel > WLED_ESP_NOW_CHANNEL_MAX) {
    ESP_LOGE(LOG_TAG, "invalid channel: %d", channel);
    return 2;
  }

  state_sender.set_channel(channel);
  return 0;
}

uint8_t wled_esp_now_mac_get(uint8_t* mac_addr)
{
  esp_read_mac(mac_addr, ESP_MAC_WIFI_STA);
  return 0;
}

bool wled_esp_now_enqueue(wled_wizmote_cmd cmd)
{
  if (!state_initialized)
    return false;
  ESP_LOGI(LOG_TAG, "queued wizmote button %d", cmd);
  return state_sender.enqueue(cmd);
}

void wled_esp_now_clear()
{
  state_sender.clear();
}

void wled_esp_now_tick()
{
  if (!state_initialized)
    return;

  const uint32_t now = static_cast<uint32_t>(esp_timer_get_time());
  const auto action = state_sender.poll(now, state_tx_ack.load());

  if (action.type == wled::Sender::ActionType::SET_CHANNEL) {
    const auto err = esp_wifi_set_channel(action.channel, WIFI_SECOND_CHAN_NONE);
    if (err != ESP_OK)
      ESP_LOGE(LOG_TAG, "failed to set wifi channel to %d: error %d", action.channel, err);
  } else if (action.type == wled::Sender::ActionType::SEND) {
    state_tx_ack = false;
    const auto err = esp_now_send(state_espnow_peer_info.peer_addr, action.packet, action.len);
    if (err != ESP_OK)
      ESP_LOGE(LOG_TAG, "failed to send packet: error %d", err);
    state_sender.send_result(err == ESP_OK, static_cast<uint32_t>(esp_timer_get_time()));
  }
}
