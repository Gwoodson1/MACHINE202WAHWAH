#include "Motor.h"

Motor::Motor(uint8_t pwm, uint8_t dir) : pwm(pwm), dir(dir) {
}

void Motor::begin() {
  digitalWrite(pwm, LOW);
  digitalWrite(dir, HIGH);

  pinMode(pwm, OUTPUT);
  pinMode(dir, OUTPUT);

  direction = HIGH;

  disable();
}

void Motor::setSpeed(int speed) {
  if (!enabled) {
    return;
  }

  speed = constrain(speed, -255, 255);

  if (speed == 0) {
    stop();
    return;
  }

  bool newDirection = (speed > 0);

  // Set PWM to zero before changing direction.
  if (newDirection != direction) {
    analogWrite(pwm, 0);

    digitalWrite(dir, newDirection);
    direction = newDirection;
  }

  analogWrite(pwm, abs(speed));
}

void Motor::stop() {
  analogWrite(pwm, 0);
}

void Motor::enable() {
  stop();
  enabled = true;
}

void Motor::disable() {
  enabled = false;
  stop();
}