#pragma once
#include "Monster.h"
#include "greenSprites.h"

static Monster green = {
    1,                  // id
    "green",       // name
    11,                // hp
    11,                // maxHp
    11,                 // attack
    11,                 // defence
    11,                  // speed
    0,                  // study
    TFT_GREEN,           // elementColor
    "G",                // shortType
    0, 0, 0, 0,     
    &greenSprites
};
