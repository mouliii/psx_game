#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/advancedpad.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

#include "core_systems/asset_manager.h"
#include "core_systems/graphics.h"
#include "game_systems/animation.h"

#include "kinematicbody.h"
#include "stats.h"

class Player2
{
public:
    Player2();
    ~Player2();
    void Update();
    void Draw(int layer);
private: 
    void UpdateInput();
    void UpdateAnimation();
    void HandleAnalogPad();
public:
    uint16_t money = 0;
    bool shooting = false;
    psyqo::Color color{128,128,128};
    // Components
    Texture* texture;
    KinematicBody body;
    Stats2 stats;
private:
    psyqo::Vec2 aimDir;
    TexturedQuad reticle;
    Animation anim;
    int8_t lastFacing = 0;
};