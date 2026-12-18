# VESC

Talking to the VESC: framing, commands, the async client, telemetry. Entry point: `AGENTS.md`. Code: `lib/VESC/src/`. Tests: `test/test_vesc/`.
The VESC firmware source the protocol was read from is cloned (gitignored) in `vesc/`; command numbers are in `vesc/datatypes.h`, replies in `vesc/comm/commands.c`.

## The problem

The VESC protocol is request and reply without request ids.
A reply says which command it answers (its first byte) and nothing else, so two requests for the same command cannot be told apart.
Replies to different commands may come back in any order, a reply may never come (a lost byte, a busy controller), and the VESC also sends packets nobody asked for (`COMM_PRINT` text, `COMM_LISP_PRINT`, app data).
The library has to keep several requests in flight, match each reply to the right one, time out the ones that never come, and hand everything else to whoever listens.

## Framing

A frame on the wire:

| Bytes | Content |
| --- | --- |
| 1 | Start: `2` for a length below 256, `3` for a 16-bit length, `4` for a 24-bit length |
| 1, 2 or 3 | Payload length, big-endian. A longer form is only valid for a length that needs it |
| n | Payload: command id, then the command's fields, big-endian |
| 2 | CRC-16/XMODEM of the payload, big-endian |
| 1 | End: `3` |

`vesc::Decoder` turns bytes into payloads. It keeps a linear buffer of one maximum frame (`vesc::MAX_PAYLOAD` = 512 bytes plus framing) and, after every byte, tries to read a frame at the buffer's start.
A wrong start byte, a length in the wrong form, a length above the cap, a wrong end byte or a wrong CRC drops exactly one byte and tries again from the next one. So a real frame that starts inside a broken one is still found, and garbage is skipped in at most one pass per byte.
A noise byte that looks like a start with a long length makes the decoder wait for that many bytes. When the line goes quiet for 20 ms with bytes buffered, the client calls `Decoder::resync`, which drops one byte and looks again, so complete frames behind a false start are not held back.
A payload is handed out as a pointer and length that are valid only during the call.
`vesc::encodeFrame` writes a frame into a caller's buffer and refuses one that does not fit.

## Commands

Ids are `vesc::Command` (the full list from `datatypes.h`). Encoders and parsers are free functions in `vesc/commands.h`; each parser takes a payload and returns `false` on a short or malformed one, never reading past its end (`vesc::Reader` checks every read and latches a failure).

| Command | Id | Used for | Reply parsed into |
| --- | --- | --- | --- |
| `FW_VERSION` | 0 | Handshake: firmware major and minor, hardware name, UUID | `FirmwareInfo` |
| `GET_VALUES` | 4 | Raw values of the VESC on UART | `Values` |
| `GET_VALUES_SELECTIVE` | 50 | The same, only the fields of a mask | `Values` (with its mask) |
| `GET_VALUES_SETUP` | 47 | Values in vehicle terms: speed in m/s from the VESC's wheel setup, battery level, totals over every VESC on CAN | `SetupValues` |
| `GET_VALUES_SETUP_SELECTIVE` | 51 | The same, only the fields of a mask: what telemetry polls | `SetupValues` (with its mask) |
| `GET_MCCONF_TEMP` | 91 | The temporary motor limits a profile changes: current and brake scale, ERPM, duty, power and input current limits, then poles, gear ratio, wheel diameter | `McconfTemp` |
| `SET_MCCONF_TEMP` | 48 | Writes those limits; the reply is a bare acknowledgement | ack only |
| `BMS_GET_VALUES` | 96 | What the VESC knows of a VESC BMS on its CAN bus: pack voltage and current, cells, temperatures, state of charge | `BmsValues` |
| `ALIVE` | 30 | Keep-alive for control commands | no reply |
| `PING_CAN` | 62 | Which CAN ids answer | list of ids |
| `PRINT`, `LISP_PRINT` | 21, 135 | Text the VESC sends on its own | the text |
| `SET_CURRENT`, `SET_CURRENT_BRAKE`, `SET_DUTY`, `SET_RPM`, `SET_HANDBRAKE` | 6, 7, 5, 8, 10 | Encoders only. The firmware sends none of them (AGENTS.md, rule 11) | no reply |

