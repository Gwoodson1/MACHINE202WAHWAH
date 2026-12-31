#include "LiftController.h"
#include "ControllerData.h"

/**
 * Ensures that the center pulse is always in the center of the
 * `MIN_PULSE_US` and `MAX_PULSE_WIDTH`. Call this when the center
 * of both needs to be obtained.
 *
 * @author Ed
 */
int LiftController::getCenter() {
  return round((MIN_PULSE_US + MAX_PULSE_US) / 2);
}

/**
 * Start the servo at the lowest possible position. The lift system is designed to
 * start in the DOWN position.
 *
 * @author Elio
 */
void LiftController::begin() {
  beginAtPulse(MIN_PULSE_US);
}

void LiftController::beginAtPulse(int pulseUs) {
  lift_top.attach(LIFT_TOP, MIN_PULSE_US, MAX_PULSE_US);
  lift_bottom.attach(LIFT_BOTTOM, 2 * getCenter() - MAX_PULSE_US, 2 * getCenter() - MIN_PULSE_US);

  currentPulseUs = pulseUs;
  direction = 0;
  writeServoPositions();

  delay(1000);
  lastSlewTime = millis();
}

/**
 * Sets the lift direction for subsequent calls to update().
 *
 * TRIANGLE raises the lift and CROSS lowers it. Pressing both or neither
 * holds the current position.
 *
 * @param buttons Bitmask of currently pressed controller buttons.
 * @author Elio
 */
void LiftController::handleControllerInput(uint16_t buttons) {
  const bool up = (buttons & TRIANGLE) != 0;  // 1 if TRIANGLE is pressed. 0 if it's not.
  const bool down = (buttons & CROSS) != 0;   // 1 if CROSS is pressed. 0 if it's not.

  // `direction` is +1 if up and -1 if down.
  direction = static_cast<int>(up) - static_cast<int>(down);
}

void LiftController::update(unsigned long now) {
  if (now - lastSlewTime < SLEW_INTERVAL_MS) {
    return;
  }
  lastSlewTime = now;

  // If both buttons are pressed, the direction is set to zero. It keeps going in the same
  // direction.
  if (direction == 0) {
    return;
  }

  const int nextPulseUs =
      constrain(currentPulseUs + direction * JOG_STEP_US, MIN_PULSE_US, MAX_PULSE_US);
  if (nextPulseUs != currentPulseUs) {
    currentPulseUs = nextPulseUs;
    writeServoPositions();
  }
}

/**
 * Writes the positions to the relevant servos.
 * WARNING: The top and bottom servos oppose each other and are against each other.
 * When one moves in one direction, the other moves in the other direction.
 */
void LiftController::writeServoPositions() {
  lift_top.writeMicroseconds(currentPulseUs);
  lift_bottom.writeMicroseconds(2 * getCenter() - currentPulseUs);
}

void LiftController::setDirection(int direction) {
  this->direction = constrain(direction, -1, 1);
}

int LiftController::getCurrentPulseUs() const {
  return currentPulseUs;
}
