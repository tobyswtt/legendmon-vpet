#pragma once

#include <stdint.h>

struct SpriteSet
{
    const uint16_t* idle[2];

    uint16_t width;
    uint16_t height;
};