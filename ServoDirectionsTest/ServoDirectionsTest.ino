#include <Arduino.h>
#include <Servo.h>

Servo lift_top;
Servo lift_bottom;
unsigned long lastSlewTime;
int currentPulseUs = 920;

void setup() {
  lift_top.attach(8, 920, 1400);
  lastSlewTime = millis();
}

void loop() {
  if (millis() - lastSlewTime < 10) {
    return;
  }
  lastSlewTime = millis();

  int direction = 1;
  const int JOG_STEP_US = 10;
  const int nextPulseUs = constrain(currentPulseUs + direction * JOG_STEP_US, 920, 1400);
  if (nextPulseUs != currentPulseUs) {
    currentPulseUs = nextPulseUs;
    lift_top.writeMicroseconds(currentPulseUs);
  }
}