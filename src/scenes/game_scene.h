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
#include "game_systems/enemy_maker.h"
#include "core_systems/gamepad.h"
#include "game_systems/camera.h"
#include "game_systems/tilemap.h"
#include "core_systems/rng.h"
#include "game_systems/collision.h"
#include "game_systems/ui.h"
#include "game_systems/menu_object.h"


class GameScene: public psyqo::Scene
{
    enum class GAME_STATE{GAMING, PAUSE, DED};
public:
    void start(Scene::StartReason reason) override;
    void frame() override;
    void teardown(Scene::TearDownReason reason) override;
    void Draw();
    void DrawGame();
    void DrawDeathScreen();
    void DraweStoreScreen();
    void Update();
    void UpdateGame();
    void UpdatePaused();
    void UpdateDeathScreen();
    void UpdateStoreScreen();
    void InputEvents(const psyqo::AdvancedPad::Event& event);
    void SpawnNewEnemies();
    void SpawnNewWave();
    //void SpawnProjectile(const Projectile projectile);
    void GameOver();
    void StartNewGame();
    void ReturnToMainMenu();
private:
    Camera2D camera = Camera2D({Camera2D::CAMERA_OFFSET.x,Camera2D::CAMERA_OFFSET.y});
    Tilemap tilemap;
    
    Player player;
    EnemyMaker enemyMaker;
    eastl::fixed_vector<Enemy, 100, false> enemies;
    eastl::fixed_vector<Projectile, 50, false> playerProjectiles;
    eastl::fixed_vector<Projectile, 50, false> enemyProjectiles;

    unsigned spawnTimer;
    unsigned waveTimer;
    uint32_t spawnPeriod;
    uint32_t wavePeriod;
    uint16_t waveStartCost;
    uint16_t waveBudjet;
    uint16_t waveCostUpPerRound;
    uint16_t currentWave; 
    
    CollisionCheck collision;
    UI ui;
    GAME_STATE gameState;
    eastl::function<void()> updateFunc;
    eastl::function<void()> drawFunc;
    bool gamePaused = false;
    bool inStore = false;
    MenuObject pauseMenu;
    MenuObject deathMenu;
    MenuObject storeMenu;
    eastl::vector<MenuObject*> menuStack;
    TexturedQuad cursor;
};