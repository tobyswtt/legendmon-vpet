#pragma once
#include <Arduino.h>
#include "Monster.h"
#include "BlueSlimeMonster.h"
#include "greenMonster.h"
#include "GhostMonster.h"
#include "legendmonMonster.h"

class PlayableMonsterManager
{
private:
    static inline Monster* playableMonsters[] = {
        &BlueSlime,
        &green,
        &Ghost,
        &legendmon
    };
    static const int PLAYABLE_COUNT = sizeof(playableMonsters) / sizeof(playableMonsters[0]);

public:
    static int getCount()
    {
        return PLAYABLE_COUNT;
    }

    static Monster& getMonster(int index)
    {
        if(index < 0 || index >= PLAYABLE_COUNT)
        {
            return *&BlueSlime;
        }

        return *playableMonsters[index];
    }
};
