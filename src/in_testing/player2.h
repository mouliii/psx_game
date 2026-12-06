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

class Player2 : public Entity
{
public:
    Player2();
    ~Player2();
    virtual void Update() override;
    virtual void Draw(int layer) override;
private: 
    void UpdateInput();
    void UpdatePhysics();
    void UpdateAnimation();
    void HandleAnalogPad();
public:
    bool shooting = false;
    uint16_t money = 0;
    psyqo::Color color{128,128,128};
    Texture* texture;
    Stats2 stats;
    psyqo::Vec2 pos;
private:
    psyqo::Vec2 dir{0,0};
    psyqo::Vec2 aimDir;
    TexturedQuad reticle;
    Animation anim;
    int8_t lastFacing = 0;
    psyqo::Vertex size{16,16};
};