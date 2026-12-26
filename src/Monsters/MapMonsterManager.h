#pragma once
#include <Arduino.h>
#include "Monster.h"
#include "BlueSlimeMonster.h"
#include "GhostMonster.h"
#include "squirtleMonster.h"
#include "wartortleMonster.h"
#include "charmanderMonster.h"
#include "charmeleonMonster.h"
#include "dratiniMonster.h"
#include "dragonairMonster.h"

class MapMonsterManager
{
private:
    static inline Monster* mapMonsters[] = {
        &BlueSlime,
        &Ghost,
        &squirtle,
        &wartortle,
        &charmander,
        &charmeleon,
        &dratini,
        &dragonair
    };
    static const int MAP_MONSTER_COUNT = sizeof(mapMonsters) / sizeof(mapMonsters[0]);

public:
    static Monster getRandomScaledMapMonster(int stage)
    {
        Monster* baseMonster = &BlueSlime;
        if (MAP_MONSTER_COUNT > 0) {
            int randomIndex = random(0, MAP_MONSTER_COUNT);
            baseMonster = mapMonsters[randomIndex];
        }

        Monster enemy = *baseMonster;
        float stageMultiplier = 1.0f + (stage - 1) * 0.15f;

        enemy.maxHp = (int)(baseMonster->maxHp * stageMultiplier);
        enemy.hp = enemy.maxHp;
        enemy.attack = (int)(baseMonster->attack * stageMultiplier);
        enemy.defence = (int)(baseMonster->defence * stageMultiplier);
        enemy.speed = (int)(baseMonster->speed * stageMultiplier);

        return enemy;
    }
};
