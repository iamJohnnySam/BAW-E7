// What this board may send to the car. Plain C++ with no ESP32 parts, so it can be tested on a computer.
// If a request isn't clearly a read, it is refused.
#pragma once
#include <stddef.h>
#include <stdint.h>

// Diagnostic request addresses only. Everything below 0x700 may be a live control message, so never imitate it.
// 0x7E8-0x7EF are reply addresses, so they are refused too.
inline bool mayUseAddress(uint32_t id) {
  return id == 0x7DF || (id >= 0x700 && id <= 0x7E7 && id != 0x77A && id != 0x7B9);
}

inline bool mayRequest(const uint8_t *d, size_t n) {
  if (n == 0) return false;
  switch (d[0]) {
    case 0x01: return n == 2;                                     // standard live data
    case 0x03: case 0x07: case 0x0A: return n == 1;               // standard fault codes
    case 0x3E: return n == 2 && d[1] == 0x00;                     // "are you there?"
    case 0x19: return n == 3 && (d[1] == 0x01 || d[1] == 0x02);   // count or list a module's fault codes
    case 0x22:                                                    // read one value from a module
      if (n != 3) return false;
      return !(d[1] == 0xF1 && (d[2] == 0x90 || d[2] == 0x8C));   // never the VIN or the serial number
    default: return false;                                        // writes, resets, clears, unlocks and routines
  }
}
