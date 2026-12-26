#pragma once
#include "Monster.h"
#include "KingBlueSlimeSprites.h"

static Monster KingBlueSlime = {
    100,                  // id
    "King Blue Slime",       // name
    999,                // hp
    999,                // maxHp
    150,                 // attack
    100,                 // defence
    80,                  // speed
    0,                  // study
    TFT_BLUE,           // elementColor
    "W",                // shortType
    0, 0, 0, 0,     
    &KingBlueSlimeSprites
};
