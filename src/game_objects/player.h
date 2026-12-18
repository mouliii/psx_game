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
#include "game_objects/projectile.h"

class Player
{
public:
    Player();
    ~Player();
    void Initialize(Texture* tex, const Transform& xform, const Animation& anim, const Stats& stats);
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
    Stats stats;
    Transform transform;
    Collider collider;
private:
    psyqo::Vec2 aimDir;
    bool shooting = false;
    TexturedQuad reticle;
    int8_t lastFacing = 0;
    Animation anim;
    Projectile projectile;
};