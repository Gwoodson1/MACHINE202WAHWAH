#include "DriveController.h"

DriveController::DriveController(Motor& a, Motor& b, Motor& c) : motorA(a), motorB(b), motorC(c) {
}

void DriveController::begin() {
  motorA.begin();
  motorB.begin();
  motorC.begin();

  motorA.enable();
  motorB.enable();
  motorC.enable();
}

void DriveController::normalizeSpeeds(float& speedA, float& speedB, float& speedC) {
  float maxMagnitude = max(abs(speedA), max(abs(speedB), abs(speedC)));

  if (maxMagnitude > 1.0f) {
    speedA /= maxMagnitude;
    speedB /= maxMagnitude;
    speedC /= maxMagnitude;
  }
}

void DriveController::setMotorSpeeds(float speedA, float speedB, float speedC) {
  normalizeSpeeds(speedA, speedB, speedC);

  float scale = 255.0f * maxSpeed;

  motorA.setSpeed(round(speedA * scale));
  motorB.setSpeed(-round(speedB * scale));
  motorC.setSpeed(-round(speedC * scale));
}

void DriveController::calculateWheelSpeeds(float x, float y, float rotation, float& speedA,
                                           float& speedB, float& speedC) {
  speedA = 0.5 * x + 0.866 * y + rotation;
  speedB = 0.5 * x - 0.866 * y + rotation;
  speedC = -x + rotation;
}

void DriveController::drive(float x, float y, float rotation) {
  float speedA = 0.0f;
  float speedB = 0.0f;
  float speedC = 0.0f;

  calculateWheelSpeeds(x, y, rotation, speedA, speedB, speedC);

  setMotorSpeeds(speedA, speedB, speedC);
}

void DriveController::drivePolar(float speed, float angle, float rotation) {
  float x = speed * sin(angle);
  float y = speed * cos(angle);

  drive(x, y, rotation);
}

void DriveController::forward(float speed) {
  drive(0, speed, 0);
}

void DriveController::backward(float speed) {
  drive(0, -speed, 0);
}

void DriveController::strafeLeft(float speed) {
  drive(-speed, 0, 0);
}

void DriveController::strafeRight(float speed) {
  drive(speed, 0, 0);
}

void DriveController::rotate(float speed) {
  drive(0, 0, speed);
}

void DriveController::stop() {
  drive(0, 0, 0);
}

void DriveController::setMaxSpeed(float speed) {
  maxSpeed = constrain(speed, 0.0f, 1.0f);
}

float DriveController::getMaxSpeed() const {
  return maxSpeed;
}