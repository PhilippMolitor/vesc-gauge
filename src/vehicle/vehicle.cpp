#include "vehicle.h"

#include <Arduino.h>
#include <esp_log.h>

static const char* LOG_TAG = "vehicle";
static constexpr uint32_t PROBE_RETRY_MS = 2000;

Vehicle::Vehicle(uint8_t address, TwoWire& wire, const vehicle::PinMap& map)
    : m_pcf(address, &wire)
    , m_lights(map)
{
}

bool Vehicle::probe()
{
  // Every light off, every input pin high so it reads.
  const uint16_t idle = vehicle::encodeOutputs(vehicle::Outputs {}, m_lights.map());
  m_present = m_pcf.begin(idle) && m_pcf.isConnected();
  m_lastWritten = idle;
  m_wroteOnce = m_present;
  return m_present;
}

bool Vehicle::begin()
{
  m_lastProbeMs = millis();
  if (!probe())
    ESP_LOGW(LOG_TAG, "PCF8575 not answering; lights and switches off, retrying every %u ms", PROBE_RETRY_MS);
  else
    ESP_LOGI(LOG_TAG, "PCF8575 found");
  return m_present;
}

void Vehicle::update(bool braking, uint32_t nowMs)
{
  if (!m_present) {
    if (static_cast<uint32_t>(nowMs - m_lastProbeMs) < PROBE_RETRY_MS)
      return;
    m_lastProbeMs = nowMs;
    if (!probe())
      return;
    ESP_LOGI(LOG_TAG, "PCF8575 found");
  }

  const uint16_t port = m_pcf.read16();
  if (m_pcf.lastError() != PCF8575_OK) {
    ESP_LOGW(LOG_TAG, "PCF8575 read failed (%d); retrying every %u ms", m_pcf.lastError(), PROBE_RETRY_MS);
    m_present = false;
    m_lastProbeMs = nowMs;
    return;
  }

  const vehicle::Events events = m_lights.update(port, braking, nowMs);

  const uint16_t word = m_lights.portWord();
  if (!m_wroteOnce || word != m_lastWritten) {
    m_pcf.write16(word);
    if (m_pcf.lastError() == PCF8575_OK) {
      m_lastWritten = word;
      m_wroteOnce = true;
    }
  }

  if (m_listener
      && (events.lightsChanged || events.turnSignalChanged || events.brakeChanged || events.profileUp
          || events.profileDown))
    m_listener(m_lights, events);
}
