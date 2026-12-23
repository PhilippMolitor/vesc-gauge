#pragma once

// WiZmote button codes and packet layout, as WLED reads them over ESP-NOW (docs/wled.md).
// Headless: no Arduino or ESP-IDF include, so the unit tests can check the packet bytes.

#include <stddef.h>
#include <stdint.h>

static constexpr uint8_t WLED_ESP_NOW_CHANNEL_MIN = 1;
static constexpr uint8_t WLED_ESP_NOW_CHANNEL_MAX = 14;

static constexpr uint8_t WLED_ESP_NOW_COUNT_PRESETS = 16;
static constexpr uint8_t WLED_ESP_NOW_COUNT_BRIGHTNESS = 10;

enum wled_wizmote_cmd : uint8_t {
  POWER_ON = 1,
  POWER_OFF = 2,
  SMART_ON = 100,
  SMART_OFF = 101,

  BRIGHTNESS_DOWN = 8,
  BRIGHTNESS_UP = 9,
  SMART_BRIGHT_UP = 102,
  SMART_BRIGHT_DOWN = 103,

  NIGHT = 3,

  PRESET_1 = 16, // stock presets 16 to 19
  PRESET_2,
  PRESET_3,
  PRESET_4,

  //
  // extended commands: only with the repository's remote.json uploaded to WLED
  //

  POWER_TOGGLE = 4,

  PRESET_5 = 20, // extended presets 20 to 31, contiguous with the stock ones
  PRESET_6,
  PRESET_7,
  PRESET_8,
  PRESET_9,
  PRESET_10,
  PRESET_11,
  PRESET_12,
  PRESET_13,
  PRESET_14,
  PRESET_15,
  PRESET_16,

  BRIGHTNESS_1 = 64, // absolute brightness levels 64 to 73
  BRIGHTNESS_2,
  BRIGHTNESS_3,
  BRIGHTNESS_4,
  BRIGHTNESS_5,
  BRIGHTNESS_6,
  BRIGHTNESS_7,
  BRIGHTNESS_8,
  BRIGHTNESS_9,
  BRIGHTNESS_10,
};

namespace wizmote {

static constexpr size_t PACKET_SIZE = 13;

// Button code for preset 1 to 16. Out of range values are clamped.
inline wled_wizmote_cmd preset(uint8_t number)
{
  if (number < 1)
    number = 1;
  if (number > WLED_ESP_NOW_COUNT_PRESETS)
    number = WLED_ESP_NOW_COUNT_PRESETS;
  return static_cast<wled_wizmote_cmd>(PRESET_1 + number - 1);
}

// Button code for absolute brightness level 1 to 10. Out of range values are clamped.
inline wled_wizmote_cmd brightness(uint8_t level)
{
  if (level < 1)
    level = 1;
  if (level > WLED_ESP_NOW_COUNT_BRIGHTNESS)
    level = WLED_ESP_NOW_COUNT_BRIGHTNESS;
  return static_cast<wled_wizmote_cmd>(BRIGHTNESS_1 + level - 1);
}

// Writes one WiZmote packet for `button` with sequence number `seq` into `out`.
// Returns the number of bytes written (PACKET_SIZE), or 0 when `cap` is too small.
inline size_t encode(uint8_t* out, size_t cap, uint32_t seq, uint8_t button)
{
  if (out == nullptr || cap < PACKET_SIZE)
    return 0;
  out[0] = button == POWER_ON ? 0x91 : 0x81; // program byte
  out[1] = static_cast<uint8_t>(seq);
  out[2] = static_cast<uint8_t>(seq >> 8);
  out[3] = static_cast<uint8_t>(seq >> 16);
  out[4] = static_cast<uint8_t>(seq >> 24);
  out[5] = 0x32; // button data type
  out[6] = button;
  out[7] = 0x01; // battery data type
  out[8] = 90; // battery level
  out[9] = 0;
  out[10] = 0;
  out[11] = 0;
  out[12] = 0;
  return PACKET_SIZE;
}

} // namespace wizmote
