# VESCGauge

Firmware for a round 480 by 480 touch display (Waveshare ESP32-S3-Touch-LCD-2.1) that works as the instrument cluster of a VESC-driven vehicle: speed, power, regen, temperatures and battery on swipeable dashboards, lights and turn signals through an IO expander, and WLED lighting automations over ESP-NOW.

## Setup

```bash
mise install
mise exec -- lvglpro login   # once per machine, only to regenerate or screenshot the UI
```

## Common commands

```bash
mise run test      # native unit tests, no board needed
mise run build     # debug firmware
mise run ui        # regenerate lib/ui from XML
mise run ui-shots  # render screens to build/shots/
mise run sim-serve # the UI in a browser at http://localhost:8480
mise run flash     # upload to a connected board
mise run monitor   # serial monitor
```

## Docs

Start at `AGENTS.md`; everything else is in `docs/`.
