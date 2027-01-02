#pragma once
#include <stdint.h>

namespace StatusLed {
enum Color { RED_CHANNEL, GREEN_CHANNEL, BLUE_CHANNEL, YELLOW_CHANNEL, COLOR_COUNT };
void begin();
void show(int channel);
void setCalibrating(bool active);
void blinkYellowThreeTimes();
void update(bool controllerConnected);

// RGB brightness in percent, in Color enum order. Append new colours before COLOR_COUNT.
struct Brightness {
  uint8_t percent[3];
};
static constexpr Brightness palette[] = {
    {{100, 0, 0}},   // Red
    {{0, 100, 0}},   // Green
    {{0, 0, 100}},   // Blue
    {{100, 25, 0}},  // Yellow
};
}  // namespace StatusLed
