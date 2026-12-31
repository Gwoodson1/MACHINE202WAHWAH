#include "CoinLiftController.h"
#include "ControllerData.h"

/**
 * Start the controller in it's lowered position. Used to center the
 * controller. Only call on centering scripts.
 *
 * @author Ed
 */
void CoinLiftController::begin() {
  beginAtPulse(LOWER_POSITION);
}

void CoinLiftController::beginAtPulse(int pulseUs) {
  conveyor_lift.attach(CONVEYOR_LIFT);
  currentPulseUs = pulseUs;
  direction = 0;
  writeServoPositions();
  lastSlewTime = millis();
}

void CoinLiftController::handleControllerInput(uint16_t buttons) {
  const bool up = (buttons & L1) != 0;
  const bool down = (buttons & L2) != 0;
  direction = static_cast<int>(down) - static_cast<int>(up);
}

void CoinLiftController::update(unsigned long now) {
  if (now - lastSlewTime < SLEW_INTERVAL_MS) {
    return;
  }
  lastSlewTime = now;

  const int nextPulseUs =
      constrain(currentPulseUs + direction * JOG_STEP_US, UPPER_POSITION, LOWER_POSITION);
  if (nextPulseUs != currentPulseUs) {
    currentPulseUs = nextPulseUs;
    writeServoPositions();
  }
}

void CoinLiftController::writeServoPositions() {
  conveyor_lift.writeMicroseconds(currentPulseUs);
}
