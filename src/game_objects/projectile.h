#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/advancedpad.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

#include "core_systems/asset_manager.h"
#include "core_systems/graphics.h"
#include "game_systems/animation.h"
#include "game_systems/entity_components.h"


class Projectile
{
public:
    Projectile() = default;
    ~Projectile() = default;
    void Initialize(const Transform& transform, const psyqo::FixedPoint<> speed,const uint16_t damage, const Animation& anim);
    void Update();
    void Draw(int layer);
public:
    Texture* texture;
    Animation animation;
    Transform transform;
    Collider collider;
    psyqo::FixedPoint<> speed;
    bool alive = true;
    uint16_t maxDistance;
    uint16_t damage;
};