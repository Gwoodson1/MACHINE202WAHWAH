#include <Bluepad32.h>
#include "ControllerSender.h"

ControllerSender sender(Serial2);

void onConnectedController(ControllerPtr ctl) {
  Serial.println(ctl->getModelName() + " is connected!");
  sender.setController(ctl);
}

void onDisconnectedController(ControllerPtr ctl) {
  sender.removeController(ctl);
}

void setup() {
  Serial.begin(115200);
  Serial.println(BP32.firmwareVersion());

  Serial2.begin(115200, SERIAL_8N1, -1, 17);

  BP32.setup(&onConnectedController, &onDisconnectedController);
}

void loop() {
  BP32.update();

  sender.update();

  delay(1);
}