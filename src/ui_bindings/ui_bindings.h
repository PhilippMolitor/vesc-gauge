#pragma once

// Glue between vehicle state and the generated screens (docs/ui.md, Subjects and Dashboards).
// Main loop only; every call takes the LVGL lock itself.

#include "logic/dashboard/dashboard.h"

#include "telemetry/telemetry.h"

// Hooks the dashboards pager so a swipe writes ui_page. Call once after ui_init and lvgl_mutex.
void ui_bindings_begin();

// Gauge scales and temperature limits; the settings module calls this on load and on change.
void ui_bindings_set_scales(const dash::Scales& scales);

// Writes the subjects whose value changed since the last call. 30 Hz.
void ui_bindings_publish(const vesc::Telemetry& telemetry);

// Scrolls the pager to a page without animation, e.g. the last page from settings. Clamped.
void ui_bindings_show_page(int page);
