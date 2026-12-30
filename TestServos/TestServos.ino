// Repeats continuously. Keep the lift and claw clear.
#include "LiftController.h"
#include "ClawController.h"
#include "ControllerData.h"

LiftController lift;
ClawController claw;

constexpr unsigned long HOLD_MS = 2000;
// LiftController moves 10 us per update. MIN is the bottom stop.
constexpr int LIFT_STEPS = (1400 - 920) / 10;

void moveLift(uint16_t button) {
  lift.handleControllerInput(button);
  for (int step = 0; step < LIFT_STEPS; ++step) {
    delay(40);
    lift.update(millis());
  }
  lift.handleControllerInput(0);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("TestServos: commanding zero"));
  claw.begin(1100);
  lift.begin();
}

void loop() {
  delay(HOLD_MS);
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println(F("Command: raise lift"));
  moveLift(TRIANGLE);
  Serial.println(F("Command: open claw"));
  claw.handleControllerInput(CIRCLE);

  delay(HOLD_MS);
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println(F("Command: return lift to bottom"));
  moveLift(CROSS);
  Serial.println(F("Command: close claw"));
  claw.handleControllerInput(SQUARE);
}
