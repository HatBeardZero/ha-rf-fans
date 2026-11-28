# ha-rf-fans

Control 433 MHz RF ceiling fans from Home Assistant with an ESP32 and a CC1101 radio, running ESPHome. No cloud, no hub, no replacement fan controller: the ESP32 replays the codes the fan's own remote sends.

| Fan / remote | Status | Details |
|---|---|---|
| UC7225T remote (FCC CHQ7225T), 433.92 MHz | Working | [docs/uc7225t-protocol.md](docs/uc7225t-protocol.md) |
| Hunter 99372 remote (FCC IN2TX45), 434 MHz | Not captured yet | |

## What you get (UC7225T)

- **Fan**: on/off, 6 speeds, direction (summer/winter), Breeze presets 1-3
- **Light**: on/off and dimming (the remote only toggles and holds up/down, so dimming is timed)
- A **Fan Light Dim Range** number to calibrate the dimming sweep time

State is tracked on the ESP (optimistic). The fan accepts absolute speed codes from any state, so commands work even if it was last touched with the physical remote. The light toggle is the exception, so keep the remote put away or the light state can drift.

## Hardware

ESP32 dev board + CC1101 module (SMA antenna), 3.3 V only.

| CC1101 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCK | GPIO18 |
| MOSI | GPIO23 |
| MISO | GPIO19 |
| CSN | GPIO5 |
| GDO0 | GPIO4 (TX) |
| GDO2 | GPIO21 (RX) |

The radio has to be within range of the fan's receiver, which sits in the canopy. Put the ESP32 near the fan on USB power.

## Setup

1. `cd esphome`, copy `secrets.example.yaml` to `secrets.yaml`, fill in Wi-Fi.
2. `esphome run fan-rf.yaml` (on Windows run it from PowerShell, ESP-IDF refuses Git Bash).
3. Add the device in Home Assistant. You get `fan.fan_rf_ceiling_fan`, `light.fan_rf_ceiling_fan_light` and `number.fan_rf_fan_light_dim_range`.
4. Calibrate: set the dim range so a full dim sweep matches your light (the default 6500 ms matched mine).

The remote code address (`0111110100100101`) in `esphome/fanrf.h` is specific to one remote. To use another UC7225T, capture yours (below) and replace it.

## Capturing your own remote

The firmware has `remote_receiver` with `dump:` support and a `send_code` API action. Tools in `tools/` (Python, `pip install aioesphomeapi`; set `FAN_RF_HOST` to the device address):

- `logs.py [seconds]` streams timestamped device logs
- `decode2.py <log>` decodes captured pulse trains into bit frames and groups them per button press
- `send.py <26 bits | 10-bit tail> [repeats]` transmits a code

Find your remote's frequency from its FCC grant (fccid.io). Mine was 433.92 MHz, not the 303.9 MHz I first guessed, and blind frequency sweeps found nothing.

## License

MIT
