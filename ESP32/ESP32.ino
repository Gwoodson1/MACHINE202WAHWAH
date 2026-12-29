#include <Bluepad32.h>
#include "ControllerSender.h"
#include "RfidSensor.h"

ControllerSender sender(Serial2);
RfidSensor rfid(5);
bool r2WasPressed = false;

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

  rfid.begin();
}

void loop() {
  BP32.update();

  sender.update();

  const bool r2Pressed = sender.isR2Pressed();
  if (r2Pressed && !r2WasPressed) {
    rfid.requestScan();
  }
  r2WasPressed = r2Pressed;

  delay(1);
}
