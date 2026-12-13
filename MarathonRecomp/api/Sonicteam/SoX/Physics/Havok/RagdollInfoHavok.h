#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/RagdollInfo.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class RagdollInfoHavok : public RagdollInfo
    {
    public:
        MARATHON_INSERT_PADDING(0x2C);
    };

    MARATHON_ASSERT_SIZEOF(RagdollInfoHavok, 0x90);
}
