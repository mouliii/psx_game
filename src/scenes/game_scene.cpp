#include "game_scene.h"

void GameScene::start(Scene::StartReason reason)
{
    using namespace psyqo::timer_literals;
    Graphics::Instance().SetActiveCamera(&camera);
    Graphics::Instance().SetActiveFont(AssetManager::Instance().GetTexture("FONT.TIM;1", gpu()));
    Gamepad::Instance().GetGamepad().setOnEvent([this](const psyqo::AdvancedPad::Event& event){InputEvents(event);});
    
    spawnPeriod = 1_s;
    wavePeriod = 5_s;
    spawnTimer = gpu().armPeriodicTimer(spawnPeriod, [this](uint32_t) { SpawnNewEnemies(); });
    //waveTimer = gpu().armTimer(wavePeriod, [this](uint32_t) { SpawnNewEnemies(); });
    //gpu().pauseTimer(waveTimer);
    waveStartCost = 10;
    waveBudjet = waveStartCost;
    waveCostUpPerRound = 2;
    currentWave = 0;
    mouli::random::rngSeed = gpu().now();
    
    Texture* playerTex = AssetManager::Instance().GetTexture("ARCHER.TIM;1", gpu());
    psyqo::Vertex playerUV = Graphics::Instance().GetTextureUV(playerTex);
    Animation anim{(uint16_t)playerUV.x, (uint16_t)playerUV.y, 16, 16, 4, 5};
    player.Initialize(playerTex, {100,150}, {16,16}, anim, {.health = 200, .damage = 70, .speed = 1.5});
    player.scene = this;
    Projectile proj;
    Animation projAnim{8*16, 0, 16, 16, 2, 3 };
    proj.Setup(AssetManager::Instance().GetTexture("SPRITES.TIM;1", gpu()), {0,0}, {0,0}, {16,16}, projAnim, {.health = 100, .damage = 10, .speed = 2.0}, 150, 1);
    player.SetupProjectile(proj);

    tilemap = new Tilemap(AssetManager::Instance().GetTexture("TILEMAP.TIM;1", gpu()), AssetManager::Instance().dataStore);
    enemies.reserve(100);
    projectiles.reserve(100);
    enemyMaker.SetupEnemies();
    Enemy e1 = enemyMaker.CraftEnemy((EnemyId)0);
    e1.scene = this;
    e1.pos = {-100,0};
    enemies.emplace_back(e1);
    
    pauseMenu.SetTile("PAUSED");
    pauseMenu.pos = {90, 60};
    deathMenu.SetTile("died");
    deathMenu.pos = {90,120};
    deathMenu.AddItem("Retry", [this](){StartNewGame();}, nullptr);
    deathMenu.AddItem("Quit to main menu", [this](){ReturnToMainMenu();}, nullptr);
    auto* tex = AssetManager::Instance().GetTexture("AWESOME.TIM;1", gpu());
    auto uvs = Graphics::Instance().GetTextureUV(tex);
    cursor = TexturedQuad{.position={0,0}, .size={16, 16}, .texture=AssetManager::Instance().GetTexture("AWESOME.TIM;1", gpu()), .uv={uvs,{64,64}}};
    storeMenu.pos = {90, 120};
    storeMenu.SetTile("store");
    storeMenu.AddItem("Store not yet implemented", nullptr, nullptr);
    storeMenu.AddItem("Damage 1 : 20 coins", nullptr, nullptr);
    storeMenu.AddItem("Speed  2 : 20 coins", nullptr, nullptr);

    drawFunc = [this](){DrawGame();};
    updateFunc = [this](){UpdateGame();};
    gameState = GAME_STATE::GAMING;
    uint32_t chestXpos = mouli::random::GetRandom() % tilemap->GetExtents().x; 
    uint32_t chestYpos = mouli::random::GetRandom() % tilemap->GetExtents().y;
    chest.Initilize({psyqo::Vec2(psyqo::FixedPoint<>(chestXpos,0), psyqo::FixedPoint<>(chestYpos,0))});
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
        Graphics::Instance().GPU().cancelTimer(spawnTimer);
        Graphics::Instance().GPU().cancelTimer(waveTimer);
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
    for (size_t i = 0; i < coins.size(); i++)
    {
        coins[i].Draw(3);
    }
    chest.Draw(3);
    tilemap->DrawForeground(Graphics::Instance(), &camera, 2);
    tilemap->DrawBackground(Graphics::Instance(), &camera);
}

