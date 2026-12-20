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
    void* owner;
    uint16_t radius = 16;
    uint8_t collisionLayer = 1;
    uint8_t collisionMask = 1;
};