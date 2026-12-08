#pragma once

#include <Arduino.h>

class Motor {
 private:
  uint8_t rpwm;
  uint8_t lpwm;
  uint8_t r_en;
  uint8_t l_en;

 public:
  Motor(uint8_t rpwm, uint8_t lpwm, uint8_t r_en, uint8_t l_en);

  void begin();
  void setSpeed(int speed);
  void stop();
  void enable();
  void disable();
};