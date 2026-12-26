#pragma once
#include <Arduino.h>

class VibrationSensor
{
private:
    int pin;

public:
    VibrationSensor(int sensorPin)
    {
        pin = sensorPin;
    }

    void begin()
    {
        pinMode(pin, INPUT_PULLUP);
    }

    
    bool isTriggered()
    {
        if (digitalRead(pin) == LOW) {
            delay(30); 
            if (digitalRead(pin) == LOW) {
                
                unsigned long waitStart = millis();
                while (digitalRead(pin) == LOW && (millis() - waitStart < 300)) {
                    delay(10);
                }
                return true;
            }
        }
        return false;
    }
};