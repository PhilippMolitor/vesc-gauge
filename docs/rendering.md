# Rendering

How pixels get from LVGL to the panel, what each piece costs, and how to design screens that stay fast. Entry point: `AGENTS.md`. Board: `docs/hardware.md`. Screens: `docs/ui.md`.

## Pipeline

1. LVGL draws the changed areas of a frame into one draw buffer in internal RAM (partial render mode).
2. `display_flush` hands each finished area to `esp_lcd_panel_draw_bitmap`, which copies it with the CPU into the panel's frame buffer in PSRAM and returns when the copy is done.
3. The RGB peripheral scans the frame buffer out to the ST7701 all the time, through two bounce buffers in internal RAM, at 16 MHz pixel clock: 548 × 499 clocks per frame, about 58 frames a second.

LVGL refreshes at most every 33 ms (`LV_DEF_REFR_PERIOD`), so the UI runs at up to 30 FPS while the panel shows every frame about twice.
The pixel clock was 21 MHz (77 Hz); 16 MHz made a full redraw 17 % faster on the board, because the scan-out competes with drawing for PSRAM.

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

PSRAM has one bus. The scan-out alone reads about 27 MB/s from it (460.8 KB × 58). Everything else in PSRAM competes with that: the copy of each flushed area, the LVGL heap, glyph and image caches.

## LVGL task

The `lvgl` task runs `lv_timer_handler` under the LVGL lock, then sleeps until LVGL's next timer is due, at least 1 ms and at most 10 ms. It does not poll at a fixed rate.
It runs on core 1 at priority 5, above the Arduino loop, on the same core as the RGB panel's bounce-buffer interrupt, which refills the bounce buffers from PSRAM with the CPU.
It must stay there. On core 0 a swipe frame was about 30 % faster, but the flush's copy into PSRAM then ran at the same time as the interrupt's reads, the bounce buffers ran dry and the screen flickered on every update. Twice the bounce buffer made it worse. On one core the interrupt simply preempts the copy.
Code on the loop that takes the LVGL lock waits for the frame being drawn, up to about 70 ms during a swipe (docs/backlog.md, REN-9).

## Build flags

