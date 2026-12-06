#pragma once
#include "common/syscalls/syscalls.h"
#include "psyqo/application.hh"
#include "psyqo/gpu.hh"
#include "psyqo/scene.hh"
#include "psyqo/primitives.hh"
#include "psyqo/fragments.hh"
#include "core_systems/trig.h"

#include "core_systems/graphics.h"
#include "core_systems/asset_manager.h"
#include "core_systems/gamepad.h"
#include "game_systems/camera.h"
#include "game_systems/tilemap.h"
#include "in_testing/player2.h"
#include "in_testing/signal.h"

class TestScene: public psyqo::Scene
{
public:
    void start(Scene::StartReason reason) override;
    void frame() override;
    void teardown(Scene::TearDownReason reason) override;
    void Update();
    void Draw();
    void CB_TEST(int a);
private:
    Camera2D camera = Camera2D({Camera2D::CAMERA_OFFSET.x,Camera2D::CAMERA_OFFSET.y});
    Player2 player;
    Tilemap tilemap;
    Signal<int>* testiSignal;
};