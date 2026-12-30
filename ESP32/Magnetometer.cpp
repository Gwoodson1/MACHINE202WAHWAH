#include "Magnetometer.h"
#include "StatusLed.h"
#include <Arduino.h>
#include <Wire.h>

namespace Magnetometer {
namespace {
constexpr uint8_t address = 0x1E;
constexpr float threshold = 150.0f;  // Raw counts, tune on the assembled robot.
float baseline;
bool ready = false;

bool readRegisters(uint8_t reg, uint8_t* data, size_t count) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(address, count) != count) {
    return false;
  }
  for (size_t i = 0; i < count; ++i) data[i] = Wire.read();
  return true;
}

int16_t axis(const uint8_t* bytes) {
  return static_cast<int16_t>((bytes[0] << 8) | bytes[1]);
}

bool readStrength(float& strength) {
  uint8_t data[6];
  if (!readRegisters(0x03, data, sizeof(data))) {
    Serial.println("[HMC5883L] I2C read failed. No result.");
    return false;
  }
  const int16_t x = axis(data), z = axis(data + 2), y = axis(data + 4);
  if (x == -4096 || y == -4096 || z == -4096) {
    Serial.println("[HMC5883L] Field out of range. No result.");
    return false;
  }
  strength = sqrtf(float(x) * x + float(y) * y + float(z) * z);
  return true;
}
}

void begin() {
  uint8_t id[3];
  if (!Wire.begin(21, 22) || !readRegisters(0x0A, id, sizeof(id)) ||
      memcmp(id, "H43", 3) != 0) {
    Serial.println("[HMC5883L] Expected H43 at 0x1E. Check wiring and sensor model.");
    return;
  }
  Wire.setTimeOut(10);
  Wire.beginTransmission(address);
  Wire.write(0x00);
  Wire.write(0x70);  // Average 8 samples, 15 Hz, normal bias.
  Wire.write(0x20);  // Default gain.
  Wire.write(0x00);  // Continuous mode.
  if (Wire.endTransmission() != 0) {
    Serial.println("[HMC5883L] Configuration failed.");
    return;
  }
  // Calibrate before controller updates start.
  float sum = 0;
  for (int i = 0; i < 5; ++i) {
    delay(80);
    float strength;
    if (!readStrength(strength)) return;
    sum += strength;
  }
  baseline = sum / 5;
  ready = true;
  Serial.printf("[HMC5883L] Baseline %.1f counts. Press R1 to scan.\n", baseline);
}

void scan() {
  if (!ready) {
    Serial.println("[HMC5883L] No baseline. Check sensor and restart with target removed.");
    return;
  }
  float strength;
  if (!readStrength(strength)) return;
  const float delta = fabsf(strength - baseline);
  const bool metal = delta >= threshold;
  StatusLed::show(metal ? StatusLed::GREEN_CHANNEL : StatusLed::RED_CHANNEL);
  Serial.printf("[HMC5883L] %s | field=%.1f baseline=%.1f delta=%.1f threshold=%.1f counts\n",
                metal ? "Magnetic metal likely" : "No magnetic metal detected",
                strength, baseline, delta, threshold);
}
}
