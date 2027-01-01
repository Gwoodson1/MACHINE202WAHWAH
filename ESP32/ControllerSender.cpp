#include "ControllerSender.h"

ControllerSender::ControllerSender(Stream& serial) : serial(serial) {
}

float ControllerSender::normalizeAxis(int32_t value) const {
  float normalized = value / 512.0f;

  normalized = constrain(normalized, -1.0f, 1.0f);

  if (abs(normalized) < deadzone) {
    return 0.0f;
  }

  return normalized;
}

void ControllerSender::readController() {
  if (controller) {
    data.x = normalizeAxis(controller->axisX());
    data.y = normalizeAxis(controller->axisY());
    data.rotation = -normalizeAxis(controller->axisRX());

    data.dpad = controller->dpad();
    data.buttons = controller->buttons();
    data.connected = controller->isConnected();
  } else {
    data.connected = false;
  }
}

void ControllerSender::sendPacket() {
  serial.printf("%.3f,%.3f,%.3f,%u,%u,%d\n", data.x, data.y, data.rotation,
                (unsigned int)data.buttons, (unsigned int)data.dpad, data.connected);
}

void ControllerSender::update() {
  unsigned long now = millis();

  if (now - lastSent >= sendInterval) {
    if (isConnected()) {
      readController();
    } else {
      data = ControllerPacket{};
    }

    sendPacket();
    lastSent = now;
  }
}

void ControllerSender::setController(ControllerPtr controller) {
  this->controller = controller;
}

void ControllerSender::removeController(ControllerPtr controller) {
  if (this->controller == controller) {
    this->controller = nullptr;
  }
}

bool ControllerSender::isConnected() const {
  if (controller) {
    return controller->isConnected();
  }

  return false;
}

void ControllerSender::setDeadzone(float deadzone) {
  this->deadzone = deadzone;
}

bool ControllerSender::isR1Pressed() const {
  return isConnected() && (controller->buttons() & R1);
}

bool ControllerSender::isR2Pressed() const {
  // Bluepad32 exposes the PS4 R2 trigger as throttle (0..1023).
  return isConnected() &&
         ((controller->buttons() & R2) != 0 || controller->throttle() > 128);
}

void ControllerSender::setSendInterval(unsigned long milliseconds) {
  this->sendInterval = milliseconds;
}
