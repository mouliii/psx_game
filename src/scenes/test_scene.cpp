#include "test_scene.h"

void TestScene::start(Scene::StartReason reason)
{
    Graphics::Instance().SetActiveCamera(&camera);
    //Graphics::Instance().SetActiveFont(AssetManager::Instance().GetTexture("FONT.TIM;1", gpu()));
    //Gamepad::Instance().GetGamepad().setOnEvent([this](const psyqo::AdvancedPad::Event& event){InputEvents(event);});
    player = new Player2();
    tilemap = new Tilemap(AssetManager::Instance().GetTexture("TILEMAP.TIM;1", gpu()), AssetManager::Instance().dataStore);
}

void TestScene::frame()
{
    Graphics::Instance().BeginFrame();
    Update();
    Draw();
    Graphics::Instance().EndFrame();
}

void TestScene::teardown(Scene::TearDownReason reason)
{
}

void TestScene::Update()
{
    player->Update();
    camera.pos = player->body.pos;
}

void TestScene::Draw()
{
    player->Draw(3);
    tilemap->DrawForeground(Graphics::Instance(), &camera, 2);
    tilemap->DrawBackground(Graphics::Instance(), &camera);
}
