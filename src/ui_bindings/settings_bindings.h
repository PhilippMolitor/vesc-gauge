#pragma once

// Settings subjects both ways (docs/settings.md, Screen), WLED manual control and status on the settings screen.
// Main loop only; every call takes the LVGL lock itself.

// Writes the stored settings and the gauge's MAC into the subjects. Call once after settings_begin.
void settings_bindings_begin();

// Reads what the settings screen changed and stores it, clamped; writes clamped values back;
// handles the WLED power, brightness and test controls; shows the automation state. 10 Hz.
void settings_bindings_poll();
