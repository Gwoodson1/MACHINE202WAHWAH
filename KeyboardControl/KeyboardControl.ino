#include <Arduino.h>
#include "ControllerData.h"
#include "LiftController.h"
#include "CoinLiftController.h"
#include "ClawController.h"
#include "Motor.h"
#include "DriveController.h"

// Serial terminals send characters without key-up events.
constexpr unsigned long PRESS_MS = 150;
struct Key {
  char letter;
  bool down;
  unsigned long lastPress;
};

CoinLiftController coinLift;
int pendingCoinSteps = 0;

// Match the controller's 10 ms slew interval so each jog gets one 10 us step.
void updateCoinLift(unsigned long now) {
  static unsigned long lastUpdate = now;
  if (now - lastUpdate < 10)
    return;
  lastUpdate = now;

  if (pendingCoinSteps == 0) {
    coinLift.update(now);
    return;
  }

  const int step = pendingCoinSteps > 0 ? 1 : -1;
  coinLift.handleControllerInput(step > 0 ? L2 : L1);
  coinLift.update(now);
  coinLift.handleControllerInput(0);
  pendingCoinSteps -= step;
}

Key keys[] = {{'w', false, 0}, {'s', false, 0}, {'a', false, 0}, {'d', false, 0}, {'q', false, 0},
              {'e', false, 0}, {'r', false, 0}, {'f', false, 0}, {'c', false, 0}, {'o', false, 0}};

bool pressed(char letter) {
  for (const auto& key : keys) {
    if (key.letter == letter)
      return key.down;
  }
  return false;
}

ControllerPacket readKeyboard(unsigned long now) {
  for (auto& key : keys) {
    if (now - key.lastPress >= PRESS_MS)
      key.down = false;
  }

  while (Serial.available()) {
    int ch = Serial.read();
    if (ch >= 'A' && ch <= 'Z')
      ch += 'a' - 'A';
    if (ch == 'y' || ch == 'h') {
      coinLift.handleControllerInput(0);
      pendingCoinSteps = constrain(pendingCoinSteps + (ch == 'y' ? -1 : 1), -200, 200);
      continue;
    }
    // Keep moving to the selected endpoint after the serial key expires.
    if (ch == 'b') {
      pendingCoinSteps = 0;
      coinLift.resetToCenter();
      continue;
    }
    if (ch == 't' || ch == 'g') {
      pendingCoinSteps = 0;
      coinLift.handleControllerInput(ch == 't' ? L1 : L2);
      continue;
    }
    if (ch == ' ' || ch == 'x') {
      pendingCoinSteps = 0;
      coinLift.handleControllerInput(0);
      for (auto& key : keys)
        key.down = false;
      continue;
    }
    for (auto& key : keys) {
      if (ch == key.letter) {
        key.down = true;
        key.lastPress = now;
      }
    }
  }

  ControllerPacket data;
  data.x = pressed('d') - pressed('a');
  data.y = pressed('w') - pressed('s');
  data.rotation = pressed('e') - pressed('q');
  if (pressed('r'))
    data.buttons |= TRIANGLE;
  if (pressed('f'))
    data.buttons |= CROSS;
  if (pressed('c'))
    data.buttons |= SQUARE;
  if (pressed('o'))
    data.buttons |= CIRCLE;
  return data;
}

LiftController lift;
ClawController claw;

void reportServoPulses() {
  static int lastTop = -1, lastBottom = -1, lastClaw = -1, lastCoin = -1;
  const int top = lift.topPulseUs();
  const int bottom = lift.bottomPulseUs();
  const int grip = claw.pulseUs();
  const int coin = coinLift.pulseUs();
  if (coin == lastCoin && top == lastTop && bottom == lastBottom && grip == lastClaw)
    return;

  Serial.print(F("Lift top: "));
  Serial.print(top);
  Serial.print(F(" us | Lift bottom: "));
  Serial.print(bottom);
  Serial.print(F(" us | Claw: "));
  Serial.print(grip);
  Serial.print(F(" us | Coin lift: "));
  Serial.print(coin);
  lastCoin = coin;
  Serial.println(F(" us"));
  lastTop = top;
  lastBottom = bottom;
  lastClaw = grip;
}

// Motor(PWM, DIR)
Motor motorA{2, 3};
Motor motorB{4, 5};
Motor motorC{6, 7};

DriveController drivetrain{motorA, motorB, motorC};

constexpr uint8_t LED_RED = 50;
constexpr uint8_t LED_GREEN = 51;
constexpr uint8_t LED_BLUE = 52;
constexpr uint8_t LED_OFF = LOW;  // Use HIGH for a common-anode LED.
constexpr uint8_t LED_ON = LED_OFF == LOW ? HIGH : LOW;
constexpr unsigned long LED_INTERVAL_MS = 2000;
unsigned long lastColorChange = 0;
bool showingRed = true;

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
  claw.begin(1100);

  drivetrain.begin();

  drivetrain.setMaxSpeed(0.3f);

  Serial.println(F("W/S forward/back | A/D strafe | Q/E turn left/right"));
  Serial.println(F("R/F lift up/down | C/O close/open | X or space release all"));
  Serial.println(F("Movement keys last 150 ms. Repeat to hold."));
  Serial.println(F("Coin lift: T/G extend/lower | Y/H -/+10 us | B center | X or space stop"));
  reportServoPulses();
}

void loop() {
  const unsigned long now = millis();
  const ControllerPacket data = readKeyboard(now);
  lift.handleControllerInput(data.buttons);
  claw.handleControllerInput(data.buttons);
  lift.update(now);
  updateCoinLift(now);
  drivetrain.drive(data.x, data.y, data.rotation);
  reportServoPulses();

  if (now - lastColorChange >= LED_INTERVAL_MS) {
    lastColorChange = now;
    showingRed = !showingRed;
    digitalWrite(LED_RED, showingRed ? LED_ON : LED_OFF);
    digitalWrite(LED_BLUE, showingRed ? LED_OFF : LED_ON);
  }
}
