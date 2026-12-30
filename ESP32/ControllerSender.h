#pragma once

#include <Arduino.h>
#include <Bluepad32.h>
#include "ControllerData.h"

class ControllerSender {
 private:
  Stream& serial;
  ControllerPtr controller = nullptr;

  ControllerPacket data{};

  float deadzone = 0.1f;

  unsigned long lastSent = 0;
  unsigned long sendInterval = 20;

  float normalizeAxis(int32_t value) const;

  void readController();
  void sendPacket();

 public:
  ControllerSender(Stream& serial);

  void update();

  void setController(ControllerPtr controller);
  void removeController(ControllerPtr controller);

  bool isConnected() const;
  bool isR1Pressed() const;
  bool isR2Pressed() const;

  void setDeadzone(float deadzone);
  void setSendInterval(unsigned long milliseconds);
};
