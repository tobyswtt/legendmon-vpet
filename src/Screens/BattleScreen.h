#pragma once
#include <TFT_eSPI.h>
#include "../Monsters/Monster.h"
#include "../Assets/SpriteRenderer.h"
#include "../Config/GameConfig.h"

enum BattleMode {
    MODE_NORMAL_BATTLE = 0,
    MODE_BOSS_CHALLENGE = 1
};

class BattleScreen
{
private:
    TFT_eSPI* tft;
    BattleMode currentMode;
    Monster currentEnemy; 
    bool battleEnded = false;
    int currentStage = 1; // Current battle stage / boss level
    
    int initialPlayerHp = 0;   
    int initialPlayerMaxHp = 0;

    bool frameToggle = false;
    unsigned long lastFrame = 0;
    bool isHitting = false;
    unsigned long hitAnimTimer = 0;

public:
    BattleScreen(TFT_eSPI* display)
    {
        tft = display;
        currentMode = MODE_NORMAL_BATTLE;
    }

 
    void begin(Monster& player, const Monster& enemy, BattleMode mode, int stage = 1)
    {
        currentMode = mode;
        currentEnemy = enemy; 
        currentStage = stage; 
        battleEnded = false;
        isHitting = false;
        frameToggle = false;
        lastFrame = millis();
        
        initialPlayerHp = player.hp;
        initialPlayerMaxHp = player.maxHp;

        if (player.hp > player.maxHp) {
            player.maxHp = player.hp;
        }

        cachedPlayerRef = player;
        
        tft->fillScreen(TFT_BLACK);
        
        if (currentMode == MODE_BOSS_CHALLENGE)
        {
            tft->drawRect(0, 0, 135, 240, TFT_RED);
            tft->drawRect(1, 1, 133, 238, TFT_MAROON);
        }

        drawUI();
        drawScene();
    }

    // Get current battle mode
    BattleMode getBattleMode() const { 
        return currentMode; 
    }

    void redrawMonsters()
    {
        Monster& pRef = getActivePlayerMonster();

        int enemyX = isHitting ? 16 : 10;
        int enemyY = 55;

        int playerX = isHitting ? 78 : 85;
        int playerY = 82;

        renderMonsterSprite(currentEnemy, enemyX, enemyY);
        renderMonsterSprite(pRef, playerX, playerY);
    }

    void restorePlayerHp(Monster& player)
    {
        player.hp = initialPlayerHp;
        player.maxHp = initialPlayerMaxHp;
    }

    void update()
    {
        unsigned long currentMillis = millis();

        if (currentMillis - lastFrame >= IDLE_ANIMATION_MS)
        {
            frameToggle = !frameToggle;
            lastFrame = currentMillis;

            redrawMonsters();
        }

        if (isHitting && (currentMillis - hitAnimTimer >= HIT_ANIMATION_MS))
        {
            isHitting = false;

            redrawMonsters();
        }
    }

    void triggerAttackAction()
    {
        isHitting = true;
        hitAnimTimer = millis();

        redrawMonsters();
    }

    void drawUI()
    {
        uint16_t headerColor = (currentMode == MODE_BOSS_CHALLENGE) ? TFT_MAROON : TFT_DARKGREY;
        tft->fillRect(0, 0, 135, 18, headerColor);
        tft->setTextFont(1);
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(6, 5);
        
        // Display dynamic boss level in title bar
        if (currentMode == MODE_BOSS_CHALLENGE) {
            String title = "== BOSS Lv." + String(currentStage) + " ==";
            tft->print(title);
        } else {
            tft->print("== WILD BATTLE ==");
        }

        tft->fillRect(0, 208, 135, 32, TFT_DARKGREY);
        tft->setTextFont(1);
        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(6, 212);
        
 if (battleEnded && cachedPlayerRef.hp > 0)
{
    if (currentMode == MODE_BOSS_CHALLENGE)
    {
        tft->print("OK:Next Lv EXIT:Back");
    }
    else
    {
        tft->print("OK:Next Mob EXIT:Back");
    }
}
else
{
    tft->print(
        battleEnded
            ? "EXIT: Back"
            : "OK: Attack  EXIT: Run"
    );
}
        
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(6, 224);
        if (battleEnded) {
            tft->print(cachedPlayerRef.hp > 0 ? "Victory!" : "Defeated...");
        } else {
            tft->print("Study Bonus Active");
        }
    }

