#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/LandCollisionMgr.h>

namespace Sonicteam::SoX::Physics
{
    class LandCollisionInfo : public IResource2<LandCollisionInfo, LandCollisionMgr> {};

    MARATHON_ASSERT_SIZEOF(LandCollisionInfo, 0x64);
}
