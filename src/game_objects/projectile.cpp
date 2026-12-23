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
    
    Graphics::Instance().DrawTexturedQuad(texture, transform.pos, transform.size, rect, layer, {255,255,255});
}

