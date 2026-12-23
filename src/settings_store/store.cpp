#include "store.h"

#include <cstring>

#include <Arduino.h>
#include <Preferences.h>
#include <esp_log.h>

#include "logic/settings/settings_codec.h"
#include "logic/settings/settings_debounce.h"

static const char* LOG_TAG = "settings";
static const char* NVS_NAMESPACE = "vescgauge";
static const char* NVS_KEY = "settings";
static constexpr size_t MAX_LISTENERS = 4;

static settings::Settings state_settings;
static settings::SaveDebounce state_debounce;
static std::function<void(const settings::Settings&)> state_listeners[MAX_LISTENERS];
static size_t state_listener_count = 0;

static void notify()
{
  for (size_t i = 0; i < state_listener_count; i++)
    state_listeners[i](state_settings);
}

void settings_begin()
{
  uint8_t blob[settings::BLOB_MAX + 16];
  size_t len = 0;

  Preferences prefs;
  if (prefs.begin(NVS_NAMESPACE, true)) {
    const size_t stored = prefs.getBytesLength(NVS_KEY);
    if (stored > 0 && stored <= sizeof(blob))
      len = prefs.getBytes(NVS_KEY, blob, sizeof(blob));
    else if (stored > sizeof(blob))
      ESP_LOGW(LOG_TAG, "stored blob too large (%u bytes), ignored", static_cast<unsigned>(stored));
    prefs.end();
  }

  const auto status = settings::decode(len > 0 ? blob : nullptr, len, state_settings);
  ESP_LOGI(LOG_TAG, "loaded: %s (%u bytes)", settings::decode_status_name(status), static_cast<unsigned>(len));
  if (status == settings::DecodeStatus::MIGRATED)
    state_debounce.changed(millis());
}

const settings::Settings& settings_get()
{
  return state_settings;
}

bool settings_update(const std::function<void(settings::Settings&)>& change)
{
  settings::Settings next = state_settings;
  change(next);
  settings::clamp(next);

  uint8_t a[settings::BLOB_MAX];
  uint8_t b[settings::BLOB_MAX];
  const size_t la = settings::encode(state_settings, a, sizeof(a));
  const size_t lb = settings::encode(next, b, sizeof(b));
  if (la == lb && memcmp(a, b, la) == 0)
    return false;

  state_settings = next;
  state_debounce.changed(millis());
  notify();
  return true;
}

void settings_on_change(const std::function<void(const settings::Settings&)>& listener)
{
  if (state_listener_count >= MAX_LISTENERS) {
    ESP_LOGE(LOG_TAG, "too many listeners");
    return;
  }
  state_listeners[state_listener_count++] = listener;
  listener(state_settings);
}

void settings_tick()
{
  if (!state_debounce.due(millis()))
    return;

  uint8_t blob[settings::BLOB_MAX];
  const size_t len = settings::encode(state_settings, blob, sizeof(blob));
  Preferences prefs;
  if (len == 0 || !prefs.begin(NVS_NAMESPACE, false)) {
    ESP_LOGE(LOG_TAG, "cannot open NVS");
    return;
  }
  const size_t written = prefs.putBytes(NVS_KEY, blob, len);
  prefs.end();
  if (written != len)
    ESP_LOGE(LOG_TAG, "save failed (%u of %u bytes)", static_cast<unsigned>(written), static_cast<unsigned>(len));
  else
    ESP_LOGI(LOG_TAG, "saved");
}
