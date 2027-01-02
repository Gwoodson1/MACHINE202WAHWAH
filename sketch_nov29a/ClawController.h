#pragma once

#include <Arduino.h>
#include <Servo.h>

class ClawController {
 public:
  void begin(int pulseUs = CLOSED_PULSE_US);
  void handleControllerInput(uint16_t buttons);
  int pulseUs() {
    return servo.readMicroseconds();
  }

  void open();
  void close();
  void setPulseUs(int pulseUs);
  int getCurrentPulseUs() const;

 private:
  static constexpr uint8_t CLAW_PIN = 10;
  // calibrate
  // Open is extended
  // Closed is retracted
  // Open causes no twitches. Closed causes twitches.
  static constexpr int OPEN_PULSE_US = 1000;    // extended
  static constexpr int CLOSED_PULSE_US = 1850;  // closed

  Servo servo;
  int currentPulseUs = CLOSED_PULSE_US;
};
