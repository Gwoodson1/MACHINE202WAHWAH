#include <Bluepad32.h>
#include "ControllerSender.h"
#include "RfidSensor.h"
#include "StatusLed.h"
#include "Magnetometer.h"

bool r1WasPressed = false;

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
  Serial.println("[Boot] WAHWAH sensor diagnostics");
  Serial.println(BP32.firmwareVersion());

  Serial2.begin(115200, SERIAL_8N1, -1, 17);

  StatusLed::begin();
  Magnetometer::begin();

  Serial.println("[Boot] Starting Bluepad32");
  BP32.setup(&onConnectedController, &onDisconnectedController);

  Serial.println("[PN532] Starting reader initialization");
  if (rfid.begin()) {
    Serial.println("[PN532] Send N over USB or press R2 to scan once.");
  }
}

void loop() {
  BP32.update();

  sender.update();

  const bool r1Pressed = sender.isR1Pressed();
  if (r1Pressed && !r1WasPressed) {
    Magnetometer::scan();
  }
  r1WasPressed = r1Pressed;

  const bool r2Pressed = sender.isR2Pressed();
  const int command = Serial.read();
  if (command == 'n' || command == 'N' || (r2Pressed && !r2WasPressed)) {
    rfid.requestScan();
  }
  r2WasPressed = r2Pressed;

  delay(1);
}
