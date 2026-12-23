#pragma once

#include <stdint.h>

struct ControllerPacket {
  float x = 0.0f;
  float y = 0.0f;
  float rotation = 0.0f;

  uint16_t buttons = 0;
  uint8_t dpad = 0;

  bool connected = false;
};

enum Button : uint16_t {
  CROSS = 1 << 0,
  CIRCLE = 1 << 1,
  SQUARE = 1 << 2,
  TRIANGLE = 1 << 3,
  L1 = 1 << 4,
  R1 = 1 << 5,
  L2 = 1 << 6,
  R2 = 1 << 7,
  L3 = 1 << 8,
  R3 = 1 << 9
};
