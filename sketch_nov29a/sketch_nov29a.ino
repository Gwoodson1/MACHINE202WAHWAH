#include <Arduino.h>
#include "LiftController.h"
#include "Motor.h"
#include "DriveController.h"
#include "ControllerReceiver.h"

LiftController lift;
Motor motorA{2, 3, 22, 23};
Motor motorB{4, 5, 24, 25};
Motor motorC{6, 7, 26, 27};

DriveController drivetrain{motorA, motorB, motorC};

ControllerReceiver receiver{Serial1};

void setup() {
  Serial.begin(115200);
  lift.begin();

  drivetrain.begin();

  Serial1.begin(115200);
}

void loop() {
  // lift.handleSerialInput();
  // lift.update(millis());

  receiver.update();
  ControllerPacket data = receiver.getData();

  if (!receiver.isConnected()) {
    drivetrain.stop();
  } else {
    drivetrain.drive(data.x, data.y, data.rotation);
  }
}
