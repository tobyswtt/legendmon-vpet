#pragma once
#include "Monster.h"
#include "BlueSlimeSprites.h"

static Monster BlueSlime = {
    0,                  // id
    "Blue Slime",       // name
    10,                // hp
    10,                // maxHp
    10,                 // attack
    10,                 // defence
    10,                  // speed
    0,                  // study
    TFT_BLUE,           // elementColor
    "W",                // shortType
    0, 0, 0, 0,     
    &BlueSlimeSprites
};
