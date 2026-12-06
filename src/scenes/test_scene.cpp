#include "test_scene.h"

void TestScene::start(Scene::StartReason reason)
{
    Graphics::Instance().SetActiveCamera(&camera);
    //Graphics::Instance().SetActiveFont(AssetManager::Instance().GetTexture("FONT.TIM;1", gpu()));
    //Gamepad::Instance().GetGamepad().setOnEvent([this](const psyqo::AdvancedPad::Event& event){InputEvents(event);});
    tilemap.Setup(AssetManager::Instance().GetTexture("TILEMAP.TIM;1", gpu()), AssetManager::Instance().dataStore);
    SignalSystem::Instance().Connect<int>("testi", [this](int a){CB_TEST(a);});
    testiSignal = SignalSystem::Instance().GetSignal<int>("testi");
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
    player.Update();
    camera.pos = player.pos;
    auto& gp = Gamepad::Instance().GetGamepad();
    if(gp.isButtonPressed(psyqo::AdvancedPad::Pad::Pad1a, psyqo::AdvancedPad::Circle))
    {
        static int val = 0;
        testiSignal->Emit(val);
        val++;
    }
}

void TestScene::Draw()
{
    player.Draw(3);
    tilemap.DrawForeground(Graphics::Instance(), &camera, 2);
    tilemap.DrawBackground(Graphics::Instance(), &camera);
}

void TestScene::CB_TEST(int a)
{
    printf("testi onnistui!, %d, \n", a);
}
