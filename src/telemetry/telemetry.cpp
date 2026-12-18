#include "telemetry.h"

#include <Arduino.h>
#include <esp_log.h>

static const char* LOG_TAG = "telemetry";

static vesc::Client client;
static vesc::Telemetry telemetry;
static vesc::ProfileSwitcher profiles;

static uint32_t clock_ms()
{
  return millis();
}

void telemetry_begin(Stream& stream)
{
  client.begin(&stream, clock_ms);

  client.listen(vesc::Command::PRINT, [](const vesc::Packet& p) {
    char text[128];
    if (vesc::parsePrint(p, text, sizeof(text)))
      ESP_LOGI(LOG_TAG, "vesc: %s", text);
  });
  client.listen(vesc::Command::LISP_PRINT, [](const vesc::Packet& p) {
    char text[128];
    if (vesc::parsePrint(p, text, sizeof(text)))
      ESP_LOGI(LOG_TAG, "vesc lisp: %s", text);
  });
  client.listen(vesc::Command::FW_VERSION, [](const vesc::Packet& p) {
    vesc::FirmwareInfo fw;
    if (vesc::parseFirmwareInfo(p, fw))
      ESP_LOGI(LOG_TAG, "vesc firmware %u.%02u on %s", fw.major, fw.minor, fw.hardwareName);
  });

  telemetry.begin(client);
  profiles.begin(client);
}

void telemetry_tick()
{
  static vesc::Link last = vesc::Link::WAITING;
  static vesc::BatterySource source = vesc::BatterySource::VESC;

  client.poll();
  telemetry.tick();
  profiles.tick(telemetry.link() == vesc::Link::OK);

  static uint32_t finished = 0;
  if (profiles.finished() != finished) {
    finished = profiles.finished();
    static const char* const NAMES[] = { "running", "done", "no reply", "bad reply", "mismatch", "refused" };
    ESP_LOGI(LOG_TAG, "profile %s: %s", profiles.lastWasStore() ? "stored" : "set", NAMES[static_cast<int>(profiles.outcome())]);
  }

  if (telemetry.link() != last) {
    ESP_LOGI(LOG_TAG, "link %s -> %s", vesc::linkName(last), vesc::linkName(telemetry.link()));
    last = telemetry.link();
  }

  if (telemetry.derived().batterySource != source) {
    source = telemetry.derived().batterySource;
    if (source == vesc::BatterySource::BMS) {
      const auto& b = telemetry.bms();
      ESP_LOGI(LOG_TAG, "battery data from BMS %u: %u cells, %.1f V", b.canId, b.cellCount, b.vTot);
    } else {
      ESP_LOGI(LOG_TAG, "battery data from the VESC");
    }
  }
}

const vesc::Telemetry& telemetry_get()
{
  return telemetry;
}

vesc::ProfileSwitcher& telemetry_profiles()
{
  return profiles;
}

vesc::Stats telemetry_stats()
{
  return client.stats();
}

void telemetry_set_can_id(uint8_t can_id)
{
  client.setCanId(can_id);
}
