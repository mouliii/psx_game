#include "coin.h"

void Coin::Initialize(psyqo::Vec2 pos)
{
    this->pos = pos;
    tex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", Graphics::Instance().GPU());
    anim = Animation(0,3*16,16,16,4,5);
}

void Coin::Update()
{
    anim.Update();
}

void Coin::Draw(int layer)
{
    Graphics::Instance().DrawTexturedQuad(tex, pos, {16,16}, anim.GetFrame(), layer);
}
