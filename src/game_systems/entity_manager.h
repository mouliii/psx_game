#pragma once

#include "EASTL/fixed_vector.h"

#include "game_objects/enemy_maker.h"
#include "game_objects/player.h"
#include "game_objects/enemy.h"
#include "game_objects/projectile.h"


class EntityManager
{
public:
    EntityManager() = default;
    ~EntityManager() = default;
    void AddPlayer();
    void AddEnemy();
    void AddProjectile(const Projectile& proj, bool isPlayers);
private:
    Player player;
    EnemyMaker enemyMaker;
    eastl::fixed_vector<Enemy, 100, false> enemies;
    eastl::fixed_vector<Projectile, 100, false> playerProjectiles;
    eastl::fixed_vector<Projectile, 100, false> enemyProjectiles;
};