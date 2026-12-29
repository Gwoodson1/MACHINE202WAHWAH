#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_PN532.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

class RfidSensor {
public:
    explicit RfidSensor(uint8_t csPin = 5);
    bool begin();

private:
    Adafruit_PN532 nfc;
    TaskHandle_t taskHandle = nullptr;

    uint8_t lastUid[10] = {};
    uint8_t lastUidLength = 0;
    uint8_t missedScans = 0;

    static void taskEntry(void* parameter);
    void scanLoop();
    void scan();
    void handleTag(const uint8_t* uid, uint8_t length);
    void setLed(int index);
};
