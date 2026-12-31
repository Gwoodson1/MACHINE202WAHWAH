#include "ThrowController.h"

ThrowController::ThrowController(DriveController& drive, LiftController& lift, ClawController& claw)
    : drive(drive), lift(lift), claw(claw) {
}

void ThrowController::start(float speed, int releasePulseUs) {
  if (isActive()) {
    return;
  }

  if (lift.getCurrentPulseUs() >= releasePulseUs) {
    return;
  }

  this->releasePulseUs = releasePulseUs;
  startTime = millis();

  active = true;

  drive.forward(constrain(speed, 0.0f, 1.0f));
  lift.setDirection(1);

  Serial.println("[ThrowController] Started");
}

void ThrowController::update(unsigned long now) {
  if (!isActive()) {
    return;
  }

  if (now - startTime >= TIMEOUT_MS) {
    Serial.println("[ThrowController] Timeout");
    cancel();
    return;
  }

  if (lift.getCurrentPulseUs() >= releasePulseUs) {
    claw.open();
    drive.stop();
    lift.setDirection(0);

    active = false;

    Serial.println("[ThrowController] Finished");
  }
}

void ThrowController::cancel() {
  drive.stop();
  lift.setDirection(0);

  active = false;
}

bool ThrowController::isActive() const {
  return active;
}