#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/advancedpad.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

struct Transform
{
    psyqo::Vec2 pos;
    psyqo::Vec2 dir{0,0};
    psyqo::Vertex size{16,16};
};

struct Stats
{
    int16_t health = 100;
    int16_t maxHealth = health;
    int16_t damage = 20;
    psyqo::FixedPoint<> speed = 2.0;
    int16_t cooldownReduction = 0;
    uint16_t attackCooldown = 60;
    uint16_t currentAttackCd = 0;
};

struct Collider
{
    static bool CircleToCircle(psyqo::Vec2 pos_a, int16_t radius_a, psyqo::Vec2 pos_b, int16_t radius_b)
    {
        const psyqo::Vec2 deltaPos = pos_a - pos_b;
        const psyqo::Vec2 deltaPosSq{deltaPos.x * deltaPos.x, deltaPos.y * deltaPos.y};
        const uint16_t radiusSq = (radius_a + radius_b) * (radius_a + radius_b);
        return (deltaPosSq.x.integer() + deltaPosSq.y.integer()) < radiusSq;
    }
    uint8_t collisionLayer = 1;
    uint8_t collisionMask = 1;
};