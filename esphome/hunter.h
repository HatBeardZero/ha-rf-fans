#pragma once
#include <string>
#include "esphome/components/remote_base/remote_base.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

// Hunter 99372 remote: 65-bit PWM frames. The first 43 bits are common to every button, the last 22 pick the button.
// (decoded 2026-12-08, see docs/hunter-99372-protocol.md)
static const char *const HUNTER_PREFIX = "1001011010010010000010100110100000000011100";
static const char *const HUNTER_LIGHT = "1100000000110011111111";
static const char *const HUNTER_FAN = "0000100011111111011100";
static const char *const HUNTER_UP = "1000000001110111111110";
static const char *const HUNTER_DOWN = "1000000010110111111101";

// Button seen by the receiver: 0 none, 1 light, 2 fan, 3 up, 4 down
inline int &hunter_rx_button() { static int b = 0; return b; }
inline uint32_t &hunter_rx_ms() { static uint32_t t = 0; return t; }
// Deaf while this device is transmitting (and shortly after), so it does not decode its own frames
inline uint32_t &hunter_tx_until() { static uint32_t t = 0; return t; }

class HunterDumper : public esphome::remote_base::RemoteReceiverDumperBase {
 public:
  bool dump(esphome::remote_base::RemoteReceiveData src) override {
    if (esphome::millis() < hunter_tx_until()) return false;
    const auto &d = src.get_raw_data();
    size_t i = 0;
    while (i < d.size() && !(d[i] < -3000 && d[i] > -7000)) i++;   // the ~5.3 ms sync gap after the preamble
    if (i >= d.size()) return false;
    i++;
    std::string bits;
    while (i < d.size() && d[i] > 0) {
      int32_t mk = d[i];
      int32_t sp = (i + 1 < d.size() && d[i + 1] < 0) ? -d[i + 1] : 0;
      if (sp == 0 || sp > 3000) break;   // stop pulse
      if (mk > 600 && mk < 1100 && sp > 200 && sp < 650) bits += '1';
      else if (mk > 200 && mk < 650 && sp > 600 && sp < 1100) bits += '0';
      else return false;
      i += 2;
    }
    if (bits.size() != 65) return false;
    if (bits.compare(0, 43, HUNTER_PREFIX) != 0) return false;
    std::string tail = bits.substr(43);
    int b = tail == HUNTER_LIGHT ? 1 : tail == HUNTER_FAN ? 2 : tail == HUNTER_UP ? 3 : tail == HUNTER_DOWN ? 4 : 0;
    if (b == 0) return false;
    hunter_rx_button() = b;
    hunter_rx_ms() = esphome::millis();
    return false;
  }
};
