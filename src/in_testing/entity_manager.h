#pragma once

#include "EASTL/fixed_vector.h"

#include "enemy_maker.h"
#include "player2.h"
#include "enemy.h"
#include "projectile2.h"


class EntityManager
{
public:
    EntityManager() = default;
    ~EntityManager() = default;
    void AddPlayer();
    void AddEnemy();
    void AddProjectile(const Projectile2& proj, bool isPlayers);
private:
    Player2 player;
    EnemyMaker enemyMaker;
    eastl::fixed_vector<Enemy, 100, false> enemies;
    eastl::fixed_vector<Projectile2, 100, false> playerProjectiles;
    eastl::fixed_vector<Projectile2, 100, false> enemyProjectiles;
};