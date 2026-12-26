#pragma once

#include <TFT_eSPI.h>
#include "../Monsters/PlayableMonsterManager.h"
#include "../Assets/SpriteRenderer.h"
#include "../Config/GameConfig.h"

class TrainingScreen
{
private:
    TFT_eSPI* tft;
    int currentMonsterIndex;
    int statType; // 0: HP, 1: SPD, 2: ATK, 3: DEF
    int hitCount = 0;
    bool isHitting = false;
    unsigned long hitAnimTimer = 0;
    
    bool frameToggle = false;
    unsigned long lastFrame = 0;

    String rewardMessage = ""; // Reward message displayed after training

    const char* getStatName() {
        switch(statType) {
            case 0: return "HP";
            case 1: return "SPD";
            case 2: return "ATK";
            case 3: return "DEF";
            default: return "VAL";
        }
    }

public:
    TrainingScreen(TFT_eSPI* display)
    {
        tft = display;
    }

    void begin(int monsterIndex, int type)
    {
        currentMonsterIndex = monsterIndex;
        statType = type;
        hitCount = 0;
        isHitting = false;
        frameToggle = false;
        lastFrame = millis();
        rewardMessage = "";
        
        tft->fillScreen(TFT_BLACK);
        drawUI();
    }

    void triggerHit(int weight = 1)
    {
        hitCount += weight; 
        isHitting = true;
        hitAnimTimer = millis();
        drawScene();
    }

    void applyTrainingRewards()
    {
        Monster& m = PlayableMonsterManager::getMonster(currentMonsterIndex);

        if (hitCount <= 0)
        {
            rewardMessage = "No hits!";
            return;
        }

        float studyMultiplier = 1.0f + (m.study * STUDY_MULTIPLIER_PER_LEVEL);
        int gainedValue = (int)((hitCount * studyMultiplier) / TRAINING_HITS_PER_POINT);

        if (gainedValue <= 0)
        {
            rewardMessage = "Too weak!";
            return;
        }

        switch(statType) {
            case 0: 
                m.hp += gainedValue; 
                m.maxHp += gainedValue; 
                if(m.hp > MAX_STAT_VALUE) m.hp = MAX_STAT_VALUE; 
                if(m.maxHp > MAX_STAT_VALUE) m.maxHp = MAX_STAT_VALUE; 
                break;
            case 1: m.speed += gainedValue; if(m.speed > MAX_STAT_VALUE) m.speed = MAX_STAT_VALUE; break;
            case 2: m.attack += gainedValue; if(m.attack > MAX_STAT_VALUE) m.attack = MAX_STAT_VALUE; break;
            case 3: m.defence += gainedValue; if(m.defence > MAX_STAT_VALUE) m.defence = MAX_STAT_VALUE; break;
        }

        rewardMessage = "+" + String(gainedValue) + " " + getStatName();
    }

    String getRewardMessage() {
        return rewardMessage;
    }

    void showRewardScreen() {
        tft->fillScreen(TFT_BLACK);
        tft->setTextFont(2);
        tft->setTextColor(TFT_GREEN);
        tft->setCursor(10, 80);
        tft->print("Reward Gained:");
        tft->setCursor(10, 110);
        tft->setTextColor(TFT_YELLOW);
        tft->print(rewardMessage);
    }

    void update()
    {
        unsigned long currentMillis = millis();

        if (currentMillis - lastFrame > IDLE_ANIMATION_MS) {
            frameToggle = !frameToggle;
            lastFrame = currentMillis;
            drawScene();
        }

        if (isHitting && (currentMillis - hitAnimTimer > HIT_ANIMATION_MS)) {
            isHitting = false;
            drawScene();
        }
    }

    void drawUI()
    {
        tft->fillRect(0, 0, 135, 24, TFT_MAROON);
        tft->setTextFont(2);
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(16, 4);
        tft->print("TRAIN: ");
        tft->print(getStatName());

        tft->fillRect(0, 200, 135, 40, TFT_DARKGREY);
        tft->setTextFont(1);
        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(6, 204);
        tft->print("HIT: Shake/Btn");
        
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(6, 220);
        tft->print("EXIT: Save & Back");

        tft->fillRect(0, 24, 135, 176, TFT_BLACK);
        drawScene();
    }

    void drawScene()
    {
        Monster& m = PlayableMonsterManager::getMonster(currentMonsterIndex);
        if (m.sprites == nullptr) return;

        tft->fillRect(15, 32, 100, 36, TFT_BLACK);
        
        tft->setTextFont(2);
        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(15, 32);
        tft->print("Hits: ");
        tft->print(hitCount);

        tft->setTextColor(TFT_CYAN);
        tft->setCursor(15, 54);
        tft->print("Study: ");
        tft->print(m.study);

        int petX = isHitting ? 30 : 18;
        int petY = 95; 
        int bagX = isHitting ? 105 : 95;
        int bagY = 105;

        tft->fillRect(15, 90, 100, 100, TFT_BLACK); 
        tft->fillRect(90, 70, 35, 80, TFT_BLACK);     

        const uint16_t* currentFrame = m.sprites->idle[0];
        if (frameToggle && m.sprites->idle[1] != nullptr)
        {
            currentFrame = m.sprites->idle[1];
        }

        drawRgbSprite(
            tft,
            petX,
            petY,
            currentFrame,
            m.sprites->width,
            m.sprites->height,
            2
        );

        tft->drawLine(bagX + 8, 75, bagX + 8, bagY, TFT_WHITE);
        tft->fillRect(bagX, bagY, 16, 45, TFT_RED);
        tft->fillRect(bagX, bagY + 20, 16, 5, TFT_DARKGREY);
    }
};