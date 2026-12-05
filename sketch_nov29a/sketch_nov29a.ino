#include <Arduino.h>
#include <Servo.h>

constexpr uint8_t SERVO_PIN = 9;
constexpr int MIN_PULSE_US = 900;     // Stock lower bound (~ -60 deg)
constexpr int CENTER_PULSE_US = 1500; // Neutral center (0 deg)
constexpr int MAX_PULSE_US = 2100;    // Stock upper bound (~ +60 deg)

constexpr int JOG_STEP_US = 10;                // Pulse change per 'a'/'d' keypress
constexpr unsigned long SLEW_INTERVAL_MS = 10; // Update period for smooth motion
constexpr int SLEW_RATE_US = 15;               // Max microseconds moved per interval

Servo d645mw;

int currentPulseUs = CENTER_PULSE_US;
int targetPulseUs = CENTER_PULSE_US;
unsigned long lastSlewTime = 0;

void handleSerialInput() {
  while (Serial.available() > 0) {
    char key = Serial.read();

    switch (key) {
      case 'a':
      case 'A':
        targetPulseUs = constrain(targetPulseUs - JOG_STEP_US, MIN_PULSE_US, MAX_PULSE_US);
        break;
      case 'd':
      case 'D':
        targetPulseUs = constrain(targetPulseUs + JOG_STEP_US, MIN_PULSE_US, MAX_PULSE_US);
        break;
      case 'c':
      case 'C':
        targetPulseUs = CENTER_PULSE_US;
        break;
      case '1':
        targetPulseUs = MIN_PULSE_US;
        break;
      case '2':
        targetPulseUs = MAX_PULSE_US;
        break;
      default:
        // Ignore newline (\n) and carriage return (\r) characters
        continue;
    }

    Serial.print("Target Pulse (us): ");
    Serial.println(targetPulseUs);
  }
}

// void updateServoMotion(unsigned long now) {
//   if (now - lastSlewTime >= SLEW_INTERVAL_MS) {
//     lastSlewTime = now;

//     if (currentPulseUs < targetPulseUs) {
//       currentPulseUs = min(currentPulseUs + SLEW_RATE_US, targetPulseUs);
//       d645mw.writeMicroseconds(currentPulseUs);
//     } else if (currentPulseUs > targetPulseUs) {
//       currentPulseUs = max(currentPulseUs - SLEW_RATE_US, targetPulseUs);
//       d645mw.writeMicroseconds(currentPulseUs);
//     }
//   }
// }

void updateServoMotion(unsigned long now) {
  if (now - lastSlewTime >= SLEW_INTERVAL_MS) {
    lastSlewTime = now;

    if (currentPulseUs == targetPulseUs) {
      return;
    }

    if (currentPulseUs < targetPulseUs) {
      currentPulseUs = min(
        currentPulseUs + SLEW_RATE_US,
        targetPulseUs
      );
    } else {
      currentPulseUs = max(
        currentPulseUs - SLEW_RATE_US,
        targetPulseUs
      );
    }

    d645mw.writeMicroseconds(currentPulseUs);

    Serial.print("Current: ");
    Serial.print(currentPulseUs);
    Serial.print(" | Target: ");
    Serial.println(targetPulseUs);
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  d645mw.attach(SERVO_PIN, MIN_PULSE_US, MAX_PULSE_US);
  d645mw.writeMicroseconds(MAX_PULSE_US);
  delay(1000);
}

void loop() {
  handleSerialInput();
  updateServoMotion(millis());
}

// void loop() {
//   Serial.println("Moving to MIN (900 us)");
//   d645mw.writeMicroseconds(MIN_PULSE_US);
//   delay(2000);

//   Serial.println("Moving to CENTER (1500 us)");
//   d645mw.writeMicroseconds(CENTER_PULSE_US);
//   delay(2000);

//   Serial.println("Moving to MAX (2100 us)");
//   d645mw.writeMicroseconds(MAX_PULSE_US);
//   delay(2000);

//   Serial.println("Moving to CENTER (1500 us)");
//   d645mw.writeMicroseconds(CENTER_PULSE_US);
//   delay(2000);
// }