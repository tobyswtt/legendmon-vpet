#pragma once
#include <TFT_eSPI.h>
#include "../Monsters/Monster.h"

class BattleRecordScreen
{
private:
    TFT_eSPI* tft;

public:
    BattleRecordScreen(TFT_eSPI* display)
    {
        tft = display;
    }

    void begin(const Monster& monster)
    {
        tft->fillScreen(TFT_BLACK);

        // --- Header (18px) ---
        tft->fillRect(0, 0, 135, 18, TFT_DARKGREY);
        tft->setTextFont(1);
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(6, 5);
        tft->print("== BATTLE RECORD ==");

        // --- Battle statistics area ---

        int totalBattles = monster.battlesWon + monster.battlesLost;
        int winRate = totalBattles > 0 ? (monster.battlesWon * 100 / totalBattles) : 0;

        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(10, 28);
        tft->print("Monster: ");
        tft->setTextColor(TFT_GREEN);
        tft->print(monster.name);

        tft->setTextColor(TFT_WHITE);
        tft->setCursor(10, 48);
        tft->print("Total Fights: ");
        tft->print(totalBattles);

        tft->setCursor(10, 66);
        tft->print("Wins: ");
        tft->setTextColor(TFT_GREEN);
        tft->print(monster.battlesWon);
        tft->setTextColor(TFT_WHITE);

        tft->setCursor(10, 84);
        tft->print("Losses: ");
        tft->setTextColor(TFT_RED);
        tft->print(monster.battlesLost);
        tft->setTextColor(TFT_WHITE);

        tft->setCursor(10, 102);
        tft->print("Win Rate: ");
        tft->print(winRate);
        tft->print("%");

        tft->setCursor(10, 126);
        tft->print("Max Dmg: ");
        tft->setTextColor(TFT_ORANGE);
        tft->print(monster.maxDamageDealt);
        tft->setTextColor(TFT_WHITE);

        // Display highest boss stage completed
        tft->setCursor(10, 146);
        tft->print("Max Boss Lv: ");
        tft->setTextColor(monster.maxBossStage > 0 ? TFT_GREEN : TFT_DARKGREY);
        tft->print(monster.maxBossStage);
        tft->setTextColor(TFT_WHITE);

        /// --- Footer (32px) ---
        tft->fillRect(0, 208, 135, 32, TFT_DARKGREY);
        tft->setTextFont(1);
        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(4, 212);
        tft->print("SEL:Res Lv1"); // Reset progression to level 1
        tft->setCursor(4, 224);
        tft->print("EXIT:Back");   // Return to main menu
    }

    void update() {}
};