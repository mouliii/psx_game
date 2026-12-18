#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/advancedpad.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

#include "core_systems/asset_manager.h"
#include "core_systems/graphics.h"
#include "game_systems/animation.h"

#include "stats.h"
#include "projectile2.h"

class Player2
{
public:
    Player2();
    ~Player2();
    void Update();
    void Draw(int layer);
    //void SetupProjectile(Projectile2 projectile);
    //void Attack(????& character);
    void ShootProjectile();
    void TakeDamage(int16_t amount);
private: 
    void UpdateInput();
    void UpdatePhysics();
    void UpdateAnimation();
    void HandleAnalogPad();
public:
    uint16_t money = 0;
    psyqo::Color color{128,128,128};
    Texture* texture;
    Stats2 stats;
    psyqo::Vec2 pos;
    uint8_t collisionLayer = 1;
    uint8_t collisionMask = 1;
private:
    psyqo::Vec2 dir{0,0};
    psyqo::Vec2 aimDir;
    bool shooting = false;
    TexturedQuad reticle;
    Projectile2 projectile;
    Animation anim;
    int8_t lastFacing = 0;
    psyqo::Vertex size{16,16};
};