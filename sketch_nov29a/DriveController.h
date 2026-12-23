#pragma once

#include <Arduino.h>
#include "Motor.h"

class DriveController {
 private:
  Motor& motorA;
  Motor& motorB;
  Motor& motorC;

  float maxSpeed = 1.0f;

  void calculateWheelSpeeds(float x, float y, float rotation, float& speedA, float& speedB,
                            float& speedC);

  void normalizeSpeeds(float& speedA, float& speedB, float& speedC);

  void setMotorSpeeds(float speedA, float speedB, float speedC);

 public:
  DriveController(Motor& a, Motor& b, Motor& c);

  void begin();

  // Holonomic movement
  void drive(float x, float y, float rotation);

  // Directional movement (angle in radians)
  void drivePolar(float speed, float angle, float rotation);

  // Basic movement
  void forward(float speed);
  void backward(float speed);
  void strafeLeft(float speed);
  void strafeRight(float speed);
  void rotate(float speed);
  void stop();

  // Configuration
  void setMaxSpeed(float speed);
  float getMaxSpeed() const;
};