#include "projectile.h"

void Projectile::Initialize(const Transform& transform, const psyqo::FixedPoint<> speed,const uint16_t damage, const Animation& anim)
{
    this->transform = transform;
    this->speed = speed;
    this->damage = damage;
    animation = anim;
    collider.owner = this;
}

void Projectile::Update()
{
    transform.pos += transform.dir * speed;
    // dist check sq
}

void Projectile::Draw(int layer)
{
    psyqo::Rect rect = animation.GetFrame();

    const uint16_t halfWidth = rect.size.x / 2;
    const uint16_t halfHeight = rect.size.y / 2;
    const psyqo::Vec2 centerPos = {psyqo::FixedPoint<>(halfWidth,0), psyqo::FixedPoint<>(halfHeight,0)};
    const psyqo::Vec2 forwardVec = transform.dir;
    const psyqo::Vec2 rightVec = { -forwardVec.y, forwardVec.x };

    psyqo::Vec2 a = centerPos - (forwardVec * halfWidth) - (rightVec * halfHeight);
    psyqo::Vec2 b = centerPos + (forwardVec * halfWidth) - (rightVec * halfHeight);
    psyqo::Vec2 c = centerPos - (forwardVec * halfWidth) + (rightVec * halfHeight);
    psyqo::Vec2 d = centerPos + (forwardVec * halfWidth) + (rightVec * halfHeight);

    Graphics::Instance().DrawTexturedQuad(texture, transform.pos, transform.size, rect, layer, {255,255,255});
}

