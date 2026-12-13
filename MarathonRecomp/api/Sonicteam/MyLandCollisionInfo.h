#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Havok/LandCollisionInfoHavok.h>

namespace Sonicteam
{
    class MyLandCollisionInfo : public SoX::Physics::Havok::LandCollisionInfoHavok
    {
        MARATHON_INSERT_PADDING(0x0C);
    };

    MARATHON_ASSERT_SIZEOF(MyLandCollisionInfo, 0x70);
}
