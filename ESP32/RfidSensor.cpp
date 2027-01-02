#include "RfidSensor.h"
#include <cstring>
#include "StatusLed.h"

namespace {
const char* const TAG_UIDS[] = {"04:23:C1:82:36:02:89", "04:03:7C:C8:35:02:89",
                                "04:51:0D:3B:31:02:89"};  // Red, Green, Blue
}  // namespace

RfidSensor::RfidSensor(uint8_t csPin) : nfc(csPin, &SPI) {
}

bool RfidSensor::begin() {
  if (taskHandle != nullptr) {
    return true;
  }

  // Default hardware SPI pins on a classic ESP32.
  // CS is managed by the Adafruit library.
  // sck: 18
  // miso: 19
  Serial.println("[PN532] Starting SPI");
  SPI.begin(18, 19, 23, -1);

  Serial.println("[PN532] Calling nfc.begin()");
  if (!nfc.begin()) {
    Serial.println("[PN532] nfc.begin() failed");
    return false;
  }
  Serial.println("[PN532] Reading firmware version");
  if (!nfc.getFirmwareVersion()) {
    Serial.println("PN532 not detected!");
    return false;
  }

  Serial.println("[PN532] Configuring reader");
  if (!nfc.SAMConfig() || !nfc.setPassiveActivationRetries(0x01)) {
    Serial.println("PN532 configuration failed!");
    return false;
  }

  if (xTaskCreate(taskEntry, "RFID", 4096, this, 1, &taskHandle) != pdPASS) {
    taskHandle = nullptr;
    Serial.println("Could not create RFID task!");
    return false;
  }

  Serial.println("PN532 ready!");
  return true;
}

void RfidSensor::taskEntry(void* parameter) {
  static_cast<RfidSensor*>(parameter)->scanLoop();
}

void RfidSensor::requestScan() {
  if (taskHandle == nullptr) {
    Serial.println("NFC scan unavailable: PN532 is not ready.");
    StatusLed::blinkYellowThreeTimes();
    return;
  }
  xTaskNotifyGive(taskHandle);
}

void RfidSensor::scanLoop() {
  while (true) {
    // Coalesce requests during a scan into at most one pending read.
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    scan();
  }
}

void RfidSensor::scan() {
  uint8_t uid[10] = {};
  uint8_t uidLength = 0;

  bool found = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 1000);

  // Adafruit's UID reader documents support for 4/7-byte UIDs.
  if (!found || (uidLength != 4 && uidLength != 7)) {
    Serial.println("No supported NFC tag detected.");
    StatusLed::blinkYellowThreeTimes();
    return;
  }
  handleTag(uid, uidLength);
}

void RfidSensor::handleTag(const uint8_t* uid, uint8_t length) {
  char uidText[30] = {};
  for (uint8_t i = 0; i < length; ++i) {
    snprintf(uidText + i * 3, sizeof(uidText) - i * 3,
             i == length - 1 ? "%02X" : "%02X:", static_cast<unsigned>(uid[i]));
  }

  Serial.print("Tag detected: ");
  Serial.println(uidText);

  for (int i = 0; i < 3; ++i) {
    if (strcmp(uidText, TAG_UIDS[i]) == 0) {
      StatusLed::show(i);
      return;
    }
  }

  Serial.println("Unknown NFC tag.");
  StatusLed::blinkYellowThreeTimes();
}