Selective replies start with the mask the VESC echoes back; a field is present only if its bit is set, so the parser walks the mask in bit order.
Every value field of `Values` and `SetupValues` is in SI units after parsing (A, V, °C, m/s, m, Wh, Ah).

## The client

`vesc::Client` (`vesc/client.h`) owns the link: an Arduino `Stream` for bytes, a clock function for milliseconds, the decoder and a table of pending requests.
It is single-threaded: call it only from the main loop (docs/architecture.md, Threads).

```cpp
vesc::Client client;
client.begin(&Serial1, millis);
client.request(vesc::Command::FW_VERSION, {}, [](vesc::Status s, vesc::Packet p) {
  vesc::FirmwareInfo fw;
  if (s == vesc::Status::OK && vesc::parseFirmwareInfo(p, fw)) { /* ... */ }
});
client.listen(vesc::Command::PRINT, [](vesc::Packet p) { /* text from the VESC */ });
// every loop tick:
client.poll();
```

### Matching rules

1. **One request in flight per reply command.** The protocol gives a reply nothing but its command id, so a second request for the same command while one is pending is refused with `Status::BUSY` and nothing is sent. Requests for different commands run side by side; the table holds `vesc::MAX_PENDING` (8).
2. **A reply goes to the pending request of its command.** Order between commands does not matter: a `FW_VERSION` reply that overtakes a `GET_VALUES` reply completes the right request.
3. **Every packet goes to its listeners**, whether it answered a request or not. Telemetry listens instead of only waiting for its own callback, so a reply that comes after its request timed out still updates the screen.
4. **A packet nobody asked for and nobody listens to** is counted (`Stats::unsolicited`) and dropped. `PRINT` and `LISP_PRINT` text goes to the debug log by default.
5. **A request times out** after its own timeout (default 100 ms) and its callback gets `Status::TIMEOUT` from `poll()`. A reply that comes later is no longer matched to it (rule 3 still applies).
6. **Callbacks run inside `poll()`**, on the loop. A request's slot is freed before its callback runs, so a callback may send the next request at once.
7. **A command without a reply** (`ALIVE`, the setters) is sent with `send`, never `request`, and takes no slot.

A late reply that arrives after a new request for the same command was sent completes the new one. For the read commands the gauge uses that is harmless: it carries the same kind of data, just older by less than a timeout.

### Where unsolicited packets go

The VESC firmware (`commands_process_packet` in `comm/commands.c`) remembers the interface that sent it the last command (`send_func`).
A reply always goes back to the interface that asked, so replies never cross between UART, USB, BLE and CAN.
Everything the VESC sends on its own goes to that last interface: `PRINT` and `LISP_PRINT`, `CUSTOM_APP_DATA` from a Lisp script's `send-data`, plots (`PLOT_*`), `ROTOR_POSITION`, `EXPERIMENT_SAMPLE`, log streams (`LOG_*`) and BMS forwards.
Two consequences:

- The gauge hears unsolicited packets only while it is the last to talk. Telemetry polling at 20 Hz keeps it so.
- While VESC Tool or a phone app is connected on another interface, the gauge's polling pulls those packets away from it: its terminal and plots go quiet. Pause telemetry when configuring the VESC.

### CAN

`Client::setCanId(id)` makes every later frame `FORWARD_CAN, id, command, ...`. The VESC on UART forwards it and sends the target's reply back unwrapped, so matching does not change.
Telemetry does not need it on a multi-VESC vehicle: `GET_VALUES_SETUP` already sums currents and power over every VESC on the bus.

### Stats

`Client::stats()` counts frames sent and received, CRC and framing errors, timeouts, refused requests and unsolicited packets. The debug log prints them every 10 s.

## Telemetry

`vesc::Telemetry` (`vesc/telemetry.h`) sits on a client and keeps the latest state of the vehicle:

- On start, and again after the link was lost, it asks `FW_VERSION` until it gets an answer.
- Then every 50 ms it asks `GET_VALUES_SETUP_SELECTIVE` with the fields the gauge uses (temperatures, motor and battery current, duty, eRPM, speed, voltage, battery level, energy used and regenerated, distance, fault, number of VESCs, odometer, uptime). If the previous request is still pending it skips the turn: no request piles up behind a slow link.
- It holds the last `SetupValues`, the firmware info, and the time of the last reply, and reports the link as `waiting`, `ok`, `stale` (500 ms without a reply) or `lost` (2 s) (docs/architecture.md, Link state).

