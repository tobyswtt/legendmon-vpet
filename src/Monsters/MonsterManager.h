#pragma once
#include <Arduino.h>
#include "Monster.h"

#include "KingBlueSlimeMonster.h"
#include "BlueSlimeMonster.h"
#include "greenMonster.h"
#include "squirtleNMonster.h"
#include "GhostMonster.h"
#include "GreyMonMonster.h"
#include "MetalMonMonster.h"
#include "legendmonMonster.h"
#include "squirtleMonster.h"
#include "wartortleMonster.h"
#include "blastoiseMonster.h"
#include "charmanderMonster.h"
#include "charmeleonMonster.h"
#include "charizardMonster.h"
#include "dratiniMonster.h"
#include "dragonairMonster.h"
#include "dragoniteMonster.h"
#include "articunoMonster.h"
#include "moltresMonster.h"
#include "zapdosMonster.h"
#include "mewtwoMonster.h"
#include "taijiMonster.h"

static Monster* allMonsters[] = {
    &KingBlueSlime,
    &BlueSlime,
    &green,
    &squirtleN,
    &Ghost,
    &GreyMon,
    &MetalMon,
    &legendmon,
    &squirtle,
    &wartortle,
    &blastoise,
    &charmander,
    &charmeleon,
    &charizard,
    &dratini,
    &dragonair,
    &dragonite,
    &articuno,
    &moltres,
    &zapdos,
    &mewtwo,
    &taiji
};

inline int getMonsterCount() {
    return sizeof(allMonsters) / sizeof(allMonsters[0]);
}

inline Monster& getMonster(int index) {
    if (index < 0 || index >= getMonsterCount()) {
        return *allMonsters[0];
    }
    return *allMonsters[index];
}
