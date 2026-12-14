#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Shape.h>

namespace Sonicteam::SoX::Physics
{
    class ConvexShape : public Shape {};

    MARATHON_ASSERT_SIZEOF(ConvexShape, 0x10);
}
