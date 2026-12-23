#pragma once

// The rider's settings in NVS, loaded at boot and saved debounced (docs/settings.md, Storage).
// Main loop only.

#include <functional>

#include "logic/settings/settings_model.h"

// Loads settings from NVS (defaults when missing, broken or too new). Call once from setup().
void settings_begin();

// The current settings.
const settings::Settings& settings_get();

// Changes settings: `change` edits a copy, which is clamped, applied and saved 2 s after the last change.
// Returns true if anything changed.
bool settings_update(const std::function<void(settings::Settings&)>& change);

// Called after every change and once from settings_begin, with the new settings.
void settings_on_change(const std::function<void(const settings::Settings&)>& listener);

// Saves once nothing changed for 2 s. Call at 1 Hz.
void settings_tick();
