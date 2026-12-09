#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/ShapeCastListener.h>

namespace Sonicteam::Player
{
    class IntersectListener : public SoX::Physics::ShapeCastListener
    {
    public:
        MARATHON_INSERT_PADDING(0x0C);
    };

    MARATHON_ASSERT_SIZEOF(IntersectListener, 0x14);
}
