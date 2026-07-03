#pragma once

#include "core_systems/asset_manager.h"
#include "game_objects/character.h"
#include "game_systems/camera.h"

class UI
{
public:
    UI();
    ~UI() = default;
    void Draw(const Character* player, const Camera2D* camera);
    //void Update(const Character* player);
private:
    Texture* texture;
};