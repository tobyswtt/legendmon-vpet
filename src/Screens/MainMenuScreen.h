#pragma once
#include <TFT_eSPI.h>

enum MainMenuOption {
    MAIN_TRAIN = 0,
    MAIN_MAP = 1,
    MAIN_BOSS = 2,
    MAIN_RECORD = 3,
    MAIN_REMOTE = 4
};

class MainMenuScreen
{
private:
    TFT_eSPI* tft;
    int selectedOption;
    const int totalOptions = 5; 

public:
    MainMenuScreen(TFT_eSPI* display)
    {
        tft = display;
        selectedOption = 0;
    }

    void begin()
    {
        selectedOption = 0;
        draw();
    }

    void nextOption()
    {
        selectedOption = (selectedOption + 1) % totalOptions;
        draw();
    }

    MainMenuOption getSelectedOption() const
    {
        return (MainMenuOption)selectedOption;
    }

    void draw()
    {
        tft->fillScreen(TFT_BLACK);

        // Header
        tft->setTextFont(2);
        tft->setTextSize(1);
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(30, 3);
        tft->print("MAIN MENU");

        const char* options[] = {"Train", "Map", "Boss", "Record", "Remote"};
        int startY = 28;       
        int itemHeight = 34;    

        for (int i = 0; i < totalOptions; i++) {
            int yPos = startY + (i * itemHeight);

            if (i == selectedOption) {
                tft->fillRect(5, yPos - 2, 125, 30, TFT_BLUE);
                tft->setTextColor(TFT_YELLOW);
            } else {
                tft->fillRect(5, yPos - 2, 125, 30, TFT_DARKGREY);
                tft->setTextColor(TFT_WHITE);
            }

            
            tft->setTextFont(1);
            tft->setTextSize(2);
            
            tft->setCursor(14, yPos + 5);
            tft->print(options[i]);
        }

        // Footer area (Y: 208-240)
        tft->fillRect(0, 208, 135, 32, TFT_DARKGREY);
        tft->setTextFont(1);
        tft->setTextSize(1);
        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(6, 216);
        tft->print("OK: Select  SEL: Next");
    }
};