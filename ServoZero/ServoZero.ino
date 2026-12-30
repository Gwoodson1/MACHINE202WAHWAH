// Run with gears removed. Align the lift at the bottom
// and the claw at its closed position before fitting the gears.
#include "LiftController.h"
#include "ClawController.h"

LiftController lift;
ClawController claw;

void setup() {
  lift.begin();
  claw.begin(1100);  // Calibration pulse in microseconds.
}

void loop() {
  // Servo keeps sending the reference pulses until power is removed.
}
