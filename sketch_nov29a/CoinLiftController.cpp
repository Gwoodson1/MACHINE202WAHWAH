#include "CoinLiftController.h"
#include "ControllerData.h"

/**
 * Start the controller in it's centered poisition. Used to center the
 * controller. Only call on centering scripts. This is import to ensure
 * that the servo operating the lift does not overheat. This does not necessarily
 * start the lift at its bottom position.
 *
 * @author Ed
 */
void CoinLiftController::begin() {
  beginAtPulse(getCenter());
}

void CoinLiftController::beginAtPulse(int pulseUs) {
  conveyor_lift.attach(CONVEYOR_LIFT);
  currentPulseUs = pulseUs;
  direction = 0;
  writeServoPositions();
  lastSlewTime = millis();
}

void CoinLiftController::resetToCenter() {
  direction = 0;
  currentPulseUs = getCenter();
  writeServoPositions();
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
