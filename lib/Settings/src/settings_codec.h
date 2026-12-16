#pragma once

// Settings blob for NVS: header (magic, version, length, CRC-32) and a fixed little-endian payload
// (docs/settings.md, Storage). Headless.

#include <stddef.h>
#include <stdint.h>

#include "settings_model.h"

namespace settings {

static constexpr uint32_t MAGIC = 0x54534756; // "VGST" read little-endian
static constexpr uint16_t VERSION = 2;
static constexpr size_t HEADER_SIZE = 12;
static constexpr size_t PAYLOAD_SIZE_V1 = 42;
static constexpr size_t PAYLOAD_SIZE_V2 = PAYLOAD_SIZE_V1 + PROFILE_COUNT * 2 + 1; // adds the VESC profiles
static constexpr size_t BLOB_MAX = HEADER_SIZE + PAYLOAD_SIZE_V2;

enum class DecodeStatus : uint8_t {
  OK, // current version, read as is
  MIGRATED, // older version, migrated: save again
  EMPTY, // nothing stored
  BAD_MAGIC,
  BAD_LENGTH,
  BAD_CRC,
  TOO_NEW, // written by newer firmware: defaults, leave the blob alone
};

const char* decode_status_name(DecodeStatus status);

uint32_t crc32(const uint8_t* data, size_t len);

// Writes the blob into `out`. Returns its size, or 0 if `cap` is below BLOB_MAX.
size_t encode(const Settings& s, uint8_t* out, size_t cap);

// Reads a blob of `len` bytes. On anything but OK or MIGRATED `out` is left at defaults.
// Never reads past `len`. The result is always clamped.
DecodeStatus decode(const uint8_t* in, size_t len, Settings& out);

} // namespace settings
