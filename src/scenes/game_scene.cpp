#include "game_scene.h"

void GameScene::start(Scene::StartReason reason)
{
    using namespace psyqo::timer_literals;
    Graphics::Instance().SetActiveCamera(&camera);
    Graphics::Instance().SetActiveFont(AssetManager::Instance().GetTexture("FONT.TIM;1", gpu()));
    Gamepad::Instance().GetGamepad().setOnEvent([this](const psyqo::AdvancedPad::Event& event){InputEvents(event);});
    
    period = 1_s;
    timer = gpu().armPeriodicTimer(period, [this](uint32_t) { SpawnNewEnemies(); });
    mouli::random::rngSeed = gpu().now();
    
    Texture* playerTex = AssetManager::Instance().GetTexture("ARCHER.TIM;1", gpu());
    psyqo::Vertex playerUV = Graphics::Instance().GetTextureUV(playerTex);
    Animation anim{(uint16_t)playerUV.x, (uint16_t)playerUV.y, 16, 16, 4, 5};
    player.Initialize(playerTex, {100,150}, {16,16}, anim, {.health = 100, .damage = 70, .speed = 1.5});
    player.scene = this;
    Projectile proj;
    Animation projAnim{8*16, 0, 16, 16, 2, 3 };
    proj.Setup(AssetManager::Instance().GetTexture("SPRITES.TIM;1", gpu()), {0,0}, {0,0}, {16,16}, projAnim, {.health = 100, .damage = 10, .speed = 2.0}, 150, 1);
    player.SetupProjectile(proj);

    tilemap = new Tilemap(AssetManager::Instance().GetTexture("TILEMAP.TIM;1", gpu()), AssetManager::Instance().dataStore);
    enemies.reserve(100);
    projectiles.reserve(100);
    
    pauseMenu.SetTile("PAUSED");
    pauseMenu.pos = {90, 60};
    deathMenu.SetTile("died");
    deathMenu.pos = {90,120};
    deathMenu.AddItem("Retry", [this](){StartNewGame();}, nullptr);
    deathMenu.AddItem("Quit to main menu", [this](){ReturnToMainMenu();}, nullptr);
    auto* tex = AssetManager::Instance().GetTexture("AWESOME.TIM;1", gpu());
    auto uvs = Graphics::Instance().GetTextureUV(tex);
    cursor = TexturedQuad{.position={0,0}, .size={16, 16}, .texture=AssetManager::Instance().GetTexture("AWESOME.TIM;1", gpu()), .uv={uvs,{64,64}}};

    drawFunc = [this](){DrawGame();};
    updateFunc = [this](){UpdateGame();};
    gameState = GAME_STATE::GAMING;
}

// #define MEASURE_PERFORMANCE

void GameScene::frame()
{
    // in future test CPU math vs GTE
#ifdef MEASURE_PERFORMANCE
    // We can measure and display the performance of the demo, which is useful when optimizing.
    torusDemo.m_font.chainprintf(gpu(), {{.x = 2, .y = 2}}, {{.r = 0xff, .g = 0xff, .b = 0xff}}, "FPS: %i", gpu().getRefreshRate() / frameDiff);
    // The `now()` function will not return a new value until `pumpCallbacks()` is called, so we need to do that
    // to ensure that we're measuring the time correctly.
    gpu().pumpCallbacks();
    uint32_t endFrame = gpu().now(); <<<
    uint32_t spent = endFrame - beginFrame;
    ramsyscall_printf("Frame took %ius to complete\n", spent);
#endif
    Graphics::Instance().BeginFrame();
    Update();
    Draw();
    Graphics::Instance().EndFrame();
}

void GameScene::teardown(Scene::TearDownReason reason)
{
    Gamepad::Instance().GetGamepad().setOnEvent(nullptr);
    switch (reason)
    {
    case TearDownReason::Pause:
    
        break;
    case TearDownReason::Destroy:
        delete tilemap;
        break;
    default:
        break;
    }
}

void GameScene::Draw()
{
    drawFunc();
}

