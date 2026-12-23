#pragma once

#include <Arduino.h>
#include <Servo.h>

class LiftController {
 public:
  void begin();
  void handleSerialInput();
  void update(unsigned long now);

 private:
  // pins
  static constexpr uint8_t LIFT_TOP = 6;
  static constexpr uint8_t LIFT_BOTTOM = 7;

  // custom min/max for claw bounds
  static constexpr int MIN_PULSE_US = 900;
  static constexpr int CENTER_PULSE_US = 1500;
  // old one 1940
  static constexpr int MAX_PULSE_US = 1520;

  // movement configs
  static constexpr int JOG_STEP_US = 10;
  static constexpr unsigned long SLEW_INTERVAL_MS = 10;
  static constexpr int SLEW_RATE_US = 5;

  // Servo defs
  Servo lift_top;
  Servo lift_bottom;

  // Start defaults
  int currentPulseUs = MIN_PULSE_US;
  int targetPulseUs = MIN_PULSE_US;
  unsigned long lastSlewTime = 0;

  // helper
  void writeServoPositions();
};
