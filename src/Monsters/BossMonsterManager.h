#pragma once
#include <Arduino.h>
#include "Monster.h"
#include "KingBlueSlimeMonster.h"
#include "GhostMonster.h"
#include "GreyMonMonster.h"
#include "MetalMonMonster.h"
#include "blastoiseMonster.h"
#include "charizardMonster.h"
#include "dragoniteMonster.h"
#include "articunoMonster.h"
#include "moltresMonster.h"
#include "zapdosMonster.h"
#include "mewtwoMonster.h"
#include "taijiMonster.h"

class BossMonsterManager
{
private:
    static inline Monster* bossList[] = {
        &KingBlueSlime,
        &Ghost,
        &GreyMon,
        &MetalMon,
        &blastoise,
        &charizard,
        &dragonite,
        &articuno,
        &moltres,
        &zapdos,
        &mewtwo,
        &taiji
    };
    static const int BOSS_COUNT = sizeof(bossList) / sizeof(bossList[0]);

public:
    static Monster getRandomScaledBoss(int stage)
    {
        Monster* baseBoss = &KingBlueSlime;
        if (BOSS_COUNT > 0) {
            int randomIndex = random(0, BOSS_COUNT);
            baseBoss = bossList[randomIndex];
        }

        Monster boss = *baseBoss;
        float stageMultiplier = 1.0f + (stage - 1) * 0.2f;

        boss.maxHp = (int)(baseBoss->maxHp * stageMultiplier);
        boss.hp = boss.maxHp;
        boss.attack = (int)(baseBoss->attack * stageMultiplier);
        boss.defence = (int)(baseBoss->defence * stageMultiplier);
        boss.speed = (int)(baseBoss->speed * stageMultiplier);

        return boss;
    }
};
