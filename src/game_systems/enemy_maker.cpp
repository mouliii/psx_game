#include "enemy_maker.h"
#include "core_systems/graphics.h"

EnemyMaker::~EnemyMaker()
{
    data.clear();
}

void EnemyMaker::SetupEnemies()
{
    data.emplace_back(EnemyId::Chicken, 1);
    data.emplace_back(EnemyId::Bat, 1);
    data.emplace_back(EnemyId::Scarab, 2);
    data.emplace_back(EnemyId::Werewolf, 3);
}

Enemy EnemyMaker::CraftEnemy(EnemyId id)
{
    Enemy newEnemy;
    Texture* tex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", Graphics::Instance().GPU());
    psyqo::Kernel::assert(tex != nullptr, "Texture is null pointer at create new enemy");
    switch (id)
    {
    case EnemyId::Chicken:
    {
        // chicken
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 2, 3};
        newEnemy.Initialize(tex, {{0,0}, {1,0}, {16,16}}, anim, {.health = 35, .damage = 10, .speed = 2});
    }
    break;
    case EnemyId::Bat:
    {
        // bat
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 3 * 16;
        texUV.x += 8 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {{0,0}, {1,0}, {16,16}}, anim, {.health = 20, .damage = 5, .speed = 3.0});
    }
    break;
    case EnemyId::Scarab:
    {
        // scarab
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 4 * 16;
        texUV.x += 4 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {{0,0}, {1,0}, {16,16}}, anim, {.health = 90, .damage = 10, .speed = 1});
    }
    break;
    case EnemyId::Werewolf:
    {
        // werewolf
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 1 * 16;
        texUV.x += 8 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {{0,0}, {1,0}, {16,16}}, anim, {.health = 75, .damage = 30, .speed = 1.5});
    }
    default:
        psyqo::Kernel::assert(id >= EnemyId::Count, "enemy maker: invalid id at CraftEnemy()");
        // bat
        psyqo::Vertex texUV = Graphics::Instance().GetTextureUV(tex);
        texUV.y += 3 * 16;
        texUV.x += 8 * 16;
        Animation anim{(uint16_t)texUV.x, (uint16_t)texUV.y, 16, 16, 4, 5};
        newEnemy.Initialize(tex, {{0,0}, {1,0}, {16,16}}, anim, {.health = 20, .damage = 5, .speed = 3.5});
        break;
    }
    return newEnemy;
}