    void drawScene()
    {
        tft->fillRect(0, 18, 135, 190, TFT_BLACK);

        // Enemy (upper left)
        tft->setTextFont(1);
        tft->setTextColor(currentMode == MODE_BOSS_CHALLENGE ? TFT_RED : TFT_ORANGE);
        tft->setCursor(6, 22);
        tft->print(currentEnemy.name);

        tft->setTextColor(TFT_WHITE);
        tft->setCursor(6, 32);
        tft->print("HP:");
        tft->print(currentEnemy.hp);
        tft->print("/");
        tft->print(currentEnemy.maxHp);

        int enemyHpWidth = (currentEnemy.maxHp > 0) ? (60 * currentEnemy.hp / currentEnemy.maxHp) : 0;
        if (enemyHpWidth < 0) enemyHpWidth = 0;
        tft->drawRect(6, 42, 62, 5, TFT_WHITE);
        tft->fillRect(7, 43, 60, 3, TFT_BLACK);
        tft->fillRect(7, 43, enemyHpWidth, 3, currentMode == MODE_BOSS_CHALLENGE ? TFT_RED : TFT_GREEN);

        int enemyX = isHitting ? 16 : 10;
        int enemyY = 55;
        renderMonsterSprite(currentEnemy, enemyX, enemyY);

        // Player (lower right)
        Monster& pRef = getActivePlayerMonster();
        
        int playerX = isHitting ? 78 : 85;
        int playerY = 82; 
        renderMonsterSprite(pRef, playerX, playerY);

        tft->setTextFont(1);
        tft->setTextColor(TFT_GREEN);
        tft->setCursor(70, 135);
        tft->print(playerDisplayName());

        tft->setTextColor(TFT_WHITE);
        tft->setCursor(70, 147);
        tft->print("HP:");
        tft->print(pRef.hp);
        tft->print("/");
        tft->print(pRef.maxHp);

        int playerHpWidth = (pRef.maxHp > 0) ? (60 * pRef.hp / pRef.maxHp) : 0;
        if (playerHpWidth < 0) playerHpWidth = 0;
        tft->drawRect(67, 157, 62, 5, TFT_WHITE);
        tft->fillRect(68, 158, 60, 3, TFT_BLACK);
        tft->fillRect(68, 158, playerHpWidth, 3, TFT_GREEN);

        // Status panel
        tft->drawRect(10, 172, 115, 28, TFT_BLUE);
        tft->setTextColor(TFT_YELLOW);
        tft->setCursor(14, 177);
        tft->print(battleEnded ? "Over" : "Status:");
        
        tft->setTextColor(TFT_WHITE);
        tft->setCursor(55, 177);
        tft->print(battleEnded ? "Press Key" : "Ready");
    }

    void renderMonsterSprite(const Monster& m, int x, int y)
    {
        if (m.sprites == nullptr)
        {
            return;
        }

        const uint16_t* currentFrame = m.sprites->idle[0];

        if (frameToggle &&
            m.sprites->idle[1] != nullptr)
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
            1
        );
    }

    Monster cachedPlayerRef;
    Monster& getActivePlayerMonster() { return cachedPlayerRef; }
    String playerDisplayName() { return cachedPlayerRef.name; }

    void executeTurn(Monster& player)
    {
        cachedPlayerRef = player;
        if (battleEnded) return;

        triggerAttackAction();

        int playerDmg = player.attack - (currentEnemy.defence / DEFENCE_DIVISOR);
        if (playerDmg < MIN_PLAYER_DAMAGE) playerDmg = MIN_PLAYER_DAMAGE;
        playerDmg += player.study * STUDY_BATTLE_DAMAGE_BONUS; 
        currentEnemy.hp -= playerDmg;
        if (currentEnemy.hp < 0) currentEnemy.hp = 0;

        if (playerDmg > player.maxDamageDealt) {
            player.maxDamageDealt = playerDmg;
        }

        if (currentEnemy.hp == 0) {
            battleEnded = true;
            player.battlesWon++; 
            if (currentMode == MODE_BOSS_CHALLENGE) {
                if (currentStage > player.maxBossStage) {
                    player.maxBossStage = currentStage; 
                }
            }
            cachedPlayerRef = player;
            return;
        }

        int enemyDmg = currentEnemy.attack - (player.defence / DEFENCE_DIVISOR);
        if (enemyDmg < MIN_ENEMY_DAMAGE) enemyDmg = MIN_ENEMY_DAMAGE;
        
        if (currentMode == MODE_BOSS_CHALLENGE) {
            enemyDmg = (int)(enemyDmg * BOSS_DAMAGE_MULTIPLIER);
        }
        
        player.hp -= enemyDmg;
        if (player.hp < 0) player.hp = 0;

        if (player.hp == 0) {
            battleEnded = true;
            player.battlesLost++; 
            cachedPlayerRef = player;
            return;
        }
    }

    bool isBattleEnded() const { return battleEnded; }
};