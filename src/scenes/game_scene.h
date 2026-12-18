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
#include "game_objects/player.h"
#include "game_objects/enemy.h"
#include "game_objects/projectile.h"
#include "core_systems/rng.h"
#include "game_systems/collider.h"
#include "game_systems/ui.h"
#include "game_systems/menu_object.h"
#include "game_systems/enemy_maker.h"
#include "game_objects/chest.h"
#include "game_objects/coin.h"

// TODO: PUSH POP game state
// and menus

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
    void SpawnProjectile(const Projectile projectile);
    void GameOver();
    void StartNewGame();
    void ReturnToMainMenu();
private:
    Camera2D camera = Camera2D({Camera2D::CAMERA_OFFSET.x,Camera2D::CAMERA_OFFSET.y});
    Player player;
    eastl::vector<Enemy> enemies;
    eastl::vector<Projectile> projectiles;
    Tilemap tilemap;
    unsigned spawnTimer;
    unsigned waveTimer;
    uint32_t spawnPeriod;
    uint32_t wavePeriod;
    uint16_t waveStartCost;
    uint16_t waveBudjet;
    uint16_t waveCostUpPerRound;
    uint16_t currentWave; 
    Collider collider;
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
    EnemyMaker enemyMaker;
    Chest chest;
    eastl::vector<Coin> coins;
};