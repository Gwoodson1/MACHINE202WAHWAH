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

  const int pulseUs = close ? currentPulseUs + 1 : currentPulseUs - 1;
  if (pulseUs != currentPulseUs) {
    currentPulseUs = constrain(pulseUs, OPEN_PULSE_US, CLOSED_PULSE_US);
    servo.writeMicroseconds(currentPulseUs);
  }

  Serial.print("Current pulse: ");
  Serial.println(currentPulseUs);
}

void ClawController::setPulseUs(int pulseUs) {
  currentPulseUs = constrain(pulseUs, OPEN_PULSE_US, CLOSED_PULSE_US);

  servo.writeMicroseconds(currentPulseUs);
}

void ClawController::open() {
  setPulseUs(OPEN_PULSE_US);
}

void ClawController::close() {
  setPulseUs(CLOSED_PULSE_US);
}

int ClawController::getCurrentPulseUs() const {
  return currentPulseUs;
}
