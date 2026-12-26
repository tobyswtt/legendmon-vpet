#pragma once

#include <TFT_eSPI.h>

class RemoteScreen
{
private:

    TFT_eSPI* tft;

public:

    RemoteScreen(
        TFT_eSPI* display
    )
    {
        tft = display;
    }

    void begin()
    {
        tft->fillScreen(
            TFT_BLACK
        );

        tft->setTextColor(
            TFT_GREEN
        );

        tft->setTextFont(2);

        tft->setCursor(15,40);
        tft->print("REMOTE MODE");

        tft->setCursor(15,90);
        tft->print("SEL = UP");

        tft->setCursor(15,120);
        tft->print("OK = DOWN");

        tft->setCursor(15,150);
        tft->print("EXIT = BACK");
    }
};