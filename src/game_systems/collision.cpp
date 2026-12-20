#include "collision.h"

bool CollisionCheck::CircleToCircle(psyqo::Vec2 pos_a, int16_t radius_a, psyqo::Vec2 pos_b, int16_t radius_b)
{
    const psyqo::Vec2 deltaPos = pos_a - pos_b;
    const psyqo::Vec2 deltaPosSq{deltaPos.x * deltaPos.x, deltaPos.y * deltaPos.y};
    const uint16_t radiusSq = (radius_a + radius_b) * (radius_a + radius_b);
    if ((deltaPosSq.x.integer() + deltaPosSq.y.integer()) < radiusSq)
    {
        return true;
    }
    
    return false;
}