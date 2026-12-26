#pragma once

#include <TFT_eSPI.h>
#include "../Assets/SpriteRenderer.h"
#include "../Monsters/PlayableMonsterManager.h"
#include "../Utils/TimeManager.h"
#include "../Utils/TimeManager.h"
#include "../Utils/PowerManager.h"
#include "../Utils/SaveManager.h"

class HomeScreen
{
private:
    TFT_eSPI* tft;
    TimeManager* timeMgr;
    SaveManager* saveMgr;

    bool frameToggle = false;
    unsigned long lastFrame = 0;

    String lastTimeString = "";

    int currentMonsterIndex = 0;
 



public:
    HomeScreen(TFT_eSPI* display, TimeManager* tm, SaveManager* save)
    {
        tft = display;
        timeMgr = tm;
        saveMgr = save;       
    }

    void nextMonster()
    {
        int x = 19;
        int y = 60;
        tft->fillRect(x, y, 96, 96, TFT_BLACK);

        
        currentMonsterIndex = (currentMonsterIndex + 1) % PlayableMonsterManager::getCount();

        refreshAll();
    }

    void resetToDefaultMonster()
    {
        currentMonsterIndex = 0;
        refreshAll();
    }

    int getCurrentMonsterIndex()
    {
        return currentMonsterIndex;
    }

    void begin()
    {
        tft->fillScreen(TFT_BLACK);
        lastTimeString = timeMgr->getTimeString();
        refreshAll();
    }

    void update()
    {
        unsigned long currentMillis = millis();

        // Sprite animation
        if (currentMillis - lastFrame >= 600)
        {
            frameToggle = !frameToggle;
            lastFrame = currentMillis;

            drawMonster();
        }

        // Update clock
        timeMgr->update();

        String currentTime = timeMgr->getTimeString();

if (currentTime != lastTimeString)
{
    lastTimeString = currentTime;
    drawTopBar();
}
else
{
    static uint32_t lastRuntimeDisplay = 0;

    uint32_t currentRuntime =
        millis() / 60000UL;

    if (currentRuntime != lastRuntimeDisplay)
    {
        lastRuntimeDisplay =
            currentRuntime;

        drawTopBar();
    }
}
    }

    void refreshAll()
    {
        drawTopBar();
        drawMonster();
        drawBottomBar();
    }

    void drawTopBar()
    {
        tft->fillRect(0, 0, 135, 24, TFT_DARKGREY);

        tft->setTextFont(2);
        tft->setTextColor(TFT_WHITE);

        tft->setCursor(6, 4);
        tft->print(timeMgr->getTimeString());

        tft->setTextFont(1);


// Battery display (currently disabled)
//        int batPercent = powerMgr.getBatteryPercentage();
//
//        tft->setCursor(92, 8);
//        tft->setTextColor(TFT_GREEN);
//        tft->print("BAT:");
//        tft->print(batPercent);
//        tft->print("%");


// current and last runtime

uint32_t currentRuntime =
    millis() / 60000UL;

uint32_t lastRuntime =
    saveMgr->loadLastRuntime();

tft->setCursor(58, 8);
tft->setTextColor(TFT_GREEN);

tft->print("C:");
tft->print(currentRuntime);

tft->setCursor(96, 8);

tft->print("L:");
tft->print(lastRuntime);

    }

    void drawMonster()
    {
        int x = 19;
        int y = 60;

        Monster& m = PlayableMonsterManager::getMonster(currentMonsterIndex);

        if (m.sprites == nullptr)
        {
            return;
        }

        const uint16_t* currentFrame = m.sprites->idle[0];

        if (frameToggle && m.sprites->idle[1] != nullptr)
        {
            currentFrame = m.sprites->idle[1];
        }

        drawRgbSprite(
            tft,
            x,
            y,
            currentFrame,
            m.sprites->width,
            m.sprites->height,
            2
        );
    }

    void drawBottomBar()
    {
        tft->fillRect(0, 200, 135, 40, TFT_DARKGREY);

        tft->setTextFont(1);
        tft->setTextSize(1);

        Monster& m = PlayableMonsterManager::getMonster(currentMonsterIndex);

        tft->setTextColor(TFT_WHITE);

        tft->setCursor(4, 202);
        tft->print("ID:");
        tft->print(m.id);

        int nameWidth = strlen(m.name.c_str()) * 6;
        int nameX = 130 - nameWidth;

        tft->setCursor(nameX > 60 ? nameX : 60, 202);
        tft->print(m.name);

        tft->setTextFont(2);
        tft->setTextColor(m.elementColor);

        tft->setCursor(114, 215);
        tft->print(m.shortType);

        tft->setTextFont(1);
        tft->setTextColor(TFT_WHITE);

        tft->setCursor(4, 215);
        tft->print("H:");
        tft->setCursor(20, 215);
        tft->print(m.hp);

        tft->setCursor(70, 215);
        tft->print("S:");
        tft->setCursor(86, 215);
        tft->print(m.speed);

        tft->setCursor(4, 228);
        tft->print("A:");
        tft->setCursor(20, 228);
        tft->print(m.attack);

        tft->setCursor(70, 228);
        tft->print("D:");
        tft->setCursor(86, 228);
        tft->print(m.defence);
    }
}; 