#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "../Monsters/SpriteSet.h"

struct Monster {
    int id;
    String name;
    int hp;
    int maxHp;
    int attack;
    int defence;
    int speed;
    int study;
    uint16_t elementColor;
    String shortType;

    
    int battlesWon = 0;
    int battlesLost = 0;
    int maxDamageDealt = 0;
    int maxBossStage = 0;

    // Sprite collection
    const SpriteSet* sprites;
};