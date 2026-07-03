#include "camera.h"
#include "core_systems/graphics.h"

Camera2D::Camera2D(psyqo::Vec2 pos)
    :
    pos(pos)
{
}

psyqo::Vec2 Camera2D::GetCameraCenter()
{
    return {pos.x - mouli::graphics::SCREEN_WIDTH / 2, pos.y - mouli::graphics::SCREEN_HEIGHT / 2};
}
