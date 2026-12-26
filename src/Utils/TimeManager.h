#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>

class TimeManager
{
private:
    int currentHour = 12;
    int currentMinute = 0;

    unsigned long lastMinuteMillis = 0;
    unsigned long lastSyncMillis = 0;

    bool timeInitialized = false;

    const char* wifiSSID = nullptr;
    const char* wifiPassword = nullptr;

    long gmtOffset = 0;
    int daylightOffset = 0;
    const char* ntpServerName = nullptr;

    static constexpr unsigned long MINUTE_MS = 60000UL;
    static constexpr unsigned long SYNC_INTERVAL_MS = 3600000UL; // 1 hour

private:

    bool syncNtpTime()
    {
        Serial.println("Starting NTP sync...");

        WiFi.begin(wifiSSID, wifiPassword);

        unsigned long startTime = millis();

        while (WiFi.status() != WL_CONNECTED &&
               millis() - startTime < 6000)
        {
            delay(250);
            Serial.print(".");
        }

        if (WiFi.status() != WL_CONNECTED)
        {
            Serial.println();
            Serial.println("WiFi connection failed.");

            WiFi.disconnect(true);
            WiFi.mode(WIFI_OFF);

            return false;
        }

        Serial.println();
        Serial.println("WiFi connected.");

        configTime(
            gmtOffset,
            daylightOffset,
            ntpServerName
        );

        struct tm timeinfo;
        int retry = 0;

        while (!getLocalTime(&timeinfo) && retry < 6)
        {
            delay(500);
            retry++;
        }

        if (retry >= 6)
        {
            Serial.println("NTP sync failed.");

            WiFi.disconnect(true);
            WiFi.mode(WIFI_OFF);

            return false;
        }

        currentHour = timeinfo.tm_hour;
        currentMinute = timeinfo.tm_min;

        timeInitialized = true;

        Serial.printf(
            "Time synced: %02d:%02d\n",
            currentHour,
            currentMinute
        );

        WiFi.disconnect(true);
        WiFi.mode(WIFI_OFF);

        Serial.println("WiFi disabled.");

        return true;
    }

public:

    TimeManager()
    {
    }

    void initNTP(
        const char* ssid,
        const char* password,
        long gmtOffset_sec,
        int daylightOffset_sec,
        const char* ntpServer
    )
    {
        wifiSSID = ssid;
        wifiPassword = password;

        gmtOffset = gmtOffset_sec;
        daylightOffset = daylightOffset_sec;
        ntpServerName = ntpServer;

        syncNtpTime();

        lastMinuteMillis = millis();
        lastSyncMillis = millis();
    }

    void update()
    {
        unsigned long currentMillis = millis();

        while (currentMillis - lastMinuteMillis >= MINUTE_MS)
        {
            lastMinuteMillis += MINUTE_MS;

            currentMinute++;

            if (currentMinute >= 60)
            {
                currentMinute = 0;
                currentHour++;

                if (currentHour >= 24)
                {
                    currentHour = 0;
                }
            }
        }

        if (currentMillis - lastSyncMillis >= SYNC_INTERVAL_MS)
        {
            Serial.println("Hourly time sync attempt.");

            if (syncNtpTime())
            {
                Serial.println("Time updated from NTP.");
            }
            else
            {
                Serial.println("Sync failed. Continuing with local clock.");
            }

            lastSyncMillis = currentMillis;
        }
    }

    String getTimeString()
    {
        char buffer[6];

        sprintf(
            buffer,
            "%02d:%02d",
            currentHour,
            currentMinute
        );

        return String(buffer);
    }

    int getHour() const
    {
        return currentHour;
    }

    int getMinute() const
    {
        return currentMinute;
    }

    bool isTimeInitialized() const
    {
        return timeInitialized;
    }
};