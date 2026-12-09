#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/IntersectListener.h>

namespace Sonicteam::Player
{
    class IntersectRay : public SoX::Physics::IntersectListener {};

    MARATHON_ASSERT_SIZEOF(IntersectRay, 0x14);
}
