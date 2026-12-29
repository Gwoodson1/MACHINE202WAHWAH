#pragma once

#include <Arduino.h>
#include <Servo.h>

class LiftController {
 public:
  void begin();
  void handleControllerInput(uint16_t buttons);
  void update(unsigned long now);

 private:
  // pins
  static constexpr uint8_t LIFT_TOP = 8;
  static constexpr uint8_t LIFT_BOTTOM = 9;

  // Calibrated lift bounds. Increasing the pulse raises the lift.
  // old one 900
  static constexpr int MIN_PULSE_US = 920;
  static constexpr int CENTER_PULSE_US = 1100;
  // old one 1940
  // old one 1520
  static constexpr int MAX_PULSE_US = 1400;

  // movement configs
  static constexpr int JOG_STEP_US = 10;
  static constexpr unsigned long SLEW_INTERVAL_MS = 10;

  // Servo defs
  Servo lift_top;
  Servo lift_bottom;

  // Start defaults
  int currentPulseUs = MIN_PULSE_US;
  int direction = 0;
  unsigned long lastSlewTime = 0;

  // helper
  void writeServoPositions();
};
