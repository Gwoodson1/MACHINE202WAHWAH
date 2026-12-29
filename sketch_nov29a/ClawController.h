#pragma once

#include <Arduino.h>
#include <Servo.h>

class ClawController {
 public:
  void begin();
  void handleControllerInput(uint16_t buttons);

 private:
  static constexpr uint8_t CLAW_PIN = 10;
  // calibrate
  static constexpr int OPEN_PULSE_US = 1500;
  static constexpr int CLOSED_PULSE_US = 1100;

  Servo servo;
  int currentPulseUs = OPEN_PULSE_US;
};
