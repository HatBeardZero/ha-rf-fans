# UC7225T / CHQ7225T protocol

Decoded with a CC1101 and ESPHome's `remote_receiver`, then verified by transmitting to the fan.

## Radio

- 433.92 MHz (FCC grant), OOK/ASK
- Frames repeat about every 50 ms while a button is held; a tap is ~85 frames, light buttons ~16

## Frame

26 bits: a 16-bit address, then 10 bits `[state 4][airflow 2][function 4]`.

Address in the author's remote: `0111110100100101` (yours will differ).

Timings (microseconds): leading mark 316, then per bit:

| Bit | Space | Mark |
|---|---|---|
| 0 | 340 | 660 |
| 1 | 690 | 320 |

Final gap about 23 ms.

## Fields

- **airflow**: `10` winter (red on the remote, pulls air up), `01` summer (blue, blows down)
- **function `0000`**: set power, speed or breeze. State nibble: `0` off, `1`-`6` speed, `11`-`13` breeze levels 1-3
- **function `0100`**: light toggle
- **function `0010` / `0011`**: light up / down. Hold ~40 frames to dim; short taps do nothing. A full sweep takes about 6.5 s (~15 %/s)
- **function `1010` / `1011` / `1100`**: sleep timer 2 h / 4 h / 8 h (from captures, never tested on the fan)

Examples (tail only): speed 3 winter `0011100000`, speed 4 winter `0100100000`, off winter `0000100000`, speed 3 summer `0011010000`.

## Behaviour notes

- The remote only transmits buttons when it believes the fan is on, so start capture passes by turning the fan on.
- The fan accepts absolute codes from any state; it does not depend on the sender's tracked state.
- Verified on the fan: light toggle, off, speeds 1, 3, 4, 6, winter and summer, breeze level 1, light dimming. Not tested: speeds 2 and 5, breeze 2 and 3, timers.
