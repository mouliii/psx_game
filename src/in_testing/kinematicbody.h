#pragma once

#include "psyqo/vector.hh"

class KinematicBody
{
public:
    KinematicBody() = default;
    void Update()
    {
        pos += dir * speed;
    }
public:
    psyqo::FixedPoint<> speed;
    psyqo::Vec2 dir{0,0};
    psyqo::Vec2 pos;
    psyqo::Vertex size{16,16};
    uint8_t collisionLayer = 1;
    uint8_t collisionMask = 1;
private:

};