#pragma once
#include <Arduino.h>
#include "../Monsters/Monster.h"

class BattleManager
{
private:
    Monster currentEnemy;
    bool isBossBattle;
    bool battleEnded;

public:
    BattleManager()
    {
        isBossBattle = false;
        battleEnded = true;
    }

    // Initialize a new battle
    void beginBattle(const Monster& enemy, bool bossMode)
    {
        currentEnemy = enemy;
        isBossBattle = bossMode;
        battleEnded = false;
    }

    // Execute one combat turn (player attack and enemy counterattack)
    void executeTurn(Monster& player)
    {
        if (battleEnded) return;

        // 1. Player attacks enemy
        int playerDmg = player.attack - (currentEnemy.defence / 2);
        if (playerDmg < 2) playerDmg = 2;
        playerDmg += player.study; 
        currentEnemy.hp -= playerDmg;
        if (currentEnemy.hp < 0) currentEnemy.hp = 0;

        // Record highest damage dealt

        if (playerDmg > player.maxDamageDealt) {
            player.maxDamageDealt = playerDmg;
        }

        // Check if the enemy has been defeated
        if (currentEnemy.hp == 0) {
            battleEnded = true;
            player.battlesWon++; 
            // Boss completion tracking is handled elsewhere

            // Highest boss stage progression is managed by BattleScreen and NavigationManager
            return;
        }

        // 2. Enemy counterattacks
        int enemyDmg = currentEnemy.attack - (player.defence / 2);
        if (enemyDmg < 1) enemyDmg = 1;
        
        // Apply boss battle damage bonus
        if (isBossBattle) {
            enemyDmg = (int)(enemyDmg * 1.3f);
        }
        
        player.hp -= enemyDmg;
        if (player.hp < 0) player.hp = 0;

        // Check if the player has been defeated
        if (player.hp == 0) {
            battleEnded = true;
            player.battlesLost++; 
            return;
        }
    }

    // Reserved for future skill-based attacks
    void executeSkill(Monster& player, int skillType)
    {
        if (battleEnded) return;
        executeTurn(player);
    }

    bool isBattleEnded() const { return battleEnded; }
    const Monster& getEnemy() const { return currentEnemy; }
};