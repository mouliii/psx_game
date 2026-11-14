#pragma once

#include "psyqo/soft-math.hh"

struct Stats2
{
    int16_t health;
    int16_t maxHealth = health;
    int16_t damage;
    psyqo::FixedPoint<> speed;
    int16_t cooldownReduction = 0;
};