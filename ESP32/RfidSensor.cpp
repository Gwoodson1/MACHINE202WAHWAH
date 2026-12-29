#include "RfidSensor.h"
#include <cstring>

namespace {
    constexpr uint8_t LED_PINS[] = {25, 26, 27};
    const char* const TAG_UIDS[] = {
        "REPLACE_WITH_TAG_1_UID",
        "REPLACE_WITH_TAG_2_UID",
        "REPLACE_WITH_TAG_3_UID"
    };
}

RfidSensor::RfidSensor(uint8_t csPin)
    : nfc(csPin, &SPI) {}

bool RfidSensor::begin() {
    if (taskHandle != nullptr) {
        return true;
    }

    for (uint8_t pin : LED_PINS) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }

    // Default hardware SPI pins on a classic ESP32.
    // CS is managed by the Adafruit library.
    SPI.begin(18, 19, 23, -1);

    if (!nfc.begin() || !nfc.getFirmwareVersion()) {
        Serial.println("PN532 not detected!");
        return false;
    }

    if (!nfc.SAMConfig() ||
        !nfc.setPassiveActivationRetries(0x01)) {
        Serial.println("PN532 configuration failed!");
        return false;
    }

    if (xTaskCreate(taskEntry, "RFID", 4096, this, 1,
                    &taskHandle) != pdPASS) {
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

    bool found = nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A, uid, &uidLength, 1000);

    // Adafruit's UID reader documents support for 4/7-byte UIDs.
    if (!found || (uidLength != 4 && uidLength != 7)) {
        Serial.println("No supported NFC tag detected.");
        return;
    }
    handleTag(uid, uidLength);
}

void RfidSensor::handleTag(const uint8_t* uid, uint8_t length) {
    char uidText[30] = {};
    for (uint8_t i = 0; i < length; ++i) {
        snprintf(uidText + i * 3, sizeof(uidText) - i * 3,
                 i == length - 1 ? "%02X" : "%02X:",
                 static_cast<unsigned>(uid[i]));
    }

    Serial.print("Tag detected: ");
    Serial.println(uidText);

    for (int i = 0; i < 3; ++i) {
        if (strcmp(uidText, TAG_UIDS[i]) == 0) {
            setLed(i);
            return;
        }
    }

    Serial.println("Unknown tag - LED unchanged.");
}

void RfidSensor::setLed(int index) {
    for (int i = 0; i < 3; ++i) {
        digitalWrite(LED_PINS[i], i == index ? HIGH : LOW);
    }
}
