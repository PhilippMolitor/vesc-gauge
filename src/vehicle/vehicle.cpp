#include "vehicle.h"

#include <esp_log.h>

#include "../utils/i2c.h"

static const char* LOG_TAG = "vehicle";

// PCF8575 addresses are 0x20 to 0x27. The board's TCA9554 answers on 0x20, so it is never a candidate:
// writing PCF8575 words to it would set its registers, which reset the display and touch.
static constexpr uint8_t BOARD_TCA9554_ADDRESS = 0x20;
static constexpr uint8_t FIRST_CANDIDATE = 0x21;
static constexpr uint8_t LAST_CANDIDATE = 0x27;

Vehicle::Vehicle(TwoWire& wire, uint8_t address, const vehicle::PinMap& map)
    : m_pcf(FIRST_CANDIDATE, &wire)
    , m_configured(address)
    , m_lights(map)
{
}

bool Vehicle::tryAddress(uint8_t address)
{
  if (address == BOARD_TCA9554_ADDRESS || !m_pcf.setAddress(address))
    return false;
  // Every light off, every input pin high so it reads.
  const uint16_t idle = vehicle::encodeOutputs(vehicle::Outputs {}, m_lights.map());
  {
    // The bus is shared with the touch read on the LVGL task (src/utils/i2c.h).
    I2cLock bus;
    if (!bus.held())
      return false;
    m_pcf.lastError();
    m_pcf.write16(idle);
    if (m_pcf.lastError() != PCF8575_OK)
      return false;
  }
  m_lastWritten = idle;
  m_wroteOnce = true;
  m_address = address;
  return true;
}

void Vehicle::probe(uint32_t nowMs)
{
  bool found = false;
  if (m_configured != AUTO_ADDRESS) {
    found = tryAddress(m_configured);
  } else {
    for (uint8_t a = FIRST_CANDIDATE; a <= LAST_CANDIDATE && !found; a++)
      found = tryAddress(a);
  }

  if (m_presence.probed(found, nowMs) == module::Change::FOUND) {
    ESP_LOGI(LOG_TAG, "PCF8575 found at 0x%02X", m_address);
    m_reportedAbsent = false;
  } else if (!m_reportedAbsent) {
    // Said once: an absent expander is a build without vehicle IO, not a fault.
    ESP_LOGI(LOG_TAG, "no PCF8575; vehicle lights and switches off");
    m_reportedAbsent = true;
  }
}

void Vehicle::begin(uint32_t nowMs)
{
  probe(nowMs);
}

void Vehicle::update(bool braking, uint32_t nowMs)
{
  if (!m_presence.present()) {
    if (m_presence.shouldProbe(nowMs))
      probe(nowMs);
    if (!m_presence.present())
      return;
  }

  uint16_t port = 0;
  bool readOk = false;
  {
    I2cLock bus;
    if (!bus.held())
      return; // the bus is busy; try again on the next tick
    m_pcf.lastError();
    port = m_pcf.read16();
    readOk = m_pcf.lastError() == PCF8575_OK;
  }
  if (m_presence.transferred(readOk, nowMs) == module::Change::LOST) {
    ESP_LOGW(LOG_TAG, "PCF8575 at 0x%02X stopped answering; lights off until it is back", m_address);
    m_reportedAbsent = true;
    m_wroteOnce = false;
    return;
  }
  if (!readOk)
    return;

  const vehicle::Events events = m_lights.update(port, braking, nowMs);

  const uint16_t word = m_lights.portWord();
  if (!m_wroteOnce || word != m_lastWritten) {
    bool wroteOk = false;
    {
      I2cLock bus;
      if (bus.held()) {
        m_pcf.write16(word);
        wroteOk = m_pcf.lastError() == PCF8575_OK;
      }
    }
    if (wroteOk) {
      m_lastWritten = word;
      m_wroteOnce = true;
    }
  }

  if (m_listener
      && (events.lightsChanged || events.turnSignalChanged || events.brakeChanged || events.profileUp
          || events.profileDown))
    m_listener(m_lights, events);
}
