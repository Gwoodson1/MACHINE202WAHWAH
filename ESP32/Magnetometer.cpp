#include "Magnetometer.h"
#include "StatusLed.h"
#include <Arduino.h>
#include <Wire.h>

namespace Magnetometer {
namespace {
constexpr uint8_t address = 0x2C;
constexpr float threshold = 150.0f;
// Match the previous driver's nominal 1090 counts/G at the QMC ±8 G setting.
constexpr float countScale = 1090.0f / 3750.0f;
float baseline;
bool ready = false;
bool configured = false;
constexpr unsigned sampleCount = 5;
constexpr unsigned long sampleIntervalMs = 80;
constexpr unsigned long doublePressMs = 350;

struct Calibration {
  float sum = 0;
  unsigned count = 0;

  bool sample();
};

bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readRegisters(uint8_t reg, uint8_t* data, size_t count) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(address, count) != count) {
    return false;
  }
  for (size_t i = 0; i < count; ++i) data[i] = Wire.read();
  return true;
}

int16_t axis(const uint8_t* bytes) {
  return static_cast<int16_t>((bytes[1] << 8) | bytes[0]);
}

bool readStrength(float& strength) {
  uint8_t status;
  uint8_t data[6];
  if (!readRegisters(0x09, &status, 1) || !readRegisters(0x01, data, sizeof(data))) {
    Serial.println("[QMC5883P] I2C read failed. No result.");
    return false;
  }
  const int x = axis(data), y = axis(data + 2), z = axis(data + 4);
  if ((status & 0x02) || abs(x) > 30000 || abs(y) > 30000 || abs(z) > 30000) {
    Serial.println("[QMC5883P] Field out of range. No result.");
    return false;
  }
  if (!(status & 0x01)) {
    Serial.println("[QMC5883P] No fresh sample. No result.");
    return false;
  }
  strength = countScale * sqrtf(float(x) * x + float(y) * y + float(z) * z);
  return true;
}

bool Calibration::sample() {
  float strength;
  if (!readStrength(strength)) return false;
  sum += strength;
  if (++count == sampleCount) {
    baseline = sum / sampleCount;
    ready = true;
    Serial.printf("[QMC5883P] Baseline %.1f counts. Press R1 to scan.\n", baseline);
  }
  return true;
}
}

void begin() {
  configured = false;
  ready = false;
  if (!Wire.begin(21, 22)) {
    Serial.println("[QMC5883P] I2C initialization failed on SDA 21, SCL 22.");
    return;
  }
  Wire.setTimeOut(10);
  uint8_t id;
  if (!readRegisters(0x00, &id, 1)) {
    Serial.println("[QMC5883P] Cannot read ID at 0x2C. Check 3.3 V, GND, SDA 21 and SCL 22.");
    return;
  }
  if (id != 0x80) {
    Serial.printf("[QMC5883P] ID at 0x2C was 0x%02X, expected 0x80. Check model.\n", id);
    return;
  }
  if (!writeRegister(0x0A, 0x00) ||  // Suspend before changing settings.
      !writeRegister(0x29, 0x06) ||  // Axis signs per QST normal-mode setup.
      !writeRegister(0x0B, 0x08) ||  // ±8 G, automatic set/reset.
      !writeRegister(0x0A, 0xC5)) {  // Normal mode, 50 Hz, 8x oversampling.
    Serial.println("[QMC5883P] Configuration failed.");
    return;
  }
  configured = true;
  Calibration startup;
  while (startup.count < sampleCount) {
    delay(sampleIntervalMs);
    if (!startup.sample()) return;
  }
}

static void scan() {
  if (!ready) {
    Serial.println("[QMC5883P] No baseline. Check sensor and restart with target removed.");
    return;
  }
  float strength;
  if (!readStrength(strength)) return;
  const float delta = fabsf(strength - baseline);
  const bool metal = delta >= threshold;
  StatusLed::show(metal ? StatusLed::GREEN_CHANNEL : StatusLed::RED_CHANNEL);
  Serial.printf("[QMC5883P] %s | field=%.1f baseline=%.1f delta=%.1f threshold=%.1f counts\n",
                metal ? "Magnetic metal likely" : "No magnetic metal detected",
                strength, baseline, delta, threshold);
}

void update(bool connected, bool pressed) {
  static bool wasPressed, pending, calibrating;
  static unsigned long firstPress, lastSample;
  static Calibration calibration;
  const unsigned long now = millis();
  const bool rising = pressed && !wasPressed;
  wasPressed = connected && pressed;
  if (!connected) {
    pending = false;
    if (calibrating) StatusLed::setCalibrating(false);
    calibrating = false;
    return;
  }

  // Space out fresh readings without blocking controller or motor updates.
  if (calibrating) {
    if (now - lastSample < sampleIntervalMs) return;
    lastSample = now;
    if (!calibration.sample()) {
      Serial.println("[QMC5883P] Recalibration failed. Baseline unchanged.");
    } else if (calibration.count < sampleCount) {
      return;
    }
    calibrating = false;
    StatusLed::setCalibrating(false);
    return;
  }

  if (pending && now - firstPress > doublePressMs) {
    pending = false;
    scan();
  }
  if (!rising) return;
  if (!pending) {
    pending = true;
    firstPress = now;
    return;
  }
  pending = false;
  if (!configured) {
    Serial.println("[QMC5883P] Sensor unavailable. Check wiring and restart.");
    return;
  }
  calibration = Calibration{};
  calibrating = true;
  lastSample = now;
  StatusLed::setCalibrating(true);
}
}
