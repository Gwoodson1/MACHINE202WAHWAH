#include "LiftController.h"
#include "ControllerData.h"

void LiftController::begin() {
  lift_top.attach(LIFT_TOP, MIN_PULSE_US, MAX_PULSE_US);
  lift_bottom.attach(LIFT_BOTTOM, 2 * CENTER_PULSE_US - MAX_PULSE_US,
                     2 * CENTER_PULSE_US - MIN_PULSE_US);

  currentPulseUs = MIN_PULSE_US;
  direction = 0;
  writeServoPositions();

  delay(1000);
  lastSlewTime = millis();
}

void LiftController::handleControllerInput(uint16_t buttons) {
  const bool up = (buttons & TRIANGLE) != 0;
  const bool down = (buttons & CROSS) != 0;
  // Releasing both buttons or pressing both holds the current position.
  direction = static_cast<int>(up) - static_cast<int>(down);
}

void LiftController::update(unsigned long now) {
  if (now - lastSlewTime < SLEW_INTERVAL_MS) {
    return;
  }
  lastSlewTime = now;

  if (direction == 0) {
    return;
  }

  const int nextPulseUs = constrain(currentPulseUs + direction * JOG_STEP_US,
                                    MIN_PULSE_US, MAX_PULSE_US);
  if (nextPulseUs != currentPulseUs) {
    currentPulseUs = nextPulseUs;
    writeServoPositions();
  }
}

void LiftController::writeServoPositions() {
  lift_top.writeMicroseconds(currentPulseUs);
  lift_bottom.writeMicroseconds(2 * CENTER_PULSE_US - currentPulseUs);
}
