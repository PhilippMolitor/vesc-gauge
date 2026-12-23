# Pitfalls

Mistakes made once, and the rule that prevents the next one. Entry point: `AGENTS.md`. Keep each entry to "what happened" and "rule". Add one in the same change as the fix.

## The chip crashed when Wi-Fi started after the display

What happened: initialising Wi-Fi and ESP-NOW after `display_init` crashed the ESP32-S3 at boot.

Rule: `wled_esp_now_init` runs before `display_init` in `setup()`. Keep the comment there.

## The shell wrapper hid output

What happened: the local shell rewrites `cat`, `git diff`, `find` and others through `rtk`, which shortens and reformats output (C files came back as brace skeletons), so code looked different from what was on disk.

Rule: read source with the editor's file reader, not `cat`. To see raw command output use `rtk proxy <command>`.

## A VESC reply was matched to the wrong request

What happened (in the first library): replies were handed to whichever callback was registered for their command, with no notion of a pending request, so a reply that came after a timeout looked like a fresh answer and a second request for the same command could not be told apart.

Rule: one request in flight per reply command, a timeout per request, and listeners for everything else (docs/vesc.md, Matching rules).
## The IO expander probed the board's own chip

What happened: the PCF8575 defaulted to `0x20`, the address of the board's TCA9554. The probe found the TCA9554, wrote PCF8575 words into its registers (which drive the display and touch reset lines) and then failed every read, retrying every 2 s with a warning. The PCF8575 library also keeps the last error until `lastError()` reads it, so a failed write showed up as a failed read.

Rule: the search skips `0x20` (docs/hardware.md, Vehicle IO expander), and code clears `lastError()` before the transfer it checks.

## WLED sending stalled the main loop for seconds

What happened: each WiZmote button was sent with a busy wait of up to 10 ms per send for the ESP-NOW callback, 3 repeats on each of 14 channels on automatic channel. Several queued buttons held the main loop for 0.4 to 3.2 s, delaying VESC reads and lights.

Rule: nothing on the main loop waits for the radio. Radio work is a state machine polled every tick (`wled::Sender`), one step per poll.

## A swipe on settings flipped the row it started on

What happened: in the simulator a sideways swipe over a settings row both ran the gesture and, on release, clicked the row, so leaving settings flipped a toggle. A swipe that started on a scrolling list did nothing at all, because LVGL took it for an elastic sideways scroll.

Rule: `ui_nav_on_gesture` calls `lv_indev_wait_release` on every gesture, and every list on a screen with sideways gestures scrolls vertically only (`lv_obj_set_scroll_dir`). Check a new screen's swipes in the simulator starting on a button, a row and empty space.

## The screen stayed blank for 10 seconds after power-on

What happened: `setup()` needed 10.6 s before the LVGL task could draw the boot screen (serial log of a release build, on USB). Neither the VESC nor the IO expander is part of the cause. In LVGL 9.5 every label that has no layout yet keeps a callback in the display's event list, and every change to any object sends `LV_EVENT_REFR_REQUEST` through the whole list. `ui_init` builds all permanent screens in one go, so 476 labels piled up and the list was walked 7.4 million steps (counted on the host), in PSRAM.

Rule: `ui_build_next` (`src/ui/ui.c`) ends those walks early while it fills a screen, then lays the screen out, which empties the list. That leaves about 0.4 million steps. The boot screen is drawn before any of it (docs/architecture.md, Boot). `test/test_ui_init/` (`env:ui-tests`) fails when the walks come back or the screens are filled too early. Create many labels at once only inside such a block.
