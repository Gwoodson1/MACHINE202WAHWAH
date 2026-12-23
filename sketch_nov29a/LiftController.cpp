#include "LiftController.h"

void LiftController::begin() {
  lift_top.attach(LIFT_TOP, MIN_PULSE_US, MAX_PULSE_US);

  lift_bottom.attach(LIFT_BOTTOM, 2 * CENTER_PULSE_US - MAX_PULSE_US,
                     2 * CENTER_PULSE_US - MIN_PULSE_US);

  currentPulseUs = MIN_PULSE_US;
  targetPulseUs = MIN_PULSE_US;

  writeServoPositions();

  delay(1000);
  lastSlewTime = millis();
}

void LiftController::handleSerialInput() {
  while (Serial.available() > 0) {
    char key = Serial.read();

    switch (key) {
      case 'a':
      case 'A':
        targetPulseUs = constrain(targetPulseUs - JOG_STEP_US, MIN_PULSE_US, MAX_PULSE_US);
        break;

      case 'd':
      case 'D':
        targetPulseUs = constrain(targetPulseUs + JOG_STEP_US, MIN_PULSE_US, MAX_PULSE_US);
        break;

      case 'c':
      case 'C':
        targetPulseUs = CENTER_PULSE_US;
        break;

      case '1':
        targetPulseUs = MIN_PULSE_US;
        break;

      case '2':
        targetPulseUs = MAX_PULSE_US;
        break;

      case '3':
        targetPulseUs = 1320;
        break;

      default:
        continue;
    }

    Serial.print("Target Pulse (us): ");
    Serial.println(targetPulseUs);
  }
}

void LiftController::update(unsigned long now) {
  if (now - lastSlewTime < SLEW_INTERVAL_MS) {
    return;
  }

  lastSlewTime = now;

  if (currentPulseUs == targetPulseUs) {
    return;
  }

  if (currentPulseUs < targetPulseUs) {
    currentPulseUs = min(currentPulseUs + SLEW_RATE_US, targetPulseUs);
  } else {
    currentPulseUs = max(currentPulseUs - SLEW_RATE_US, targetPulseUs);
  }

  writeServoPositions();

  Serial.print("Current: ");
  Serial.print(currentPulseUs);
  Serial.print(" | Target: ");
  Serial.println(targetPulseUs);
}

void LiftController::writeServoPositions() {
  lift_top.writeMicroseconds(currentPulseUs);

  lift_bottom.writeMicroseconds(2 * CENTER_PULSE_US - currentPulseUs);
}