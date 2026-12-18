#pragma once

#include <Arduino.h>

// One I2C bus, shared by the touch chip, the IO expander, the clock and the vehicle's PCF8575. The LVGL task (touch)
// and the main loop task (vehicle) are both on core 1 and a transaction is several Wire calls that share one buffer,
// so a task switch in the middle mixed two transactions and the touch read came back wrong.
// Every transaction holds this lock. Hold it around the I2C calls only, never while taking the LVGL lock: the LVGL
// task takes this lock while holding that one.
class I2cLock {
public:
  // Waits up to timeout_ms for the bus. held() says whether it got it.
  explicit I2cLock(uint32_t timeout_ms = 20);
  ~I2cLock();
  I2cLock(const I2cLock&) = delete;
  I2cLock& operator=(const I2cLock&) = delete;
  bool held() const { return m_held; }

private:
  bool m_held;
};

// Both return true on failure, false on success. A short read is a failure and leaves the missing bytes zero.
bool i2c_read(uint8_t addr, uint8_t reg, uint8_t* data, uint32_t len);
bool i2c_write(uint8_t addr, uint8_t reg, const uint8_t* data, uint32_t len);
