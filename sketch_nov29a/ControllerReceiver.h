#pragma once

#include <Arduino.h>
#include "ControllerData.h"

class ControllerReceiver {
 private:
  Stream& serial;
  ControllerPacket data{};

  char buffer[64];
  uint8_t bufferIndex = 0;
  bool overflow = false;

  unsigned long lastReceived = 0;
  unsigned long timeout = 200;
  bool hasReceived = false;

  bool parsePacket();

 public:
  ControllerReceiver(Stream& serial);

  void update();

  bool isConnected() const;
  const ControllerPacket& getData() const;

  void setTimeout(unsigned long milliseconds);
};