The `debug` environment builds the firmware at `-O0` for the debugger, but LVGL at `-O2` through `scripts/lvgl_optimize.py`. An `-O0` LVGL draws much slower and makes the FPS overlay meaningless.
Judge speed in `release-with-perf`: it is the release build with the FPS and CPU overlay and debug logs. `debug` is close for LVGL, but the firmware's own code is slower there.
The snap after a swipe takes `SCROLL_ANIM_TIME_MIN` to `SCROLL_ANIM_TIME_MAX` ms (120 to 250, set in `platformio.ini`; LVGL's default is 200 to 400).

## Measuring

- The overlay at the bottom of the screen (`LV_USE_PERF_MONITOR`, in `debug` and `release-with-perf`) shows FPS and LVGL's CPU share.
- The perf log every 10 s (debug level) prints free and largest internal block, the lowest internal free ever, the LVGL heap's use, peak and fragmentation, the draw buffer's lines and memory, and how much of the `lvgl` stack was never used.
- Tune `LV_MEM_SIZE` from the peak and the stack size from the unused bytes, with a margin of at least a quarter, after riding through every page.

## Measured on the board

Debug build with LVGL at `-O2`, December 2026, dashboards with four gauge pages, NO LINK overlay hidden unless noted.

| What | Time |
| --- | --- |
| Full redraw of a page, LVGL at `-O0` | 135 to 350 ms |
| Full redraw of a page, LVGL at `-O2`, 21 MHz | 78 to 104 ms |
| Same at 16 MHz | 63 to 86 ms |
| Of that, copying the frame into PSRAM | 21 to 25 ms |
| A black screen with no pages | 26 to 38 ms |
| A full-screen NO LINK dim on top (replaced by a top-edge cap) | about 15 to 20 ms more |
| Swipe between pages, LVGL at `-O0`, task on core 1 | 1.3 to 2.8 fps |
| Swipe, LVGL at `-O2`, 16 MHz, task on core 1 | 75 to 98 ms a frame, 10 to 13 fps |
| Same with the task on core 0 (flickers, not kept) | 52 to 74 ms a frame, 13 to 19 fps |
| Touch read (6 bytes), 100 kHz I2C | up to 2.5 ms |
| Touch read, 400 kHz I2C | up to 1.2 ms |

LVGL reads its inputs once per pass of `lv_timer_handler`, and a frame in a swipe takes 75 to 100 ms. Touch is therefore sampled by its own task at 100 Hz (docs/architecture.md, Threads) and LVGL only takes the latest state. A read in the LVGL callback saw the finger about 10 times a second during a swipe.

### Where a swipe frame goes

Every swipe frame redraws all 230400 pixels, and the frame buffer sits in PSRAM. Measured with `esp_timer` in a test build: the PSRAM bus moves about 50 MB/s in total (CPU copy of 460 KB from internal RAM 24 ms, GDMA 20 ms, PSRAM to PSRAM 41 ms) and the panel's scan-out takes about 27 MB/s of it. A frame therefore cannot be written faster than about 22 ms, and drawing from page images kept in PSRAM adds the same again for reading them.

### Swipe cache

`src/ui_bindings/swipe_cache.cpp`. A pager's pages are drawn once with `lv_snapshot_take_to_draw_buf` (`LV_USE_SNAPSHOT`), packed row by row with `src/logic/utils/rle565.h` (a page takes 16 to 36 KB of the 192 KB a slot holds) and kept in PSRAM, one slot for the page under the finger and its two neighbours. While a swipe runs, an opaque hidden object (the ghost) sits right above the pager and holds one `lv_image` per slot. LVGL finds the ghost as the covering object of each strip and skips the real pages. A custom image decoder unpacks the rows of the strip being drawn into a 16-row internal RAM buffer, so a swipe frame reads almost nothing from PSRAM.

- The image of the page under the finger is drawn when the finger goes down, unless one younger than 2 s exists. The pages beside it are drawn 120 ms after a swipe settles, one per 30 ms tick, so a swipe starts with nothing left to draw.
- A page that does not fit its slot, or a page coming into view without an image, ends the ghost and the swipe falls back to plain LVGL.
- The ghost shows what the pages looked like up to 2 s before: a live value can jump when the swipe ends.
- All of it runs in the LVGL task on core 1.
- The image needs a non-null data pointer to get past LVGL's source check before it asks the decoder: a null one drew nothing (a blank screen while swiping).
- Swipe frames went from 75 to 100 ms to about 60 to 70 ms. Each swipe still has one frame of about 120 ms where the snap animation starts; the cause is not found (docs/backlog.md, REN-10).

Tried and not kept: LVGL drawing straight into the PSRAM frame buffer (direct mode) was about 25 % faster on a still full redraw but no faster in a swipe, and it flickered visibly. The LVGL task on core 0 flickered too (LVGL task, above). Two LVGL draw units gave no gain in a swipe (docs/backlog.md, REN-4). Copying the strips with the GDMA into the frame buffer while LVGL drew into a second draw buffer cut the CPU time of the flush from 22 to 2 ms a frame but saved only about 10 ms, and the panel showed fine horizontal lines and a vertical shift: the copy takes the memory bus the scan-out needs.
How these were measured: a temporary build timed `lv_refr_now` after invalidating the screen, scrolled the pager with `lv_obj_scroll_to_view` and counted `LV_EVENT_REFR_READY` until it arrived, and timed the touch read and the lock waits. It is not in the firmware; rebuild it from this description when the numbers need checking again.

## Designing fast screens

Each rule names what costs time. A dashboard redraws only what changed, except during a swipe, when every frame redraws the whole screen.

1. **Live values get a fixed-size box.** Give a label that changes at 30 Hz a fixed width and height and align its text. A content-sized label changes size with its text, which re-runs the flex layout of its parent and invalidates more than the text.
2. **No transforms.** `style_transform_rotation` and `style_transform_scale` draw the object into a separate layer and transform that layer pixel by pixel on every redraw of its area, a swipe included. For static rotated text, use a pre-rotated image instead.
3. **No transparency effects in live areas.** `style_opa` below 255 on a container, shadows, gradients, blur and blend modes each need a layer or per-pixel math. A full-screen overlay below 255 opacity makes everything under it blend twice on every redraw: keep such overlays for rare states.
4. **Opaque backgrounds.** An opaque page background lets LVGL skip drawing what is behind it. Keep page grounds at `bg_opa` 255.
5. **Few fonts, bitmap where it counts.** Tiny TTF rasterises each glyph on first use and keeps up to 128 per font in the LVGL heap. A 184 px digit is around 20 KB there. Each font size is a separate font with its own cache. Big numbers use a bitmap font limited to the glyphs used: the speed digits do (docs/ui.md, The look).
6. **Arcs cost their area.** An arc redraws the region between its old and new angle. Thick, large arcs updating at 30 Hz are the most expensive gauges; bars are cheaper. Square ends (`arc_rounded` false) are cheaper than round ones.
7. **Images in RGB565.** Opaque images as RGB565; RGB565A8 only when they need alpha; never ARGB8888. No runtime scaling or rotation.
8. **Small pages.** A swipe draws two pages per frame. Fewer objects per page means a smoother swipe.
9. **Update only on visible change.** Subjects are written only when the shown value changes (`src/logic/dashboard`). Keep it that way: rounding to what the screen shows is what keeps redraws small.
