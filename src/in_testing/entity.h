#pragma once

#include <stdint.h>

constexpr uint8_t WORLD_LAYER = 1 << 1;
constexpr uint8_t PLAYER_LAYER = 1 << 2;
constexpr uint8_t ENEMY_LAYER = 1 << 3;

class Entity
{
public:
    Entity() = default;
    virtual ~Entity() = default;
    virtual void Update() = 0;
    virtual void Draw(int layer) = 0;
public:
    uint8_t collisionLayer = 1;
    uint8_t collisionMask = 1;
};

class Character : public Entity
{
public:
    Character() = default;
    virtual ~Character() = default;
    // virtual move
    // virtual attack
    // virtual takeDmg
};
