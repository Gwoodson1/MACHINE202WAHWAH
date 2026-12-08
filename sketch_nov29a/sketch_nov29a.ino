#include <Arduino.h>
#include "LiftController.h"

LiftController lift;

void setup() {
  Serial.begin(115200);
  lift.begin();
}

void loop() {
  lift.handleSerialInput();
  lift.update(millis());
}
