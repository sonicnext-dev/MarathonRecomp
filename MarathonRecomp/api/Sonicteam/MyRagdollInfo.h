#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Havok/RagdollInfoHavok.h>

namespace Sonicteam
{
    class MyRagdollInfo : public SoX::Physics::Havok::RagdollInfoHavok {};

    MARATHON_ASSERT_SIZEOF(MyRagdollInfo, 0x90);
}
