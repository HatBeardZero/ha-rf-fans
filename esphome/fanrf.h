#pragma once
#include <string>
#include "esphome/components/fan/fan.h"

// 26-bit frame: 16-bit address + state nibble + airflow (01 summer / 10 winter) + function nibble
inline std::string fanrf_bits(int nib, bool summer, int func) {
  std::string s = "0111110100100101";
  for (int i = 3; i >= 0; i--) s += ((nib >> i) & 1) ? '1' : '0';
  s += summer ? "01" : "10";
  for (int i = 3; i >= 0; i--) s += ((func >> i) & 1) ? '1' : '0';
  return s;
}

// State nibble for the fan's current state: 0 off, 1-6 speed, 11-13 breeze level 1-3
inline int fanrf_nibble(esphome::fan::Fan *f) {
  if (!f->state) return 0;
  if (f->has_preset_mode()) {
    int lvl = f->get_preset_mode().c_str()[7] - '0';  // "Breeze N"
    if (lvl < 1) lvl = 1;
    if (lvl > 3) lvl = 3;
    return 10 + lvl;
  }
  int sp = f->speed;
  if (sp < 1) sp = 1;
  if (sp > 6) sp = 6;
  return sp;
}

// Summer (air blows down) = FORWARD, winter (air pulled up) = REVERSE
inline bool fanrf_summer(esphome::fan::Fan *f) {
  return f->direction == esphome::fan::FanDirection::FORWARD;
}
