#pragma once

#include <Arduino.h>

class Motor {
 private:
  uint8_t pwm;
  uint8_t dir;
  bool direction = HIGH;
  bool enabled = false;

 public:
  Motor(uint8_t pwm, uint8_t dir);

  void begin();
  void setSpeed(int speed);
  void stop();
  void enable();
  void disable();
};