void GameScene::DrawGame()
{
    Graphics::Instance().DrawCircle({0,0}, 32, 16);
    ui.Draw(&player, &camera);
    Graphics::Instance().DrawText({32,32}, psyqo::Color{255,255,255}, "Hello world \n lol %d\nlul\nxD", 1337);
    //Graphics::Instance().DrawText({camera.pos.x - mouli::graphics::SCREEN_WIDTH / 2 + 10, camera.pos.y - mouli::graphics::SCREEN_HEIGHT / 2 + 10}, psyqo::Color{255,255,255}, "Fixed text");
    for (Projectile& p : projectiles)
    {
        p.Draw(3);
    }
    for (Enemy& e : enemies)
    {
        e.Draw(3);
    }
    player.Draw(3);
    tilemap->DrawForeground(Graphics::Instance(), &camera, 2);
    tilemap->DrawBackground(Graphics::Instance(), &camera);
}

void GameScene::DrawDeathScreen()
{
    const psyqo::Vec2 pos = camera.GetCameraCenter() + menuStack.back()->pos;
    menuStack.back()->Draw(camera);
    Graphics::Instance().DrawText(pos + psyqo::Vec2(32,-26), {240,0,0}, "YOU DIED");
    Texture* tex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", gpu());
    Graphics::Instance().DrawTexturedQuad(TexturedQuad{.position= pos + psyqo::Vec2(-10,-30), .size={10*16, 64}, .texture=tex, .uv={{16, 9 *16},{16,16}}}, 0);
    DrawGame();
}

void GameScene::Update()
{
    updateFunc();
    //switch (gameState)
    //{
    //case GAME_STATE::GAMING:
    //    UpdateGame();
    //    break;
    //case GAME_STATE::PAUSE:
    //    UpdatePaused();
    //    break;
    //case GAME_STATE::DED:
    //    UpdateDeathScreen();
    //    break;
    //
    //default:
    //    break;
    //}
}

void GameScene::UpdateGame()
{
    // PLAYER
    player.Update();
    camera.pos = player.pos;
    //TODO: Bounds
    if (!player.alive)
    {
        GameOver();
        return;
    }
    
    
    // PROJECTILES
    for (size_t i = 0; i < projectiles.size();)
    {
        projectiles[i].Update();

        const psyqo::Vec2 projPos = projectiles[i].pos;
        const int16_t radius = 16;
        for (size_t j = 0; j < enemies.size(); j++)
        {
            bool hit = collider.CircleToCircle(projPos, radius, enemies[j].pos, radius);
            if (hit)
            {
                projectiles[i].Attack(&enemies[j]);
                if (!projectiles[i].alive)
                {
                    break;
                }
            }
        }
        if (!projectiles[i].alive)
        {
            eastl::swap(projectiles[i], projectiles.back());
            projectiles.pop_back();
        }
        else{
            i++;
        }
    }
    // ENEMIES
    for (size_t i = 0; i < enemies.size(); )
    {
        if (enemies[i].alive)
        {
            enemies[i].Update(&player);
            i++;
        }
        else
        {
            eastl::swap(enemies[i], enemies.back());
            enemies.pop_back();
        }
    }
}

void GameScene::UpdatePaused()
{
    Graphics::Instance().DrawText({camera.pos.x - mouli::graphics::SCREEN_WIDTH / 2 + (112 + 4*16), camera.pos.y - mouli::graphics::SCREEN_HEIGHT / 2 + 50}, psyqo::Color{255,255,0}, "PAUSED");
}

void GameScene::UpdateDeathScreen()
{
    cursor.position = menuStack.back()->GetSelectedPosition() - psyqo::Vec2(20, 0);
}

