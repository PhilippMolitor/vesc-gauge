#pragma once

// Glue between settings, telemetry, the automations engine and the ESP-NOW sender (docs/wled.md).
// Main loop only.

#include <stddef.h>

#include "logic/automations/automations.h"
#include "logic/settings/settings_model.h"

// Applies the WLED settings: enabled, channel, automation rules. Called on every settings change.
void wled_service_apply(const settings::Settings& s);

// Evaluates the automations against the latest telemetry and queues the commands. Call at 4 Hz.
void wled_service_automations_tick();

// One non-blocking radio step of the queued commands. Call every loop tick.
void wled_service_send_tick();

// Manual control from the settings screen; pauses the automations until the vehicle changes state.
void wled_service_manual_power(bool on);
void wled_service_manual_brightness(uint8_t level); // 1 to 10

// Sends the look of one state once, for the settings screen's test buttons.
void wled_service_test(automations::State state);

// The current automation state, for the settings screen.
automations::State wled_service_state();

// The gauge's ESP-NOW MAC as "AA:BB:CC:DD:EE:FF", to enter in WLED.
void wled_service_mac_string(char* out, size_t cap);
