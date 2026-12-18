#include "i2c.h"

#include <Wire.h>

#include <freertos/semphr.h>

static SemaphoreHandle_t i2c_mutex()
{
  static SemaphoreHandle_t mutex = xSemaphoreCreateRecursiveMutex();
  return mutex;
}

I2cLock::I2cLock(uint32_t timeout_ms)
    : m_held(false)
{
  SemaphoreHandle_t mutex = i2c_mutex();
  m_held = mutex && xSemaphoreTakeRecursive(mutex, pdMS_TO_TICKS(timeout_ms)) == pdTRUE;
}

I2cLock::~I2cLock()
{
  if (m_held)
    xSemaphoreGiveRecursive(i2c_mutex());
}

bool i2c_read(uint8_t addr, uint8_t reg, uint8_t* data, uint32_t len)
{
  for (uint32_t i = 0; i < len; i++)
    data[i] = 0;

  I2cLock lock;
  if (!lock.held())
    return true;

  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(true))
    return true;

  if (Wire.requestFrom(addr, len) != len) {
    while (Wire.available())
      Wire.read();
    return true;
  }
  for (uint32_t i = 0; i < len; i++)
    data[i] = static_cast<uint8_t>(Wire.read());

  return false;
}

bool i2c_write(uint8_t addr, uint8_t reg, const uint8_t* data, uint32_t len)
{
  I2cLock lock;
  if (!lock.held())
    return true;

  Wire.beginTransmission(addr);
  Wire.write(reg);
  for (uint32_t i = 0; i < len; i++)
    Wire.write(data[i]);

  return Wire.endTransmission(true) != 0;
}
