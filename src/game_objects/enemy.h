#pragma once

#include "EASTL/memory.h"
#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/fragments.hh"
#include "psyqo/ordering-table.hh"
#include "psyqo/bump-allocator.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

#include "core_systems/asset_manager.h"
#include "core_systems/graphics.h"
#include "game_systems/animation.h"
#include "game_objects/player.h"


class Enemy
{
public:
    Enemy() = default;
    ~Enemy();
    void Initialize(Texture* tex, const Transform& xform, const Animation& anim, const Stats& stats);
    void Update(Player* player);
    void Draw(int layer);
    // TODO: projectile
    void Attack(Player* character);
    void TakeDamage(int16_t amount);
public:
    bool alive = true;
private:
    Texture* texture;
    Transform transform;
    int16_t attackRange = 16;
    Stats stats;
    Collider collider;
    uint16_t attackCooldown = 60;
    uint16_t currentCooldown = 0;
    Animation anim;
    int8_t lastFacing = 0;
    psyqo::Color color{128,128,128};
};