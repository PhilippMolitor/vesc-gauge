#pragma once

// The VESC profile controls on the VESC settings page (docs/settings.md, VESC profiles): the set and
// set-as-default buttons, the slot that runs on the VESC, and the feedback on the buttons.
// Main loop only; every call takes the LVGL lock itself.

// Picks the slot the page opens on. Call once after settings_bindings_begin.
void profile_bindings_begin();

// Reads the buttons and hands a profile to the VESC, publishes which slot runs and how the last action went.
// Call after settings_bindings_poll, 10 Hz.
void profile_bindings_poll();
