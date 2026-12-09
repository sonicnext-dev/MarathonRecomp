#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/RayCast.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class RayCastHavok : public RayCast
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_SIZEOF(RayCastHavok, 0x0C);
}