- On link-up and every minute it asks `GET_MCCONF` for the thermal limits (below).

- While the VESC answers it also reads the BMS (next section).

Derived values the screens and automations need are computed from it, not by each consumer: battery voltage, battery current, battery power in W (`voltage × current`, negative while regenerating), speed in the rider's unit, battery percent. The battery figures come from the BMS while one answers, else from the VESC (`Derived::batterySource`).

## BMS

The gauge never talks to a BMS. A VESC BMS sends its values on the CAN bus, the VESC keeps the latest, and `BMS_GET_VALUES` reads them from the VESC over the same UART. Polling only, no script on the VESC.

- **The VESC always answers**, with or without a BMS. Without one the CAN id is 255 and every value is zero. `BmsValues::present()` tells the two apart: a CAN id other than 255 and a pack voltage of at least 1 V.
- **Asked only while the VESC link is ok.** While a BMS answers, every 100 ms (`bmsPollMs`). While none does, after 1 s, then 2, 4 and so on up to 15 s, so a build without a BMS pays almost nothing and one that powers up late is found within seconds. A link loss starts the search over: the VESC may have been swapped.
- **Fresh or not.** The reply carries no age, and the VESC keeps the last values when the BMS goes quiet. Values count only while a reply came within 1 s (`bmsStaleMs`) and the reply changed within 5 s (`bmsFrozenMs`). A byte-identical reply for 5 s means the pack stopped updating; a live BMS always moves in the last digits of its voltage and current. When values stop counting nothing is shown or logged as an error: the VESC's figures take over again.
- **What the BMS wins.** Pack voltage (`vTot`), battery current (`iIn`, positive while discharging, the VESC's own sign), and so battery power, and the state of charge (`soc`). Everything else stays the VESC's: speed, motor figures, temperatures, fault, and the energy and distance counters (the trip baselines are built on the VESC's counters).
- **State of charge not yet known.** Until the BMS's SoC frame arrives the VESC sends 0 for SoC and for SoH. Then the voltage and current come from the BMS and the percent still from the VESC's battery level.
- **Shown on the BMS stats page** (docs/ui.md, BMS page): pack voltage and current, state of charge and health, every cell voltage with min, max and spread, balancing cells, the hottest cell, the temperature sensors and the status text. `telemetry_get().bms()` holds them while `bmsActive()`. Humidity and pressure are parsed and not shown.
- **Unsolicited BMS packets.** With the VESC's BMS forwarding set to any interface it sends `BMS_FWD_CAN_RX` frames to the last interface that talked to it. The gauge counts and drops them (`Stats::unsolicited`).
- The reply layout is read from `bms_process_cmd` in `bms.c`: six floats, cells and balancing, temperatures, humidity, hottest cell, SoC and SoH, CAN id, then totals, pressure, data version and status text on newer firmware. A reply that ends after the CAN id still parses.
- Not checked against a real BMS: the sign of `iIn` (the VESC's Lisp docs say the IC current is negative while charging, so positive is discharge, like the VESC's input current), and the reply timing with the motor running. Check both on the bench (backlog VESC-3).

## Thermal limits

The VESC cuts motor current itself when the motor or the FETs get hot (`update_override_limits` in `motor/mc_interface.c`). The gauge reads the same limits, so its temperature states match what the rider feels.

- Each of motor and FET has a start and an end temperature (`l_temp_motor_start`, `l_temp_motor_end`, `l_temp_fet_start`, `l_temp_fet_end`). Between them current falls linearly from full to zero. From the end the VESC stops with an over-temperature fault.
- Drive current ramps down earlier than braking current: `l_temp_accel_dec` (0 to 1, default 0.15) pulls both temperatures towards 25 °C. With 85 to 120 °C and 0.15, drive power falls from 76 °C and is gone at 105.75 °C, while braking lasts to 120 °C. `vesc::driveRamp` computes this, and the gauge shows the drive ramp.
- There is no small command for these values. `GET_MCCONF` returns the whole motor config (about 490 bytes) in a layout that changes with every firmware. The limits sit after the same 63 bytes since 5.03: one byte each from 6.05, float16 with scale 10 before. `parseThermalLimits` picks the layout from the config signature (5.03 to master of December 2026 are known), else from the firmware version, and refuses values that are not plausible.
- Telemetry asks on link-up, after `FW_VERSION`, then every 60 s, with a 300 ms timeout and a retry every 5 s. The last good limits stay in use meanwhile. The VESC announces no config change on UART: VESC Tool's write is answered only on the port that sent it, so polling is the only way to see new limits. The one exception, the config the VESC sends after a motor detection, goes to the last port that talked, and telemetry takes it when that was the gauge.
- A first reply it cannot read stops the asking until the next link-up. A link loss clears the limits, so a swapped VESC is read again.
- Without the limits the gauge uses the settings' fallback ramps (docs/settings.md).

## Profiles

A profile is what the VESC app calls a motor profile: a scale on the motor current and on the braking current. The gauge keeps four (docs/settings.md) and shows which one the VESC runs. They work through `COMM_GET_MCCONF_TEMP` and `COMM_SET_MCCONF_TEMP`, the same commands the app uses. The headless logic is `vesc::ProfileSwitcher` in `lib/VESC/src/vesc_profile.*`; tests are in `test/test_vesc_profile/`.

- **Set** (until reboot) sends `SET_MCCONF_TEMP` with `store` off: the VESC runs the new limits until it restarts. **Set as default** sends it with `store` on: the VESC writes them to its flash. The first tap on Set as default only arms the button ("Tap again to store"); a second tap on the same profile within 3 s writes. Flash writes are rare and survive a power cycle, so they get a second tap.
- `SET_MCCONF_TEMP` replaces every field it carries, so a write starts with a fresh `GET_MCCONF_TEMP` read and changes only the two scales (`l_current_max_scale` for motor, `l_current_min_scale` for braking). Everything else in the reply goes back as read. Speed and power limits are not part of a profile yet (backlog VESC-4).
- After every write the switcher reads the limits again and compares them with what it sent. Only a match counts as done; a reply that never came, a malformed reply or a mismatch is shown as failed. `forward_can` is on, so every VESC on the CAN bus takes the profile; the write is acknowledged (`ack`).
- The reply uses the `float32_auto` encoding (`Reader::f32Auto`, `Writer::f32Auto`, checked against the firmware's `buffer.cpp`). `parseMcconfTemp` refuses short replies, NaN, scales outside 0 to 1 and duty outside −1 to 1.
- Polling only. Every 15 s while the link is up, a read of `GET_MCCONF_TEMP` tells which slot the VESC runs: the live scales match a slot within 0.006, else it is custom. A reply it cannot read three times in a row stops the asking until the next link-up. A link loss clears the live state.
- Nothing is sent while the link is not ok or the vehicle moves (`veh_moving`): the buttons show that instead. The gauge never sends a profile on its own.
- Needs a VESC firmware that knows these commands (5.x and 6.x do). A VESC that does not answer shows "Custom" or nothing and the buttons fail without a stall.

## In the firmware

`src/telemetry/telemetry.h` owns the one `Client` on `Serial1`, the one `Telemetry` and the one `ProfileSwitcher` (`telemetry_profiles()`; `src/ui_bindings/profile_bindings.cpp` drives it). Other modules read `telemetry_get()` on the main loop: `link()`, `values()`, `derived()`, and `sequence()` to tell whether anything changed since they last looked. `telemetry_tick()` runs on every loop tick (`runtime.onTick`). VESC `PRINT` text and the firmware version go to the log; the link counters are in the 10 s debug log.

## Testing

`test/test_vesc/` runs on the host (`mise run test`) against `TestStream`, an in-memory `Stream`, and a fake clock.
It covers framing (all three length forms, every rejection, resync inside a broken frame, frames split across reads), every parser against payloads built the way `commands.c` builds them (full and selective masks, short payloads), and the client: replies out of order, a reply for an unknown command, busy refusal, timeouts, late replies, a callback that sends a new request, CAN forwarding, and the stats.
What the tests cannot cover: a real VESC's timing and firmware differences. Check on the bench with the VESC on the stand before riding.
