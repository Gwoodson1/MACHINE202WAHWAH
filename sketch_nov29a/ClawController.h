#pragma once

#include <Arduino.h>
#include <Servo.h>

class ClawController {
 public:
  void begin(int pulseUs = OPEN_PULSE_US);
  void handleControllerInput(uint16_t buttons);
  int pulseUs() {
    return servo.readMicroseconds();
  }

 private:
  static constexpr uint8_t CLAW_PIN = 10;
  // calibrate
  // Open is extended
  // Closed is retracted
  static constexpr int OPEN_PULSE_US = 1100;
  static constexpr int CLOSED_PULSE_US = 1700;

  Servo servo;
  int currentPulseUs = OPEN_PULSE_US;
};
