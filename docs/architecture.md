# Architecture

How the pieces fit. Entry point: `AGENTS.md`. Folders: `docs/code/layout.md`.

## Boot

`setup()` in `src/main.cpp`, in this order:

1. USB serial for logs, `Serial1` for the VESC, I2C, ADC resolution.
2. The board IO expander, buzzer off.
3. Wi-Fi and ESP-NOW (`wled_esp_now_init`). This must come before the display: initialising the radio after the RGB panel crashes the chip (docs/pitfalls.md).
4. The vehicle IO expander, every light off (`vehicle_io.begin`).
5. The display, touch and LVGL (`display_init`), then `ui_init`: fonts, styles, subjects and empty permanent screens.
6. The boot screen and the LVGL task. From here on the panel shows the boot animation.
7. Settings from NVS and the modules that read them, then the repeating tasks below.

Nothing is on the panel until step 6, so only what the boot screen or the hardware order needs comes before it.
The slow part runs behind the boot screen: `task_ui_build` fills one permanent screen per call (`ui_build_next`), then binds the UI (`ui_bindings_begin`, `settings_bindings_begin`, `profile_bindings_begin`) and sets `ui_ready`. Publishing and the settings poll wait for `ui_ready`; the VESC, WLED and the lights do not.
Filling a screen holds the LVGL lock, so the animation stops meanwhile. Each step therefore starts only while the animation stands still (`src/logic/utils/boot_windows.h`, the times of `boot_red.xml`), and from 3.5 s on at any time. LVGL objects are not built on core 0: LVGL has one lock, so the drawing would wait just the same.
The boot screen's own timeline loads the dashboards after 8 s; the firmware does not wait for the VESC to answer before that.

## Threads

Three FreeRTOS tasks matter:

| Task | Core | Runs |
| --- | --- | --- |
| `lvgl` | 1, priority 5, 32 KiB stack in internal RAM | `lv_timer_handler` under `lvgl_mutex`, then sleeps until the next LVGL timer, 1 to 10 ms (docs/rendering.md). Draws, animates, takes the latest touch state, fires UI events |
| Arduino `loopTask` | 1 | The ReactESP `EventLoop` (`runtime.tick()`): every other piece of firmware |
| `touch` | 0, priority 4, 4 KiB stack | Reads the CST820 every 10 ms, runs the samples through `touch::Filter` (`src/logic/utils/touch_filter.h`) and publishes the latest state in one atomic word. LVGL's input callback only reads that word. Never calls LVGL |

The I2C bus is shared by the touch chip, the IO expander, the clock and the vehicle's PCF8575, and a transaction is several `Wire` calls on one shared buffer. Every transaction holds `I2cLock` (`src/utils/i2c.h`). Hold it around the I2C calls only, never while taking `lvgl_mutex`.

Rule 3 follows from this: anything outside the `lvgl` task that touches LVGL takes `lvgl_mutex` through `lvgl_locked`, and touches subjects, not objects.
UI events (a slider moved, a switch flipped) run on the `lvgl` task inside the lock. Their handlers only record intent (a queue, a flag, a settings change) and return; the work happens on the loop.
ESP-NOW's send callback only sets a flag.

## Repeating tasks

Registered on the ReactESP loop in `setup()`:

| Task | Rate | Does |
| --- | --- | --- |
| VESC I/O | every loop tick | Reads all UART bytes into the VESC client, expires timed-out requests (docs/vesc.md) |
| Telemetry poll | 20 Hz | Asks the VESC for values if the previous request is answered or timed out |
| UI publish | 30 Hz | Turns the latest telemetry into display values and writes the subjects that changed |
| Automations | 4 Hz | Evaluates the WLED rules against the latest telemetry and queues a WLED command on a change (docs/wled.md) |
| WLED | every loop tick | One non-blocking radio step for the queued WLED commands: switch the channel or send one packet (docs/wled.md, How it talks) |
| Vehicle | 60 Hz | Polls the switches, runs the light logic, writes the lamps when they change, blinks the turn signals |
| Settings | 1 Hz | Saves settings to NVS once they have been unchanged for 2 s |
| Perf log | 0.1 Hz | Heap, PSRAM, internal RAM, the LVGL heap and the `lvgl` stack in the debug log (docs/rendering.md, Measuring) |

## Data flow

```
UART bytes ──> vesc::Client ──> vesc::Telemetry (latest values, link state)
                                     │
                     ┌───────────────┼──────────────────┐
                     v               v                  v
               UI publish       Automations        (later: logger)
                     │               │
               LVGL subjects    WLED command queue ──> ESP-NOW
                     │
               generated screens (bind_value, bind_text, bind_style)
```

Telemetry is the one place that knows the vehicle's state; consumers read it and never ask the VESC themselves.
The screens never read C++ state: they bind to subjects declared in `src/ui/globals.xml` (docs/ui.md, Subjects).
Settings flow the other way: settings screens bind to subjects too, and the settings module observes those subjects and stores what changed (docs/settings.md).

## Link state

The VESC link is one of: `waiting` (no reply since boot), `ok`, `stale` (no reply for 500 ms), `lost` (no reply for 2 s).
The UI shows stale and lost without moving anything: values dim and a red `NO LINK` cap shows at the top edge of the dashboard.
Automations treat lost as its own state (docs/wled.md, Automations).

## Optional parts

The integrator decides which parts a vehicle gets. The firmware runs with any of them missing: an absent part is a normal state, never an error, a stall or a stream of logs.

- **Vehicle IO expander (PCF8575).** Looked for once at boot. If it is absent, the vehicle task returns at once and looks again after 5 s, doubling to at most 60 s. A present expander counts as gone after three failed reads in a row, so one glitch does not drop the lights. Each change is logged once. The rule lives in `module::Presence` (`src/logic/utils/module_presence.h`), which any other optional I2C part reuses.
- **VESC.** Never blocks: requests time out on their own and the link goes `waiting` or `lost`. While nothing answers, telemetry polls at 2 Hz instead of 20 Hz, so a VESC plugged in later is seen within half a second.
- **VESC BMS.** Read through the VESC, never directly. Asked only while the VESC answers, and while no BMS does at 1 s, doubling to 15 s. Without a BMS, or when its values stop changing, the VESC's own battery figures are used and nothing is logged as an error. The change is logged once (docs/vesc.md, BMS).
- **WLED.** ESP-NOW broadcasts carry no reply, so a missing WLED cannot be seen and costs nothing. Commands go out only when an automation changes state or the rider asks; turn WLED off in the settings to stop them.
