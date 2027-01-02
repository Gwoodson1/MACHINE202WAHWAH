#include <Arduino.h>
#include <Servo.h>
#include <util/atomic.h>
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

constexpr uint8_t COIN_CLAMP_PIN = 12;
constexpr int COIN_CLAMP_CLOSED_US = 900;
constexpr int COIN_CLAMP_OPEN_US = 1500;
Servo coinClamp;
int coinClampUs = COIN_CLAMP_CLOSED_US;

void updateCoinClamp(uint8_t dpad) {
  constexpr uint8_t DPAD_RIGHT = 1 << 2;
  constexpr uint8_t DPAD_LEFT = 1 << 3;
  const bool open = (dpad & DPAD_RIGHT) != 0;
  const bool close = (dpad & DPAD_LEFT) != 0;
  if (open == close) return;

  // Match the main claw's one-microsecond step per loop.
  const int target = coinClampUs + (open ? 1 : -1);
  const int next = constrain(target, COIN_CLAMP_CLOSED_US, COIN_CLAMP_OPEN_US);
  if (next == coinClampUs) return;
  coinClampUs = next;
  coinClamp.writeMicroseconds(coinClampUs);
}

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

// Log commanded pulse widths on USB only. Serial1 carries controller packets.
void logServoChanges() {
  static int lastTop = -1, lastBottom = -1, lastCoin = -1, lastClaw = -1;
  static int lastClamp = -1;
  const int top = lift.topPulseUs();
  const int bottom = lift.bottomPulseUs();
  const int coin = coinLift.pulseUs();
  const int grip = claw.getCurrentPulseUs();

  if (top != lastTop || bottom != lastBottom) {
    Serial.print(F("Lift top="));
    Serial.print(top);
    Serial.print(F(" us bottom="));
    Serial.print(bottom);
    Serial.println(F(" us"));
    lastTop = top;
    lastBottom = bottom;
  }
  if (coin != lastCoin) {
    Serial.print(F("Coin lift="));
    Serial.print(coin);
    Serial.println(F(" us"));
    lastCoin = coin;
  }
  if (grip != lastClaw) {
    Serial.print(F("Claw="));
    Serial.print(grip);
    Serial.println(F(" us"));
    lastClaw = grip;
  }
  if (coinClampUs != lastClamp) {
    Serial.print(F("Coin clamp="));
    Serial.print(coinClampUs);
    Serial.println(F(" us"));
    lastClamp = coinClampUs;
  }
}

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
  // Set the closed pulse before the timer can send the default 1500 us.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    coinClamp.attach(COIN_CLAMP_PIN);
    coinClamp.writeMicroseconds(coinClampUs);
  }
  logServoChanges();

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

  // Bluepad32 D-pad bits.
  constexpr uint8_t DPAD_UP = 1 << 0;
  constexpr uint8_t DPAD_DOWN = 1 << 1;
  const uint8_t dpad = connected ? data.dpad : 0;
  const bool coinUp = (dpad & DPAD_UP) != 0;
  const bool coinDown = (dpad & DPAD_DOWN) != 0;
  coinLift.setDirection(coinUp - coinDown);
  updateCoinClamp(dpad);

  const unsigned long now = millis();

  lift.update(now);
  coinLift.update(now);
  logServoChanges();

  // LED animation.
  if (now - lastColorChange >= LED_INTERVAL_MS) {
    lastColorChange = now;
    showingRed = !showingRed;

    digitalWrite(LED_RED, showingRed ? LED_ON : LED_OFF);
    digitalWrite(LED_BLUE, showingRed ? LED_OFF : LED_ON);
  }
}
