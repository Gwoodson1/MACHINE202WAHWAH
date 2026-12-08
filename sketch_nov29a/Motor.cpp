#include "Motor.h"

Motor::Motor(uint8_t rpwm, uint8_t lpwm, uint8_t r_en, uint8_t l_en)
    : rpwm(rpwm), lpwm(lpwm), r_en(r_en), l_en(l_en) {
}

void Motor::begin() {
  digitalWrite(r_en, LOW);
  digitalWrite(l_en, LOW);

  pinMode(r_en, OUTPUT);
  pinMode(l_en, OUTPUT);
  pinMode(rpwm, OUTPUT);
  pinMode(lpwm, OUTPUT);

  disable();
}

void Motor::setSpeed(int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    analogWrite(lpwm, 0);
    analogWrite(rpwm, speed);
  } else if (speed < 0) {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, -speed);
  } else {
    stop();
  }
}

void Motor::stop() {
  analogWrite(rpwm, 0);
  analogWrite(lpwm, 0);
}

void Motor::enable() {
  stop();
  digitalWrite(r_en, HIGH);
  digitalWrite(l_en, HIGH);
}

void Motor::disable() {
  digitalWrite(r_en, LOW);
  digitalWrite(l_en, LOW);
  stop();
}