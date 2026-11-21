// For SSD1306 sketches that keep their existing 128x32 framebuffer.
#pragma once
#include <ESPidiHub.h>
#include <Wire.h>

namespace espidi {
// Call immediately after the display library's 128x32 begin(), before starting display tasks.
// The device keeps receiving its normal 512-byte frames in RAM pages 0–3.
// Scan from line 48: the 32 drawn rows land at y=16..47, pages 4–7 stay black.
inline bool centerLegacyDisplay(TwoWire &bus = Wire, uint8_t address = OLED_ADDR) {
  if (displayHeight() != 64) return true;
  const uint8_t setup[] = {0x00, 0xAE, 0xA8, 63, 0xDA, 0x12, 0xD3, 0, 0x70,
                           0x20, 0, 0x21, 0, 127, 0x22, 0, 7};
  bus.beginTransmission(address);
  bus.write(setup, sizeof(setup));
  if (bus.endTransmission() != 0) return false;
  const uint8_t zeros[16] = {};
  for (int n = 0; n < 1024 / 16; ++n) {
    bus.beginTransmission(address);
    bus.write(0x40);
    bus.write(zeros, sizeof(zeros));
    if (bus.endTransmission() != 0) return false;
  }
  bus.beginTransmission(address);
  bus.write(0x00);
  bus.write(0xAF);
  return bus.endTransmission() == 0;
}
}  // namespace espidi
