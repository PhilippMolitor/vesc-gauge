#pragma once

// Cheap swiping between the pages of a pager (docs/rendering.md, Swipe cache). While a pager scrolls, LVGL redraws
// both pages it shows on every frame, arcs and big text included. The swipe cache draws each page once into an
// RGB565 image in PSRAM and, during a swipe, shows a screen-sized layer that only blits those images.
// Firmware only: it needs PSRAM. Runs on the LVGL task; attach with the LVGL lock held.

#include <lvgl.h>

// Starts caching for a pager (the parent of its pages). Safe to call with nullptr or a pager that cannot be cached;
// the pager then swipes as before. At most two pagers.
void swipe_cache_attach(lv_obj_t* pager);
