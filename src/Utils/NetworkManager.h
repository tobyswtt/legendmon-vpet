#pragma once
#include <WiFi.h>
#include "TimeManager.h"

class WiFiHelper
{
private:
    const char* ssid;
    const char* password;
    const char* ntpServer;
    long gmtOffset_sec;
    int daylightOffset_sec;

public:
    WiFiHelper(const char* s, const char* p, const char* ntp, long gmt, int daylight)
    {
        ssid = s;
        password = p;
        ntpServer = ntp;
        gmtOffset_sec = gmt;
        daylightOffset_sec = daylight;
    }

    void initNTP(TimeManager& timeMgr)
    {
        Serial.print("[Network] Connecting to WiFi: ");
        Serial.println(ssid);

        WiFi.begin(ssid, password);
        unsigned long startAttemptTime = millis();

        // Attempt Wi-Fi connection with an 8-second timeout
        while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 8000) {
            delay(500);
            Serial.print(".");
        }

        if (WiFi.status() == WL_CONNECTED) {
            Serial.println("\n[Network] WiFi connected!");
            timeMgr.initNTP(ssid, password, gmtOffset_sec, daylightOffset_sec, ntpServer);
        } else {
            Serial.println("\n[Network] WiFi connection failed or skipped. Running offline.");
        }
    }
};