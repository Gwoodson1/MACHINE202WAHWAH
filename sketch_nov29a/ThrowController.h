#pragma once

#include <Arduino.h>
#include "DriveController.h"
#include "LiftController.h"
#include "ClawController.h"

class ThrowController {
 public:
  ThrowController(DriveController& drive, LiftController& lift, ClawController& claw);

  void start(float speed, int releasePulseUs);
  void update(unsigned long now);
  void cancel();
  bool isActive() const;

 private:
  DriveController& drive;
  LiftController& lift;
  ClawController& claw;

  bool active;

  unsigned long startTime = 0;
  int releasePulseUs = 0;

  static constexpr unsigned long TIMEOUT_MS = 3000;
};