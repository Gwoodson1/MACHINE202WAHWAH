#include <Arduino.h>
#include "LiftController.h"
#include "Motor.h"

LiftController lift;
Motor test{2, 3, 22, 23};

void setup() {
  Serial.begin(115200);
  lift.begin();

  Serial1.begin(115200);
  // test.begin();

  // Serial.println("Starting motor test");

  // test.enable();
  // delay(1000);
  // test.setSpeed(255);
  // delay(10000);
  // test.stop();

  // Serial.println("Motor test complete");

  // test.disable();
}

void loop() {
  // lift.handleSerialInput();
  // lift.update(millis());

  while (Serial1.available() > 0) {
    Serial.write(Serial1.read());
  }
}