void GameScene::DrawDeathScreen()
{
    const psyqo::Vec2 pos = camera.GetCameraCenter() + menuStack.back()->pos;
    menuStack.back()->Draw(camera);
    Graphics::Instance().DrawTexturedQuad(cursor, 0);
    Graphics::Instance().DrawText(pos + psyqo::Vec2(32,-26), {240,0,0}, "YOU DIED");
    Texture* tex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", gpu());
    Graphics::Instance().DrawTexturedQuad(TexturedQuad{.position= pos + psyqo::Vec2(-10,-30), .size={10*16, 64}, .texture=tex, .uv={{16, 9 *16},{16,16}}}, 0);
    DrawGame();
}

void GameScene::DraweStoreScreen()
{
    const psyqo::Vec2 pos = camera.GetCameraCenter() + menuStack.back()->pos;
    menuStack.back()->Draw(camera);
    Graphics::Instance().DrawTexturedQuad(cursor, 0);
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
    {
    const psyqo::Vec2 playerPosCenter = player.pos + psyqo::Vec2(8,8);
    const int16_t radius = 8;
    for (size_t i = 0; i < coins.size(); i++)
    {
        const psyqo::Vec2 coinPosCenter = coins[i].pos + psyqo::Vec2(8,8);
        bool hit = collider.CircleToCircle(playerPosCenter, radius, coinPosCenter, radius);
        if (hit)
        {
            eastl::swap(coins[i], coins.back());
            coins.pop_back();
            player.money++;
        }
    }
    psyqo::Vec2 chestPosCenter = chest.pos + psyqo::Vec2(8,8);
    if (collider.CircleToCircle(playerPosCenter, radius, chestPosCenter, radius))
    {
        inStore = true;
        menuStack.push_back(&storeMenu);
        updateFunc = [this](){UpdateStoreScreen();};
        drawFunc = [this](){DraweStoreScreen();};
        uint32_t chestXpos = mouli::random::GetRandom() % tilemap->GetExtents().x; 
        uint32_t chestYpos = mouli::random::GetRandom() % tilemap->GetExtents().y;
        chest.pos = {psyqo::Vec2(psyqo::FixedPoint<>(chestXpos,0), psyqo::FixedPoint<>(chestYpos,0))};
        gpu().pauseTimer(spawnTimer);
    }
    
    }
    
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

        const psyqo::Vec2 projPosCenter = projectiles[i].pos + psyqo::Vec2(8,8);
        const int16_t radius = 8;
        for (size_t j = 0; j < enemies.size(); j++)
        {
            const psyqo::Vec2 enemyPosCenter = enemies[j].pos + psyqo::Vec2(8,8);
            bool hit = collider.CircleToCircle(projPosCenter, radius, enemyPosCenter, radius);
            //Graphics::Instance().DrawCircle(projPosCenter, 8, 6);
            //Graphics::Instance().DrawCircle(enemyPosCenter, 8, 6, {255,0,0});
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
    if (enemies.empty())
    {
        SpawnNewWave();
    }
    
    for (size_t i = 0; i < enemies.size(); )
    {
        if (enemies[i].alive)
        {
            enemies[i].Update(&player);
            i++;
        }
        else
        {
            Coin coin;
            coin.Initialize(enemies[i].pos);
            coins.emplace_back(coin);

            eastl::swap(enemies[i], enemies.back());
            enemies.pop_back();
        }
    }
    for (size_t i = 0; i < coins.size(); i++)
    {
        coins[i].Update();
    }
    
    chest.Update();
}

void GameScene::UpdatePaused()
{
    Graphics::Instance().DrawText({camera.pos.x - mouli::graphics::SCREEN_WIDTH / 2 + (112 + 4*16), camera.pos.y - mouli::graphics::SCREEN_HEIGHT / 2 + 50}, psyqo::Color{255,255,0}, "PAUSED");
}

void GameScene::UpdateDeathScreen()
{
    cursor.position = camera.GetCameraCenter() + menuStack.back()->GetSelectedPosition() - psyqo::Vec2(20, 0);
}

void GameScene::UpdateStoreScreen()
{
    cursor.position = camera.GetCameraCenter() + menuStack.back()->GetSelectedPosition() - psyqo::Vec2(20, 0);
}

void GameScene::InputEvents(const psyqo::AdvancedPad::Event &event)
{
    if (event.type == psyqo::AdvancedPad::Event::ButtonPressed && event.button == psyqo::AdvancedPad::Start)
    {
        if (gamePaused){
            gameState = GAME_STATE::GAMING;
            updateFunc = [this](){UpdateGame();};
            gamePaused = false;
            spawnTimer = gpu().armPeriodicTimer(spawnPeriod, [this](uint32_t) { SpawnNewEnemies(); });
        }
        else{
            gameState = GAME_STATE::PAUSE;
            updateFunc = [this](){UpdatePaused();};
            gamePaused = true;
            gpu().cancelTimer(spawnTimer);
        }
    }
    if (inStore)
    {
        if (event.type == psyqo::AdvancedPad::Event::ButtonPressed && event.button == psyqo::AdvancedPad::Triangle)
        {
            inStore = false;
            updateFunc = [this](){UpdateGame();};
            drawFunc = [this](){DrawGame();};
            gpu().resumeTimer(spawnTimer);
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
    if (waveBudjet <= 0)
    {
        waveTimer = gpu().armTimer(gpu().now() + wavePeriod, [this](uint32_t) { SpawnNewWave(); });
        gpu().pauseTimer(spawnTimer);
        return;
    }
    
    if (enemies.size() >= 100)
    {
        return;
    }
    Enemy newEnemy;
    while (true)
    {
        uint16_t randEnemy = mouli::random::GetRandom() % (enemyMaker.NumberOfEnemies() - 1);
        uint16_t enemyCost = enemyMaker.GetCostOfEnemy((EnemyId)randEnemy);
        if (enemyCost <= waveBudjet)
        {
            waveBudjet -= enemyCost;
            newEnemy = enemyMaker.CraftEnemy((EnemyId)randEnemy);
            newEnemy.scene = this;
            break;
        }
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

void GameScene::SpawnNewWave()
{
    waveBudjet = waveStartCost + currentWave * waveCostUpPerRound;
    psyqo::FixedPoint<2> newPeriod = psyqo::FixedPoint<2>(spawnPeriod,0) * 0.97;
    spawnPeriod = newPeriod.integer();
    gpu().changeTimerPeriod(spawnTimer, spawnPeriod, true);
    gpu().resumeTimer(spawnTimer);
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
    gpu().cancelTimer(spawnTimer);
    gpu().cancelTimer(waveTimer);
}

void GameScene::StartNewGame()
{
    using namespace psyqo::timer_literals;
    player.pos = {100,150};
    player.stats = {.health = 100, .damage = 70, .speed = 1.5};
    player.alive = true;
    player.money = 0;
    enemies.clear();
    projectiles.clear();
    coins.clear();
    spawnPeriod = 1_s;
    spawnTimer = gpu().armPeriodicTimer(spawnPeriod, [this](uint32_t) { SpawnNewEnemies(); });
    updateFunc = [this](){UpdateGame();};
    drawFunc =[this](){DrawGame();};
    gameState = GAME_STATE::GAMING;
    menuStack.pop_back();
    uint32_t chestXpos = mouli::random::GetRandom() % tilemap->GetExtents().x; 
    uint32_t chestYpos = mouli::random::GetRandom() % tilemap->GetExtents().y;
    chest.pos = {psyqo::Vec2(psyqo::FixedPoint<>(chestXpos,0), psyqo::FixedPoint<>(chestYpos,0))};
}

void GameScene::ReturnToMainMenu()
{
    popScene();
}
