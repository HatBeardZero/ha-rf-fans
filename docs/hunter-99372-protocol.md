# Hunter 99372 remote (living room) - capture notes

Captured 2026-12-08 with `esphome/hunter-capture.yaml` on the living-room ESP32 + CC1101 (433.92 MHz, OOK, 812 kHz filter).
The remote (FCC IN2TX45, 434 MHz, buttons: light, fan, up, down) was heard fine at 433.92.

## Frame
One press = 2-4 identical frames, about 118 ms apart. Holding a button for about 1 s gave 4 frames (light).

Each frame (78 mark/space pairs):
- preamble: 12 short marks (about 400 us) with short spaces
- sync gap: about 5.3 ms space
- 65 data bits, PWM with a constant bit period (about 1.2 ms):
  - bit 1 = long mark (about 820 us) + short space (about 400 us)
  - bit 0 = short mark + long space
- trailing gap: about 8.1 ms

## Codes (65 bits; first 43 are common to all four buttons)
Common: `1001011010010010000010100110100000000011100`

| Button | Last 22 bits |
|---|---|
| light | `1100000000110011111111` |
| fan   | `0000100011111111011100` |
| up    | `1000000001110111111110` |
| down  | `1000000010110111111101` |

Every press of a button sends the same frame (seven light presses, four to five of each other button were identical),
so the remote carries no state, unlike the UC7225T bedroom remote.

## What the buttons do (verified 2026-12-08 by transmitting from `esphome/hunter-rf.yaml`, 3 frames per press)
- light: toggles the light (it turned on at the first press; off by a second press not yet tested)
- fan: power toggle, the fan resumes its last speed (a speed-cycle theory was wrong: six presses alternated on/off)
- up: fan one step faster; the light does not react
- down: fan one step slower; the light does not react

The fan is slow to ramp, so judge each press after about 15 s.

- Three speeds: slow, medium, fast. The light is on/off only (no dimming).
- Down at slow turns the fan off. Up at fast does nothing.
- The fan button powers it on at its last speed, which cannot be read, so `hunter-rf.yaml` presses Up twice after every power-on
  (ends at fast, a known state) and then steps down to the requested speed.
- The board also listens to the real remote and follows its presses (power toggles mark the speed unknown again).

Raw capture: `hunter1.log` (scratch, not committed).
