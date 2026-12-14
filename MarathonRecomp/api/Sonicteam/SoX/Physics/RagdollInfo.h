#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/RagdollMgr.h>

namespace Sonicteam::SoX::Physics
{
    class RagdollInfo : public IResource2<RagdollInfo, RagdollMgr> {};

    MARATHON_ASSERT_SIZEOF(RagdollInfo, 0x64);
}
