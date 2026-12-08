#include <Arduino.h>

void setup() {
  Serial.begin(115200);

  // Keep the motor driver disabled throughout this diagnostic.
  digitalWrite(22, LOW);
  digitalWrite(23, LOW);
  digitalWrite(3, LOW);
  pinMode(22, OUTPUT);
  pinMode(23, OUTPUT);
  pinMode(3, OUTPUT);

  pinMode(2, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("PIN 2 DIAGNOSTIC - motor driver disabled");
}

void loop() {
  digitalWrite(2, HIGH);
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("Pin 2 HIGH: expect about 5 V for 5 seconds");
  delay(5000);

  digitalWrite(2, LOW);
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("Pin 2 LOW: expect about 0 V for 5 seconds");
  delay(5000);
}
