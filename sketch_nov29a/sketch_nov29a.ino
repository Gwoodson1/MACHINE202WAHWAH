#include <Arduino.h>
#include "LiftController.h"
#include "CoinLiftController.h"
#include "ClawController.h"
#include "Motor.h"
#include "DriveController.h"
#include "ControllerReceiver.h"
#include "ThrowController.h"

LiftController lift;
CoinLiftController coinLift;
ClawController claw;

// Motor(PWM, DIR)
Motor motorA{2, 3};
Motor motorB{4, 5};
Motor motorC{6, 7};

DriveController drivetrain{motorA, motorB, motorC};

ControllerReceiver receiver{Serial1};

ThrowController throwController(drivetrain, lift, claw);

constexpr uint8_t LED_RED = 50;
constexpr uint8_t LED_GREEN = 51;
constexpr uint8_t LED_BLUE = 52;
constexpr uint8_t LED_OFF = LOW;  // Use HIGH for a common-anode LED.
constexpr uint8_t LED_ON = LED_OFF == LOW ? HIGH : LOW;
constexpr unsigned long LED_INTERVAL_MS = 2000;
unsigned long lastColorChange = 0;
bool showingRed = true;

bool wasThrowPressed = true;

void setup() {
  digitalWrite(LED_RED, LED_ON);
  digitalWrite(LED_GREEN, LED_OFF);
  digitalWrite(LED_BLUE, LED_OFF);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  lastColorChange = millis();

  Serial.begin(115200);
  lift.begin();
  coinLift.begin();
  claw.begin();

  drivetrain.begin();

  drivetrain.setMaxSpeed(0.60f);

  Serial1.begin(115200);
}

void loop() {
  receiver.update();

  ControllerPacket data = receiver.getData();

  const bool connected = receiver.isConnected();
  const uint16_t buttons = connected ? data.buttons : 0;

  const bool throwPressed = (buttons & L1) != 0;

  if (!connected) {
    if (throwController.isActive()) {
      throwController.cancel();
    }

    drivetrain.stop();
    lift.handleControllerInput(0);
    wasThrowPressed = true;

  } else {
    // Rising-edge detection.
    if (throwPressed && !wasThrowPressed) {
      // Placeholder
      throwController.start(255, 1100);
    }

    wasThrowPressed = throwPressed;

    if (throwController.isActive()) {
      throwController.update(millis());
    } else {
      // Normal manual control.
      drivetrain.drive(data.x, data.y, data.rotation);
      lift.handleControllerInput(buttons);
      claw.handleControllerInput(buttons);
    }
  }

  // The coin lift remains independently controlled.
  coinLift.handleControllerInput(buttons);

  const unsigned long now = millis();

  lift.update(now);
  coinLift.update(now);

  // LED animation.
  if (now - lastColorChange >= LED_INTERVAL_MS) {
    lastColorChange = now;
    showingRed = !showingRed;

    digitalWrite(LED_RED, showingRed ? LED_ON : LED_OFF);
    digitalWrite(LED_BLUE, showingRed ? LED_OFF : LED_ON);
  }
}