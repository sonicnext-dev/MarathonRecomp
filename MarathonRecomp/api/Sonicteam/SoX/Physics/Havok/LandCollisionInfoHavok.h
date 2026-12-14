#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/LandCollisionInfo.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class LandCollisionInfoHavok : public LandCollisionInfo {};

    MARATHON_ASSERT_SIZEOF(LandCollisionInfoHavok, 0x64);
}
