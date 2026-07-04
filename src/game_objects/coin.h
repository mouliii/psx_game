#pragma once

#include "psyqo/vector.hh"
#include "core_systems/graphics.h"
#include "game_systems/animation.h"

class Coin
{
public:
    Coin() = default;
    ~Coin() = default;
    void Initialize(psyqo::Vec2 pos);
    void Update();
    void Draw(int layer);
public:
    Texture* tex;
    psyqo::Vec2 pos;
    Animation anim;
};