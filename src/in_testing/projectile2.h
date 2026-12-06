#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/advancedpad.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

#include "core_systems/asset_manager.h"
#include "core_systems/graphics.h"
#include "game_systems/animation.h"

#include "entity.h"
#include "stats.h"

class Projectile2 : public Entity
{
public:
    Projectile2();
    ~Projectile2();
    virtual void Update() override;
    virtual void Draw(int layer) override;
public:
    Texture* texture;
    psyqo::Vec2 dir{0,0};
    psyqo::Vec2 pos;
    psyqo::FixedPoint<> speed;
};