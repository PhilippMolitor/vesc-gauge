#pragma once

// Wi-Fi and ESP-NOW setup, and sending WiZmote packets to WLED (docs/wled.md, How it talks).

#include <Arduino.h>

#include "logic/automations/wizmote.h"

uint8_t wled_esp_now_init();
// 0: scan channels 1 to 14 for every packet, 1 to 14: send only there. Applies from the next button.
uint8_t wled_esp_now_channel_set(uint8_t channel);
uint8_t wled_esp_now_mac_get(uint8_t* mac_addr);

// Queues a button for sending. False when not initialised or the queue is full.
bool wled_esp_now_enqueue(wled_wizmote_cmd cmd);
// Drops every queued button.
void wled_esp_now_clear();
// Does at most one radio step (switch channel or send one packet) and returns at once. Call every loop tick.
void wled_esp_now_tick();
