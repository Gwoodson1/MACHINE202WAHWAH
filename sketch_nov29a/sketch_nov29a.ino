#include <Arduino.h>
#include "LiftController.h"
#include "ClawController.h"
#include "Motor.h"
#include "DriveController.h"
#include "ControllerReceiver.h"

LiftController lift;
ClawController claw;

// Motor(PWM, DIR)
Motor motorA{2, 3};
Motor motorB{4, 5};
Motor motorC{6, 7};

DriveController drivetrain{motorA, motorB, motorC};

ControllerReceiver receiver{Serial1};

void setup() {
  Serial.begin(115200);
  lift.begin();
  claw.begin();

  drivetrain.begin();

  drivetrain.setMaxSpeed(0.3f);

  Serial1.begin(115200);
}

void loop() {
  receiver.update();
  ControllerPacket data = receiver.getData();
  // The receiver timeout also clears servo commands on a lost serial link.
  const uint16_t buttons = receiver.isConnected() ? data.buttons : 0;
  lift.handleControllerInput(buttons);
  claw.handleControllerInput(buttons);
  lift.update(millis());

  if (!receiver.isConnected()) {
    drivetrain.stop();
  } else {
    drivetrain.drive(data.x, data.y, data.rotation);
  }
}
