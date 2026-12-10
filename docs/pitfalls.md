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
- The PCF8575 used to default to `0x20`, the address of the board's TCA9554. Its probe "found" the TCA9554, then wrote PCF8575 words into the TCA9554's registers, which drive the display and touch reset lines, and failed every read. The search now skips `0x20` (docs/hardware.md, Vehicle IO expander).
- The PCF8575 library keeps the last error until `lastError()` reads it, so a failed write shows up on the next read. Clear it with `lastError()` before the transfer you check.
