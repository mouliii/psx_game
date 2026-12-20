#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/soft-math.hh"

#include "core_systems/graphics.h"
#include "core_systems/gamepad.h"
#include "core_systems/signal.h"
#include "core_systems/asset_manager.h"
#include "game_systems/animation.h"
#include "game_systems/entity_components.h"
#include "game_objects/projectile.h"

class Player
{
public:
    Player();
    ~Player();
    void Initialize();
    void Update();
    void Draw(int layer);
    void Attack();
    void TakeDamage(int16_t amount);
private: 
    void UpdateInput();
    void UpdatePhysics();
    void UpdateAnimation();
    void HandleAnalogPad();
public:
    uint16_t money = 0;
    bool alive = true;
    psyqo::Color color{128,128,128};
    Texture* playerTexture;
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
    Signal<Projectile>* spawnProjectile;
};