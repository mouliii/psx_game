#include "ui.h"

UI::UI()
{
    texture = AssetManager::Instance().GetTexture("SPRITES.TIM;1", Graphics::Instance().GPU());
}

void UI::Draw(const Player* player, const Camera2D* camera)
{
    const int16_t amountOfHpBars = 4;
    const psyqo::Vec2 offset = {20,20};
    const psyqo::Vec2 screenSpace{psyqo::Vec2{camera->pos.x - mouli::graphics::SCREEN_WIDTH / 2 + offset.x, camera->pos.y - mouli::graphics::SCREEN_HEIGHT / 2 + offset.y}};
    // draw hp
    if (player->stats.health > 0)
    {
        const psyqo::FixedPoint<> playerHpPercentage = psyqo::FixedPoint<>(player->stats.health, 0) / psyqo::FixedPoint<>(player->stats.maxHealth, 0);
        const int16_t hpBarLength = (playerHpPercentage * psyqo::FixedPoint<>{16 * (amountOfHpBars + 1)}).integer();
        //printf("hp len: %d, hp: %d\n", hpBarLength, player->stats.health);
        Graphics::Instance().DrawTexturedQuad(texture, screenSpace + psyqo::Vec2{7,4}, psyqo::Vertex{int16_t(hpBarLength),16}, {{0, 4 * 16},{8,8}});
    }
    // draw hp bar left
    Graphics::Instance().DrawTexturedQuad(texture, screenSpace, {16,16}, {{0, 5 * 16},{16,16}});
    // hp mid
    Graphics::Instance().DrawTexturedQuad(texture, screenSpace + psyqo::Vec2{16,0}, {16 * amountOfHpBars, 16}, {{1*16, 5*16},{16,16}});
    // hp right
    Graphics::Instance().DrawTexturedQuad(texture, screenSpace + psyqo::Vec2{16 * (amountOfHpBars + 1), 0}, {16,16}, {{2*16, 5*16},{16,16}});
    Graphics::Instance().DrawText(screenSpace + psyqo::Vec2(180,0), {255,255,255}, "Coins: %d", player->money);
}