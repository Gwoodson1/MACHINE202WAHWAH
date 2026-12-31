#include "ClawController.h"
#include "ControllerData.h"

void ClawController::begin(int pulseUs) {
  servo.attach(CLAW_PIN, OPEN_PULSE_US, CLOSED_PULSE_US);
  currentPulseUs = pulseUs;
  servo.writeMicroseconds(currentPulseUs);
}

void ClawController::handleControllerInput(uint16_t buttons) {
  const bool close = (buttons & SQUARE) != 0;
  const bool open = (buttons & CIRCLE) != 0;
  if (close == open) {
    return;
  }

  const int pulseUs = close ? CLOSED_PULSE_US : OPEN_PULSE_US;
  if (pulseUs != currentPulseUs) {
    currentPulseUs = pulseUs;
    servo.writeMicroseconds(currentPulseUs);
  }
}
