#pragma once
#include "Monster.h"
#include "legendmonSprites.h"

static Monster legendmon = {
    6,                  // id
    "legendmon",       // name
    11,                // hp
    11,                // maxHp
    11,                 // attack
    9,                 // defence
    9,                  // speed
    1,                  // study
    TFT_WHITE,           // elementColor
    "N",                // shortType
    0, 0, 0, 0,     
    &legendmonSprites
};
