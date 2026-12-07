# Enclosure

Parametric OpenSCAD case for an ESP32 38-pin DevKit (USB-C) plus a blue E07-M1101D CC1101 433 MHz module with SMA antenna. No soldering: the boards are joined with female-female jumpers.

- `fan-rf-case.scad`: set `part` to `base`, `lid`, `testplate` or `preview`.
- `base.stl`, `lid.stl`, `testplate.stl`: exported parts. PLA, 100% infill, no supports. Base floor-down, lid flat.
- `testplate.stl`: print this first. A 2 mm plate with posts at both boards' mounting holes, to check the fit.

Measurements used (mm): ESP32 board 51.74 x 29, holes 47.1 x 23.4 centred; CC1101 board 28 x 15, two holes 9.6 apart across the width, 8 in from the SMA end. The ESP32's pin headers hang about 8.7 mm below the board, hence 10 mm posts. The hole spacing was cross-checked against two community Printables models (read only, no geometry copied) and confirmed with the test plate.
