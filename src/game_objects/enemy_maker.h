#pragma once

#include "psyqo/gpu.hh"
#include "EASTL/vector.h"
#include "game_objects/enemy.h"

enum EnemyId : uint8_t
{
    Chicken,
    Bat,
    Scarab,
    Werewolf,
    Count
};

struct EnemyData
{
    EnemyId id;
    uint8_t cost;
};

class EnemyMaker
{
public:
    EnemyMaker() = default;
    ~EnemyMaker();
    void SetupEnemies();
    uint16_t NumberOfEnemies(){return data.size();};
    uint16_t GetCostOfEnemy(EnemyId id){return data[id].cost;};
    Enemy CraftEnemy(EnemyId id);
    eastl::fixed_vector<EnemyData, EnemyId::Count, false> data;
};