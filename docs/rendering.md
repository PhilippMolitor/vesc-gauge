# Rendering

How pixels get from LVGL to the panel, what each piece costs, and how to design screens that stay fast. Entry point: `AGENTS.md`. Board: `docs/hardware.md`. Screens: `docs/ui.md`.

## Pipeline

1. LVGL draws the changed areas of a frame into one draw buffer in internal RAM (partial render mode).
2. `display_flush` hands each finished area to `esp_lcd_panel_draw_bitmap`, which copies it with the CPU into the panel's frame buffer in PSRAM and returns when the copy is done.
3. The RGB peripheral scans the frame buffer out to the ST7701 all the time, through two bounce buffers in internal RAM, at 21 MHz pixel clock: 548 × 499 clocks per frame, about 77 frames a second.

LVGL refreshes at most every 33 ms (`LV_DEF_REFR_PERIOD`), so the UI runs at up to 30 FPS while the panel shows every frame about two and a half times.

## Buffers

| Buffer | Where | Size | Why there |
| --- | --- | --- | --- |
| Frame buffer, one | PSRAM | 460.8 KB | Too big for internal RAM. The bounce buffers hide PSRAM's latency from the scan-out |
| Bounce buffers, two | Internal DMA RAM | 2 × 19.2 KB (20 lines) | The RGB DMA reads these; the driver refills them from the frame buffer |
| Draw buffer, one | Internal DMA RAM | 76.8 KB (80 lines) | LVGL draws here: blending in internal RAM is much faster than in PSRAM |
| LVGL heap (`LV_MEM_SIZE`) | PSRAM | 512 KB | Objects, styles, the image cache and the Tiny TTF glyph caches |
| `lvgl` task stack | Internal RAM | 32 KB | Every call and local of the renderer goes through it |

There is one frame buffer, not two. `draw_bitmap` copies a partial area into the current frame buffer and never switches, so a second frame buffer would never be shown. A second draw buffer would only help if the flush returned before the copy was done; it does not, so it would never be drawn into.
The cost of a single frame buffer is possible tearing: a copy can land in the middle of a scan-out. Moving numbers make it barely visible; a tear-free mode is in docs/backlog.md (REN-2).
If internal RAM is short at boot, the draw buffer shrinks to 40, 20 or 10 lines, then falls back to PSRAM, and the `lvgl` stack falls back to PSRAM. Both log an error and keep the screen working, slower.

PSRAM has one bus. The scan-out alone reads about 35 MB/s from it (460.8 KB × 77). Everything else in PSRAM competes with that: the copy of each flushed area, the LVGL heap, glyph and image caches.

## LVGL task

The `lvgl` task runs `lv_timer_handler` under the LVGL lock, then sleeps until LVGL's next timer is due, at least 1 ms and at most 10 ms. It does not poll at a fixed rate.
It runs on core 1 at priority 5, above the Arduino loop. A long redraw, such as a swipe, holds the loop for that long; VESC replies are short and the UART driver buffers them meanwhile.

## Build flags

The `debug` environment builds the firmware at `-O0` for the debugger, but LVGL at `-O2` through `scripts/lvgl_optimize.py`. An `-O0` LVGL draws much slower and makes the FPS overlay meaningless.
Judge speed in `release-with-perf`: it is the release build with the FPS and CPU overlay and debug logs. `debug` is close for LVGL, but the firmware's own code is slower there.

## Measuring

- The overlay at the bottom of the screen (`LV_USE_PERF_MONITOR`, in `debug` and `release-with-perf`) shows FPS and LVGL's CPU share.
- The perf log every 10 s (debug level) prints free and largest internal block, the lowest internal free ever, the LVGL heap's use, peak and fragmentation, the draw buffer's lines and memory, and how much of the `lvgl` stack was never used.
- Tune `LV_MEM_SIZE` from the peak and the stack size from the unused bytes, with a margin of at least a quarter, after riding through every page.

## Designing fast screens

Each rule names what costs time. A dashboard redraws only what changed, except during a swipe, when every frame redraws the whole screen.

1. **Live values get a fixed-size box.** Give a label that changes at 30 Hz a fixed width and height and align its text. A content-sized label changes size with its text, which re-runs the flex layout of its parent and invalidates more than the text.
2. **No transforms.** `style_transform_rotation` and `style_transform_scale` draw the object into a separate layer and transform that layer pixel by pixel on every redraw of its area, a swipe included. For static rotated text, use a pre-rotated image instead.
3. **No transparency effects in live areas.** `style_opa` below 255 on a container, shadows, gradients, blur and blend modes each need a layer or per-pixel math. A full-screen overlay below 255 opacity makes everything under it blend twice on every redraw: keep such overlays for rare states.
4. **Opaque backgrounds.** An opaque page background lets LVGL skip drawing what is behind it. Keep page grounds at `bg_opa` 255.
5. **Few fonts, bitmap where it counts.** Tiny TTF rasterises each glyph on first use and keeps up to 128 per font in the LVGL heap. A 184 px digit is around 20 KB there. Each font size is a separate font with its own cache. Prefer a bitmap font limited to the glyphs used (digits, `.`, `-`) for big numbers (docs/backlog.md, REN-1).
6. **Arcs cost their area.** An arc redraws the region between its old and new angle. Thick, large arcs updating at 30 Hz are the most expensive gauges; bars are cheaper. Square ends (`arc_rounded` false) are cheaper than round ones.
7. **Images in RGB565.** Opaque images as RGB565; RGB565A8 only when they need alpha; never ARGB8888. No runtime scaling or rotation.
8. **Small pages.** A swipe draws two pages per frame. Fewer objects per page means a smoother swipe.
9. **Update only on visible change.** Subjects are written only when the shown value changes (`lib/Dashboard`). Keep it that way: rounding to what the screen shows is what keeps redraws small.
