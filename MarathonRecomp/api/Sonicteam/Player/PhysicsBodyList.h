#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/SoX/Physics/EntityRef.h>
#include <stdx/vector.h>

namespace Sonicteam::Player
{
    class PhysicsBodyList : public IPlugIn, public stdx::vector<SoX::Physics::EntityRef>
    {
    public:
        be<uint32_t> m_ActorID;
    };

    MARATHON_ASSERT_OFFSETOF(PhysicsBodyList, m_ActorID, 0x30);
    MARATHON_ASSERT_SIZEOF(PhysicsBodyList, 0x34);
}
