#pragma once

#include "psyqo/vector.hh"

class Collider
{
    Collider() = default;
    ~Collider() = default;
    bool CircleToCircle(psyqo::Vec2 pos_a, int16_t radius_a, psyqo::Vec2 pos_b, int16_t radius_b);
};