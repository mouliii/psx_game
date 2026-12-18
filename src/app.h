#include "common/syscalls/syscalls.h"
#include "psyqo/application.hh"
#include "psyqo/font.hh"
#include "psyqo/gpu.hh"
#include "psyqo/scene.hh"

#include "scenes/main_menu.h"
#include "scenes/loading_screen.h"
#include "core_systems/cdrom_loader.h"
#include "core_systems/asset_manager.h"
#include "core_systems/graphics.h"
#include "core_systems/gamepad.h"

#include "core_systems/signal.h"

class RootScene: public psyqo::Scene
{
    void start(Scene::StartReason reason) override
    {
        switch (reason)
        {
        case StartReason::Create:
        {
            // load font
            AssetManager::Instance().filesToLoad = {"FONT.TIM;1"};
            m_coro = AssetManager::Instance().LoadLevel(AssetManager::Instance().filesToLoad, gpu());
            m_coro.resume();
        break;
        }
        case StartReason::Resume:
        {
            delete loadingScreen;
            mainMenu = new MainMenuScene();
            pushScene(mainMenu);
        break;
        }
        default:
            break;
        }
    }

    void frame() override
    {
        if (m_coro.done())
        {
            Graphics::Instance().SetActiveFont(AssetManager::Instance().GetTexture("FONT.TIM;1", gpu()));
            loadingScreen = new LoadingScreenScene();
            AssetManager::Instance().filesToLoad = {"AWESOME.TIM;1", "BGLEFT.TIM;1", "BGRIGHT.TIM;1", "SPRITES.TIM;1"};
            pushScene(loadingScreen);
        }
        
    }

    void teardown(Scene::TearDownReason reason) override
    {
        if (reason == TearDownReason::Destroy)
        {
            delete mainMenu;
        }
    }
private:
    MainMenuScene* mainMenu;
    LoadingScreenScene* loadingScreen;
    psyqo::Coroutine<> m_coro;
};

class App : public psyqo::Application
{
    void prepare() override
    {
        psyqo::GPU::Configuration config;
        config.set(psyqo::GPU::Resolution::W320)
        .set(psyqo::GPU::VideoMode::AUTO)
        .set(psyqo::GPU::ColorMode::C15BITS)
        .set(psyqo::GPU::Interlace::PROGRESSIVE);
        gpu().initialize(config);

        CdRomLoader::Initialize();
        Graphics::Initialize(gpu());
        Gamepad::Initialize(psyqo::AdvancedPad::PollingMode::Fast);
        AssetManager::Initialize();
        SignalSystem::Initialize();
    }
    void createScene() override
    {
        pushScene(&rootScene);
    }
private:
    RootScene rootScene;
};