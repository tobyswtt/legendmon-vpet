#pragma once
#include <Arduino.h>

class PowerManager {
private:
    int backlightPin;
    int batteryPin; 
    unsigned long lastActivityTime;
    const unsigned long sleepTimeout = 60000; 
    bool isScreenOn = true;

public:
    // Support both 1 or 2 arguments for flexibility
    PowerManager(int blPin = 32, int batPin = 34) 
        : backlightPin(blPin), batteryPin(batPin), lastActivityTime(0), isScreenOn(true) {}

    void begin() {
        pinMode(backlightPin, OUTPUT);
        pinMode(batteryPin, INPUT);
        
        // Set ADC attenuation to support up to ~3.3V readings
        analogSetAttenuation(ADC_11db);

        ledcAttach(backlightPin, 5000, 8); 
        turnOn();
    }

    // Get battery percentage (0-100%)
    int getBatteryPercentage() {
        long sum = 0;
        int samples = 5;
        for (int i = 0; i < samples; i++) {
            sum += analogRead(batteryPin);
            delay(2);
        }
        int rawValue = sum / samples;

        float pinVoltage = (rawValue / 4095.0) * 3.3;
        float batteryVoltage = pinVoltage * 2.0; // 1:2 voltage divider on board

        const float MAX_VOLTAGE = 4.2; 
        const float MIN_VOLTAGE = 3.3; 

        int percent = (int)(((batteryVoltage - MIN_VOLTAGE) / (MAX_VOLTAGE - MIN_VOLTAGE)) * 100.0);
        return constrain(percent, 0, 100);
    }

    float getBatteryVoltage() {
        int rawValue = analogRead(batteryPin);
        float pinVoltage = (rawValue / 4095.0) * 3.3;
        return pinVoltage * 2.0;
    }

    void setBrightness(uint8_t brightness) {
        ledcWrite(backlightPin, brightness);
    }

    void turnOff() {
        setBrightness(0);
        isScreenOn = false;
    }

    void turnOn() {
        setBrightness(255);
        isScreenOn = true;
        lastActivityTime = millis();
    }

    void registerActivity() {
        lastActivityTime = millis();
        if (!isScreenOn) {
            turnOn();
        }
    }

void update() {

        if (isScreenOn && (millis() - lastActivityTime > sleepTimeout)) {
            turnOff();
        }
        
    }
};

extern PowerManager powerMgr;