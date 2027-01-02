#pragma once

#include <Arduino.h>
#include <Servo.h>

class CoinLiftController {
 public:
  void begin();
  void beginCentered();
  void resetToCenter();
  void setDirection(int value);  // +1 raises, -1 lowers, 0 holds.
  void update(unsigned long now);
  int getCenter() {
    return (LOWER_POSITION + UPPER_POSITION + 1) / 2;
  }
  int pulseUs() const {
    return currentPulseUs;
  }

 private:
  // pins
  static constexpr uint8_t CONVEYOR_LIFT = 11;

  // Raising the coin lift decreases the pulse width.
  static constexpr int LOWER_POSITION =
      1900;  // This is the angle at which the servo is at the bottom of the lift. DO NOT make it
             // go all the way to servo min. This is too much.
  static constexpr int UPPER_POSITION = 500;  // This is the angle at which the servo is at its max.

  // movement configs
  static constexpr int JOG_STEP_US = 10;
  static constexpr unsigned long SLEW_INTERVAL_MS = 10;

  // Servo defs
  Servo conveyor_lift;
  int currentPulseUs = LOWER_POSITION;
  int direction = 0;
  unsigned long lastSlewTime = 0;

  // helper
  void beginAtPulse(int pulseUs);
  void writeServoPositions();
};
