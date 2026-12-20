#include "enemy.h"

Enemy::~Enemy()
{}

void Enemy::Initialize(Texture *tex, const Transform &xform, const Animation &anim, const Stats &stats)
{
    texture = tex;
    transform = xform;
    this->anim = anim;
    collider.owner = this;
}

void Enemy::Update(Player* player)
{
    if (currentCooldown > 0)
    {
        currentCooldown--;
    }
    transform.dir = {0,0};
    const psyqo::Vec2 deltaPos = player->transform.pos - transform.pos;
    const int32_t distSq = deltaPos.x.integer() * deltaPos.x.integer() + deltaPos.y.integer() * deltaPos.y.integer();

    if (distSq > (attackRange * attackRange))
    {
        psyqo::Vec3 dirVecNorm{deltaPos.x, deltaPos.y, 0};
        psyqo::SoftMath::normalizeVec3(&dirVecNorm);
        transform.dir = {dirVecNorm.x, dirVecNorm.y};
        transform.pos += transform.dir * stats.speed;
    }
    else{
        if (currentCooldown <= 0){
            Attack(player);
        }
    }

    if (transform.dir.x != 0){
        anim.ResumeAnimation();
        lastFacing = transform.dir.x.integer();
    }else{
        anim.PauseAnimation();
    }

    anim.Update();
}

void Enemy::Draw(int layer)
{
    psyqo::Rect rect = anim.GetFrame();
    if (lastFacing < 0)
    {
        anim.InvertX(rect);
    }
    
    Graphics::Instance().DrawTexturedQuad(texture, transform.pos, transform.size, rect, layer, color);
}

void Enemy::Attack(Player* character)
{
    // if constexpr melee/ranged
    character->TakeDamage(stats.damage);
    currentCooldown = attackCooldown;
}

void Enemy::TakeDamage(int16_t amount)
{
    stats.health -= amount;
    if (stats.health <= 0)
    {
        stats.health = 0;
    }
}
