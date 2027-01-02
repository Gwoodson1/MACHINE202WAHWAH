#include "StatusLed.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

namespace StatusLed {
static constexpr uint8_t pins[] = {25, 26, 27};
static SemaphoreHandle_t mutex;

void begin() {
  mutex = xSemaphoreCreateMutex();
  for (uint8_t pin : pins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  if (!mutex)
    Serial.println("Status LED unavailable");
}

// The NFC task and main loop share this state under the LED mutex.
static constexpr unsigned long pairingIntervalMs = 500;
static bool pairing;
static bool calibrating;
static int current = -1;
static uint8_t stepsRemaining;
static unsigned long lastStep;

static_assert(sizeof(palette) / sizeof(palette[0]) == COLOR_COUNT,
              "Provide RGB brightness for every colour");
static constexpr Brightness off = {{0, 0, 0}};
static constexpr int pwmMax = 255;

/**
 * Apply the selected colour, or turn off all channels for an invalid index.
 *
 * @author Ed
 */
static void writeChannel(int channel) {
  const auto& colour = channel >= 0 && channel < COLOR_COUNT ? palette[channel] : off;
  for (size_t i = 0; i < sizeof(pins) / sizeof(pins[0]); ++i) {
    analogWrite(pins[i], (colour.percent[i] * pwmMax + 50) / 100);
  }
}

void setCalibrating(bool active) {
  if (!mutex) return;
  xSemaphoreTake(mutex, portMAX_DELAY);
  calibrating = active;
  stepsRemaining = 0;
  current = pairing ? BLUE_CHANNEL : (active ? YELLOW_CHANNEL : -1);
  writeChannel(current);
  xSemaphoreGive(mutex);
}

void show(int channel) {
  if (!mutex)
    return;
  xSemaphoreTake(mutex, portMAX_DELAY);
  if (pairing || calibrating) {
    xSemaphoreGive(mutex);
    return;
  }
  stepsRemaining = 0;
  current = channel;
  writeChannel(current);
  xSemaphoreGive(mutex);
}

void blinkYellowThreeTimes() {
  if (!mutex)
    return;
  xSemaphoreTake(mutex, portMAX_DELAY);
  if (pairing || calibrating) {
    xSemaphoreGive(mutex);
    return;
  }
  current = YELLOW_CHANNEL;
  writeChannel(current);
  stepsRemaining = 5;  // First pulse is on. Next: off, on, off, on, off.
  lastStep = millis();
  xSemaphoreGive(mutex);
}

void update(bool controllerConnected) {
  if (!mutex || xSemaphoreTake(mutex, 0) != pdTRUE)
    return;
  const unsigned long now = millis();
  const bool waiting = !controllerConnected;
  if (waiting != pairing) {
    pairing = waiting;
    stepsRemaining = 0;
    current = pairing ? BLUE_CHANNEL : -1;
    writeChannel(current);
    lastStep = now;
  } else if (pairing && now - lastStep >= pairingIntervalMs) {
    current = current == BLUE_CHANNEL ? -1 : BLUE_CHANNEL;
    writeChannel(current);
    lastStep = now;
  } else if (stepsRemaining && now - lastStep >= 200) {
    lastStep = now;
    --stepsRemaining;
    writeChannel(stepsRemaining % 2 ? current : -1);
    if (!stepsRemaining)
      current = -1;
  }
  xSemaphoreGive(mutex);
}
}  // namespace StatusLed
