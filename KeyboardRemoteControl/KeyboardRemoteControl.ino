#include <Arduino.h>
#include <BLEDevice.h>
#include "ControllerData.h"

// Chrome sends the full set of held keys every 40 ms, or "-" for neutral.
constexpr char SERVICE[] = "fb425091-927f-4a91-ac29-ce29df316a61";
constexpr char INPUT_UUID[] = "fb425092-927f-4a91-ac29-ce29df316a61";
constexpr unsigned long PRESS_MS = 150;
struct InputState {
  ControllerPacket packet;
  unsigned long receivedAt = 0;
};
QueueHandle_t latest;

class Keyboard : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* input) override {
    const auto keys = input->getValue();
    InputState state;
    state.receivedAt = millis();
    auto& p = state.packet;
    const char* allowed = "wasdqerfco";
    bool valid = keys.length() > 0 && keys.length() <= 10;
    for (size_t i = 0; valid && i < keys.length(); ++i) {
      valid = keys[i] && strchr(allowed, keys[i]);
    }
    if (valid) {
      auto held = [&](char key) { return strchr(keys.c_str(), key) != nullptr; };
      p.x = held('d') - held('a');
      p.y = held('w') - held('s');
      p.rotation = held('e') - held('q');
      if (held('r')) p.buttons |= TRIANGLE;
      if (held('f')) p.buttons |= CROSS;
      if (held('c')) p.buttons |= SQUARE;
      if (held('o')) p.buttons |= CIRCLE;
      p.connected = true;
    }
    xQueueOverwrite(latest, &state);
  }
};

class Link : public BLEServerCallbacks {
  void onDisconnect(BLEServer* server) override {
    InputState stop;
    xQueueOverwrite(latest, &stop);
    server->startAdvertising();
  }
};

void setup() {
  Serial2.begin(115200, SERIAL_8N1, -1, 17);
  latest = xQueueCreate(1, sizeof(InputState));
  if (!latest) return;
  BLEDevice::init("WAHWAH");
  auto server = BLEDevice::createServer();
  server->setCallbacks(new Link());
  auto service = server->createService(SERVICE);
  auto input = service->createCharacteristic(INPUT_UUID, BLECharacteristic::PROPERTY_WRITE);
  input->setCallbacks(new Keyboard());
  service->start();
  auto advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE);
  advertising->setScanResponse(true);
  advertising->start();
}

void loop() {
  InputState state;
  if (latest && xQueuePeek(latest, &state, 0) &&
      millis() - state.receivedAt < PRESS_MS && state.packet.connected) {
    const auto& p = state.packet;
    // ControllerReceiver expects x,y,rotation,buttons,dpad,connected.
    Serial2.printf("%d,%d,%d,%u,0,1\n", int(p.x), int(p.y), int(p.rotation), unsigned(p.buttons));
  } else {
    Serial2.print("0,0,0,0,0,0\n");
  }
  delay(10);
}
