#include "chest.h"

void Chest::Initilize(psyqo::Vec2 pos)
{
    this->pos = pos;
    tex = AssetManager::Instance().GetTexture("SPRITES.TIM;1", Graphics::Instance().GPU());
    base = Animation(0, 2*16, 16, 16, 4, 5);
    open = Animation(4*16, 2*16, 16, 16, 1, 900);
    curAnim = &base;
    curDelay = animDelay;
}


void Chest::Update()
{
    if (curAnim->finished)
    {
        curDelay--;
        if (curDelay <= 0)
        {
            curDelay = animDelay;
            curAnim->ResumeAnimation();
        }
    }
    else{
        curAnim->Update(false);
    }
}

void Chest::Draw(int layer)
{
    Graphics::Instance().DrawTexturedQuad(tex, pos, {16,16}, curAnim->GetFrame(), layer);
}

void Chest::Open()
{
    curAnim = &open;
}
