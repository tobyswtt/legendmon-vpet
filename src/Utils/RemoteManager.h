#pragma once

#include <BleKeyboard.h>
#include "esp_bt.h"

class RemoteManager
{
private:
    BleKeyboard bleKeyboard;
    bool started = false;

public:
    RemoteManager() :
        bleKeyboard(
            "BlueSlime Remote",
            "Toby",
            100
        )
    {
    }

    void begin()
    {
        if (!started) {
            esp_bt_controller_enable(ESP_BT_MODE_BLE);
            bleKeyboard.begin();
            started = true;
            Serial.println("[Remote] BleKeyboard initialized.");
        }
    }

    void end()
    {
        if (started) {
            bleKeyboard.end();
            esp_bt_controller_disable();
            started = false;
            Serial.println("[Remote] BleKeyboard stopped.");
        }
    }

    bool isConnected()
    {
        return started && bleKeyboard.isConnected();
    }

    bool connected()
    {
        return isConnected();
    }

    void pageUp()
    {
        if (connected())
        {
            bleKeyboard.write(KEY_UP_ARROW); 
            Serial.println("[Remote] Sent: Arrow Up (Page Up)");
        }
        else
        {
            Serial.println("[Remote] Failed to send: Not connected!");
        }
    }

    void pageDown()
    {
        if (connected())
        {
            bleKeyboard.write(KEY_DOWN_ARROW);
            Serial.println("[Remote] Sent: Arrow Down (Page Down)");
        }
        else
        {
            Serial.println("[Remote] Failed to send: Not connected!");
        }
    }

    void nextSlide()
    {
        if (connected())
        {
            bleKeyboard.write(KEY_RIGHT_ARROW);
            Serial.println("[Remote] Sent: Right Arrow");
        }
    }

    void previousSlide()
    {
        if (connected())
        {
            bleKeyboard.write(KEY_LEFT_ARROW);
            Serial.println("[Remote] Sent: Left Arrow");
        }
    }
};