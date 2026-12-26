#pragma once

#include <TFT_eSPI.h>

class MenuScreen
{
private:
    TFT_eSPI* tft;
    int selectedIndex = 0; // 0: HP, 1: SPD, 2: ATK, 3: DEF
    const char* options[4] = {"Train HP", "Train SPD", "Train ATK", "Train DEF"};

public:
    MenuScreen(TFT_eSPI* display)
    {
        tft = display;
    }

    void begin()
    {
        selectedIndex = 0;
        draw();
    }

    void nextOption()
    {
        selectedIndex = (selectedIndex + 1) % 4;
        draw();
    }

    void prevOption()
    {
        selectedIndex = (selectedIndex - 3) % 4;
        if (selectedIndex < 0) selectedIndex += 4;
        draw();
    }

    int getSelectedStat()
    {
        return selectedIndex;     }

    void draw()
    {
        tft->fillScreen(TFT_BLACK);

        // Header
        tft->fillRect(0, 0, 135, 24, TFT_MAROON);
        tft->setTextFont(2);
        tft->setTextSize(1); 
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(18, 4);
        tft->print("SELECT TRAIN");

        // Menu options
        for (int i = 0; i < 4; i++) {
            int y = 35 + (i * 42); 
            
            if (i == selectedIndex) {
                
                tft->fillRect(5, y - 2, 125, 36, TFT_BLUE);
                tft->setTextColor(TFT_YELLOW);
            } else {
                tft->fillRect(5, y - 2, 125, 36, TFT_DARKGREY);
                tft->setTextColor(TFT_WHITE);
            }

            
            tft->setTextFont(2);
            tft->setTextSize(2); 
            
            tft->setCursor(12, y + 2);
            tft->print(options[i]);
        }

        // Footer instructions
        tft->fillRect(0, 210, 135, 30, TFT_DARKGREY);
        tft->setTextFont(1);
        tft->setTextSize(1); 
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(6, 218);
        tft->print("SEL:Move OK:Go BACK:Exit");
    }
};