void GameScene::InputEvents(const psyqo::AdvancedPad::Event &event)
{
    if (event.type == psyqo::AdvancedPad::Event::ButtonPressed && event.button == psyqo::AdvancedPad::Start)
    {
        if (gamePaused){
            gameState = GAME_STATE::GAMING;
            updateFunc = [this](){UpdateGame();};
            gamePaused = false;
            timer = gpu().armPeriodicTimer(period, [this](uint32_t) { SpawnNewEnemies(); });
        }
        else{
            gameState = GAME_STATE::PAUSE;
            updateFunc = [this](){UpdatePaused();};
            gamePaused = true;
            gpu().cancelTimer(timer);
        }
    }

    if (menuStack.empty())
    {
        return;
    }
    
    auto action = menuStack.back()->Update(event);
    
    switch (action)
    {
    case MenuAction::ACTION:
        // executed in menu object
        break;
    case MenuAction::PUSH:
        menuStack.push_back(menuStack.back()->GetSelectedMenu());
        break;
    case MenuAction::POP:
        if (menuStack.size() > 1)
        {
            menuStack.pop_back();
        }
        break;
    case MenuAction::NONE:
        /* code */
        break;
    default:
        break;
    }
}

void GameScene::SpawnNewEnemies()
{
    if (enemies.size() >= 100)
    {
        return;
    }
    int16_t randEnemy = mouli::random::GetRandom() % 4;
    Enemy newEnemy;
    Texture* tex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", gpu());
    newEnemy.scene = this;
    
    psyqo::Kernel::assert(tex != nullptr, "Texture is null pointer at create new enemy");

    switch (randEnemy)
    {
    case 0:
    {
        // chicken
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 2, 3};
        newEnemy.Initialize(tex, {0,0}, {16,16}, anim, {.health = 35, .damage = 10, .speed = 2});
    }
    break;
    case 1:
    {
        // bat
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 3 * 16;
        texUV.x += 8 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {0,0}, {16,16}, anim, {.health = 20, .damage = 5, .speed = 3.5});
    }
    break;
    case 2:
    {
        // scarab
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 4 * 16;
        texUV.x += 4 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {0,0}, {16,16}, anim, {.health = 65, .damage = 10, .speed = 1});
    }
    break;
    case 3:
    {
        // werewolf
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 1 * 16;
        texUV.x += 8 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {0,0}, {16,16}, anim, {.health = 80, .damage = 15, .speed = 1.5});
    }
    default:
        break;
    }
    // randomize which side then offset
    // or circle
    //using namespace psyqo::trig_literals; //2.0_pi
    int32_t fixedNumber = (mouli::random::GetRandom() % 4096) * 2 - 4096;
    int32_t wholePart = fixedNumber >> 12;
    int32_t fracPart = fixedNumber & 0xfff;
    psyqo::FixedPoint<> pi(wholePart, fracPart);
    psyqo::Angle angle(pi);
    psyqo::Vec2 pos;
    pos.x = mouli::trig.cos(angle) * mouli::graphics::SCREEN_WIDTH / 2;
    pos.y = mouli::trig.sin(angle) * mouli::graphics::SCREEN_WIDTH / 2;
    pos += player.pos;
    newEnemy.SetPosition(pos);
    enemies.push_back(newEnemy);
}

void GameScene::SpawnProjectile(const Projectile projectile)
{
    projectiles.push_back(projectile);
}

void GameScene::GameOver()
{
    menuStack.push_back(&deathMenu);
    updateFunc = [this](){UpdateDeathScreen();};
    drawFunc = [this](){DrawDeathScreen();};
    gameState = GAME_STATE::DED;
    gpu().cancelTimer(timer);
}

void GameScene::StartNewGame()
{
    using namespace psyqo::timer_literals;
    player.pos = {100,150};
    player.stats = {.health = 100, .damage = 70, .speed = 1.5};
    player.alive = true;
    enemies.clear();
    projectiles.clear();
    period = 1_s;
    timer = gpu().armPeriodicTimer(period, [this](uint32_t) { SpawnNewEnemies(); });
    updateFunc = [this](){UpdateGame();};
    drawFunc =[this](){DrawGame();};
    gameState = GAME_STATE::GAMING;
    menuStack.pop_back();
}

void GameScene::ReturnToMainMenu()
{
    popScene();
}
