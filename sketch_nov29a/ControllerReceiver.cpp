#include "ControllerReceiver.h"

ControllerReceiver::ControllerReceiver(Stream& serial) : serial(serial) {
}

#include "ControllerReceiver.h"
#include <stdlib.h>
#include <math.h>

bool ControllerReceiver::parsePacket() {
  ControllerPacket packet{};

  char* ptr = buffer;
  char* end;

  // Parse X axis
  packet.x = strtod(ptr, &end);
  if (end == ptr || *end != ',')
    return false;
  ptr = end + 1;

  // Parse Y axis
  packet.y = strtod(ptr, &end);
  if (end == ptr || *end != ',')
    return false;
  ptr = end + 1;

  // Parse rotation
  packet.rotation = strtod(ptr, &end);
  if (end == ptr || *end != ',')
    return false;
  ptr = end + 1;

  // Parse buttons
  long buttons = strtol(ptr, &end, 10);
  if (end == ptr || *end != ',')
    return false;
  ptr = end + 1;

  // Parse D-pad
  long dpad = strtol(ptr, &end, 10);
  if (end == ptr || *end != ',')
    return false;
  ptr = end + 1;

  // Parse connection status
  long connected = strtol(ptr, &end, 10);
  if (end == ptr || *end != '\0')
    return false;

  // Validation
  if (!isfinite(packet.x) || !isfinite(packet.y) || !isfinite(packet.rotation)) {
    return false;
  }

  if (packet.x < -1.0f || packet.x > 1.0f || packet.y < -1.0f || packet.y > 1.0f ||
      packet.rotation < -1.0f || packet.rotation > 1.0f) {
    return false;
  }

  if (buttons < 0 || buttons > 65535 || dpad < 0 || dpad > 255 ||
      (connected != 0 && connected != 1)) {
    return false;
  }

  packet.buttons = (uint16_t)buttons;
  packet.dpad = (uint8_t)dpad;
  packet.connected = (connected == 1);

  // Only update data if the entire packet is valid
  data = packet;

  lastReceived = millis();
  hasReceived = true;

  return true;
}

void ControllerReceiver::update() {
  while (serial.available() > 0) {
    char c = serial.read();

    if (c == '\r') {
      continue;
    }

    if (c == '\n') {
      if (!overflow && bufferIndex > 0) {
        buffer[bufferIndex] = '\0';
        parsePacket();
      }

      bufferIndex = 0;
      overflow = false;
    } else if (!overflow) {
      if (bufferIndex < sizeof(buffer) - 1) {
        buffer[bufferIndex++] = c;
      } else {
        overflow = true;
      }
    }
  }
}

bool ControllerReceiver::isConnected() const {
  return hasReceived && data.connected && (millis() - lastReceived <= timeout);
}

const ControllerPacket& ControllerReceiver::getData() const {
  return data;
}

void ControllerReceiver::setTimeout(unsigned long milliseconds) {
  timeout = milliseconds;
}

const ControllerPacket& ControllerReceiver::getData() const {
  return this->data;
}