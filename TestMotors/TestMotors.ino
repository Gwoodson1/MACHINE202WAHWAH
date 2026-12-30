// Runs automatically on startup or reset. Keep the area clear.
#include "Motor.h"
#include "DriveController.h"

// Motor(PWM, DIR) matches sketch_nov29a.
Motor motorA{2, 3};
Motor motorB{4, 5};
Motor motorC{6, 7};
DriveController drivetrain{motorA, motorB, motorC};

constexpr float MAX_SPEED = 0.3f;
constexpr unsigned long SPIN_MS = 5000;

void spin(float direction) {
  digitalWrite(LED_BUILTIN, HIGH);
  drivetrain.rotate(direction);
  delay(SPIN_MS);
  drivetrain.stop();
  digitalWrite(LED_BUILTIN, LOW);
}

void setup() {
  drivetrain.begin();
  drivetrain.setMaxSpeed(MAX_SPEED);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("TestMotors: starting in 3 seconds"));
  delay(3000);

  Serial.println(F("Rotating in place"));
  spin(1.0f);
  delay(2000);
  Serial.println(F("Reversing rotation"));
  spin(-1.0f);
  Serial.println(F("Stopped. Reset to repeat."));
}

void loop() {}
