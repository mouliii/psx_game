#pragma once

#include "psyqo/gpu.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/vector.hh"

// TODO: move camera only in full ints because of tilemap tearing
// move camera more towards aiming

class Camera2D
{
public:
    Camera2D(psyqo::Vec2 pos);
public:
    psyqo::Vec2 pos;
    psyqo::Vec2 GetCameraCenter();
    static constexpr psyqo::Vertex CAMERA_OFFSET = {160,120};
    // viewport size
    // zoom
};