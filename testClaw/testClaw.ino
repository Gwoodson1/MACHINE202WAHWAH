#include <Servo.h>

// Positional servo: small target changes limit travel, not motor torque.
constexpr byte CLAW_PIN = 10;
constexpr int CLOSED_US = 1100;
constexpr int OPEN_US = 1500;
constexpr int CLOCKWISE_STEP_US = -5;  // Change to +5 if direction is reversed.

Servo claw;
int targetUs = OPEN_US;

void setup() {
  Serial.begin(115200);
  claw.attach(CLAW_PIN);
  claw.writeMicroseconds(targetUs);
  Serial.println(F("d = clockwise, a = counterclockwise. Target (us):"));
  Serial.println(targetUs);
}

void loop() {
  const int key = Serial.read();
  if (key != 'd' && key != 'a') {
    return;
  }

  const int nextUs = targetUs + (key == 'd' ? CLOCKWISE_STEP_US : -CLOCKWISE_STEP_US);
  if (nextUs < CLOSED_US || nextUs > OPEN_US) {
    Serial.println(F("At travel limit"));
    return;
  }

  targetUs = nextUs;
  claw.writeMicroseconds(targetUs);
  Serial.println(targetUs);
  delay(50);  // Space out steps when multiple characters arrive together.
}
