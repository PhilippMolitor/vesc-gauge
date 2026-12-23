# WLED

Steering a WLED light controller over ESP-NOW, and the automations that pick its effect. Entry point: `AGENTS.md`. Code: `src/wled_esp_now/` (radio and `wled_service` glue), `src/logic/automations/` (rules and the WiZmote packet, headless). Tests: `test/test_automations/`, `test/test_wizmote/`.

## How it talks

WLED accepts the ESP-NOW packets of a Philips WiZmote remote. The gauge pretends to be one: it sends WiZmote button packets, WLED maps each button code to an action.
No pairing handshake and no Wi-Fi network: the gauge stays in station mode, unconnected, and sends to the broadcast address.

The packet (`wled_wizmote_packet`, 13 bytes): program byte (`0x91` for power on, `0x81` otherwise), a 32-bit sequence number (LSB first; WLED drops a packet whose number equals the last one it took, which filters the repeats; the gauge starts it at a random value so the first packet after a reboot is not dropped), button data type `0x32`, the button code, battery data type `0x01`, a battery level, four unused bytes.
Each packet is sent three times, because ESP-NOW broadcasts have no acknowledgement; the next send waits for the send callback of the last one, or 10 ms.
Sending never blocks: `wled::Sender` (`src/logic/automations/wled_sender.h`, headless) is a state machine that the main loop polls every tick through `wled_esp_now_tick`. Each poll does at most one radio step, switching the channel or handing one packet to ESP-NOW, and waiting for the callback is a state, not a loop. Buttons queue in it (15 at most; more are dropped and logged).

### Channel

ESP-NOW only reaches a receiver on the same Wi-Fi channel. WLED sits on the channel of the network it joined.
Channel `0` (automatic, the default) sends every packet on channels 1 to 14 in turn: 42 sends, tens of milliseconds per button, spread over loop ticks, but it finds WLED anywhere. A fixed channel sends only there. The settings screen offers both (docs/settings.md).

### WLED side

In WLED: Config, WiFi Setup, enable ESP-NOW, and enter the gauge's MAC address as the linked remote. The settings screen shows that MAC.
Upload `remote.json` (repository root) to WLED's file system (`/edit`). It keeps the stock WiZmote buttons and adds the codes this firmware relies on:

| Code | Action | Why |
| --- | --- | --- |
| 1, 2 | Power on, off | Stock |
| 4 | Power toggle | Extension |
| 16 to 31 | Preset 1 to 16 | 16 to 19 stock, 20 to 31 extension |
| 64 to 73 | Absolute brightness 1 to 10 (5, 33, 61, 88, 116, 144, 172, 199, 227, 255) | Extension. Stock WiZmote only has relative steps, which drift when a packet is lost; absolute levels are idempotent |
| 8, 9 | Brightness down, up by 25 | Stock, unused by automations |

Every WLED used with this firmware needs that `remote.json`. The codes are `wled_wizmote_cmd` in `wled_esp_now.h`.

## Automations

The automations pick one WLED look from what the vehicle is doing. They are pure C++ (`automations::Engine`), fed with telemetry and the clock at 4 Hz, and they return a command list only when the chosen look changes (docs/architecture.md, Repeating tasks).

### States

The vehicle is in exactly one state, the first that holds in this order:

| Priority | State | Holds when | Leaves when |
| --- | --- | --- | --- |
| 1 | `fault` | The VESC reports a fault code | No fault for 2 s |
| 2 | `link_lost` | The VESC link is lost | The link is back |
| 3 | `hot` | Motor or FET temperature at or above its warn limit | Both 5 °C below their limits |
| 4 | `regen` | Battery power at or below minus the regen threshold (default 300 W) for 300 ms | Above half the threshold |
| 5 | `fast` | Speed at or above the fast threshold (default 40 km/h) | 3 km/h below it |
| 6 | `riding` | Speed at or above 3 km/h | Below 2 km/h |
| 7 | `idle` | Otherwise, after the idle delay (default 5 s) | Speed at or above 3 km/h |

A state may only be left after it held for 1 s, except to a state of higher priority, so a look never flickers.
Each state can be turned off; an off state is skipped and the next one down applies.

### Looks

Each state has a look: a WLED preset (1 to 16, or none to keep the current effect) and a brightness (off, 1 to 10 for the absolute levels, or keep).
On a change the engine emits, in order: power on (when coming from off), the preset, the brightness, or only power off when the brightness is off. Unchanged parts are not sent.
With speed brightness on, `riding` scales brightness from its own level up to level 10 between 3 km/h and the fast threshold.

Defaults: `idle` preset 1 at level 3, `riding` preset 2 at level 6, `fast` preset 3 at level 10, `regen` preset 4 at level 8, `hot` preset 5 at level 10, `link_lost` keep at level 2, `fault` preset 6 at level 10. Store matching presets in WLED or change the looks on the settings screen.

### Manual control

The settings screen's WLED page has a light on switch and a brightness stepper. Using them, or a state's test button on the LOOKS page, pauses the automations until the vehicle changes state, so a manual choice is not overwritten at the next tick. The next state then sends its whole look, since WLED may show anything after manual use.
Turning WLED off in settings drops queued commands and sends nothing; turning automations off stops them, and turning them on again sends the current look in full.
