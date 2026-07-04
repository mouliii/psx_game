#pragma once

#include "psyqo/vector.hh"
#include "game_systems/animation.h"
#include "core_systems/graphics.h"

class Chest
{
public:
    Chest() = default;
    ~Chest() = default;
    void Initilize(psyqo::Vec2 pos);
    void Update();
    void Draw(int layer);
    void Open();
public:
    psyqo::Vec2 pos;
    Texture* tex;
    Animation base;
    Animation open;
    Animation* curAnim;
    uint16_t animDelay = 90;
    uint16_t curDelay = 0;
};