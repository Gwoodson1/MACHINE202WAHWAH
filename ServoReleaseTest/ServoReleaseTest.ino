#include <Servo.h>

Servo servo;

void setup() {
  Serial.begin(115200);
  servo.attach(9);
  servo.writeMicroseconds(1160);
  Serial.println("ATTACHED");
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();

    if (command == 'd') {
      servo.detach();
      digitalWrite(8, LOW);
      Serial.println("DETACHED");
    }

    if (command == 'a') {
      servo.attach(8);
      servo.writeMicroseconds(1160);
      Serial.println("ATTACHED");
    }
  }
}