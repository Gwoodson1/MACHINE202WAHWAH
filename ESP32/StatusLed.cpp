#include "StatusLed.h"
#include <Arduino.h>

namespace StatusLed {
static constexpr uint8_t pins[] = {25, 26, 27};
static SemaphoreHandle_t mutex;

void begin() {
  mutex = xSemaphoreCreateMutex();
  for (uint8_t pin : pins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  if (!mutex) Serial.println("Status LED unavailable");
}

void show(int channel) {
  // NFC runs on a separate task. Keep each color change together.
  if (!mutex) return;
  xSemaphoreTake(mutex, portMAX_DELAY);
  for (int i = 0; i < 3; ++i) {
    digitalWrite(pins[i], i == channel ? HIGH : LOW);
  }
  xSemaphoreGive(mutex);
}
}
