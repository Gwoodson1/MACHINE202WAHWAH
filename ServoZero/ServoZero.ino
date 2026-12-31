// Run with gears removed. Align the lift at the bottom
// and the claw at its closed position before fitting the gears.
#include "LiftController.h"
#include "ClawController.h"
#include "CoinLiftController.h"

LiftController lift;
ClawController claw;
CoinLiftController coinLift;

void setup() {
  lift.begin();      // Sart at zero position
  claw.begin(1100);  // Calibration pulse in microseconds.
  coinLift.begin();  // Start at zero position.
}

void loop() {
  // Servo keeps sending the reference pulses until power is removed.
}
