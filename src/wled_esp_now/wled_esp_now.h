#pragma once

// Wi-Fi and ESP-NOW setup, and sending WiZmote packets to WLED (docs/wled.md, How it talks).

#include <Arduino.h>

#include "wizmote.h"

uint8_t wled_esp_now_init();
// 0: scan channels 1 to 14 for every packet, 1 to 14: send only there.
uint8_t wled_esp_now_channel_set(uint8_t channel);
uint8_t wled_esp_now_mac_get(uint8_t* mac_addr);

uint8_t wled_esp_now_wizmote_cmd(wled_wizmote_cmd cmd);
