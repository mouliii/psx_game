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
    void Update();
    void Draw(int layer);
public:
    Texture* texture;
    psyqo::Vec2 dir{0,0};
    psyqo::Vec2 pos;
    psyqo::FixedPoint<> speed;
};