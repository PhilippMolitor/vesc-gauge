#pragma once

// The firmware's one VESC link and telemetry (docs/vesc.md, Telemetry). Everything that needs vehicle
// state (UI publish, automations, a logger) reads telemetry_get() on the main loop; nothing else talks
// to the VESC.

#include <VESC.h>

// Starts the client on the stream (Serial1) and the telemetry poller. Call once from setup().
void telemetry_begin(Stream& stream);

// Reads UART bytes, delivers replies, sends due requests, updates the link state. Call every loop tick.
void telemetry_tick();

// The latest state. Main loop only.
const vesc::Telemetry& telemetry_get();

// The VESC motor profiles on the same link: applies a profile and reads which one runs (docs/vesc.md, Profiles).
// Main loop only. It sends nothing but reads until something asks it to apply a profile.
vesc::ProfileSwitcher& telemetry_profiles();

// Link counters for the debug log.
vesc::Stats telemetry_stats();

// CAN id to read (0: the VESC on the UART). From settings.
void telemetry_set_can_id(uint8_t can_id);
