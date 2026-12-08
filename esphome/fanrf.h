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

// ---- Receive side: decode frames from the physical remote so Home Assistant can follow it ----
#include "esphome/components/remote_base/remote_base.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

static const char *const FANRF_ADDR = "0111110100100101";

// Latest valid frame from the remote, picked up by an interval in the YAML
inline std::string &fanrf_rx_bits() { static std::string s; return s; }
inline uint32_t &fanrf_rx_ms() { static uint32_t t = 0; return t; }
inline bool &fanrf_rx_new() { static bool b = false; return b; }
// Set while this device is transmitting (and shortly after), so it does not decode its own frames
inline uint32_t &fanrf_tx_until() { static uint32_t t = 0; return t; }

class FanRfDumper : public esphome::remote_base::RemoteReceiverDumperBase {
 public:
  bool dump(esphome::remote_base::RemoteReceiveData src) override {
    if (esphome::millis() < fanrf_tx_until()) return false;
    const auto &d = src.get_raw_data();
    size_t i = 0;
    while (i < d.size() && d[i] < 0) i++;   // first item should be the leading mark
    i++;
    std::string bits;
    while (i < d.size()) {
      int32_t sp = d[i] < 0 ? -d[i] : 0;
      int32_t mk = (i + 1 < d.size() && d[i + 1] > 0) ? d[i + 1] : 0;
      if (!sp) break;
      if (!mk) {   // last bit's mark can be cut off by the idle gap: classify by the space alone
        if (sp > 560 && sp < 860) bits += '1';
        else if (sp > 200 && sp < 480) bits += '0';
        break;
      }
      if (sp > 200 && sp < 480 && mk > 560 && mk < 860) bits += '0';
      else if (sp > 560 && sp < 860 && mk > 200 && mk < 480) bits += '1';
      else return false;
      i += 2;
    }
    if (bits.size() != 26) return false;
    if (bits.compare(0, 16, FANRF_ADDR) != 0) return false;
    fanrf_rx_bits() = bits;
    fanrf_rx_ms() = esphome::millis();
    fanrf_rx_new() = true;
    return false;
  }
};

// Decode the 10-bit tail of a frame: nibble (0 off, 1-6 speed, 11-13 breeze), summer, function
struct FanRfFrame { int nib; bool summer; int func; };
inline FanRfFrame fanrf_parse(const std::string &b) {
  auto bin = [&](int from, int n) { int v = 0; for (int k = 0; k < n; k++) v = (v << 1) | (b[from + k] == '1'); return v; };
  FanRfFrame f;
  f.nib = bin(16, 4);
  f.summer = bin(20, 2) == 1;
  f.func = bin(22, 4);
  return f;
}
