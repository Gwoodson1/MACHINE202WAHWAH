#pragma once

#include <Arduino.h>
#include <Servo.h>

class CoinLiftController {
 public:
  void begin();
  void beginCentered();
  void handleControllerInput(uint16_t buttons);
  void update(unsigned long now);
  int getCenter();
  int pulseUs() const {
    return currentPulseUs;
  }

 private:
  // pins
  static constexpr uint8_t CONVEYOR_LIFT = 11;

  // Raising the coin lift decreases the pulse width.
  static constexpr int LOWER_POSITION = 2100;
  static constexpr int UPPER_POSITION = 900;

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
