#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/PackageModel/AnimationCB.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/LuaSystem.h>
#include <stdx/set.h>

namespace Sonicteam::Player
{
    class AnimationScript
    {
    public:
        SoX::RefSharedPointer<LuaSystem> m_spLuaSystem;
        stdx::set<SoX::RefSharedPointer<PackageModel::AnimationCB>> m_Animations;
        be<uint32_t> m_Field10;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationScript, m_spLuaSystem, 0x00);
    MARATHON_ASSERT_OFFSETOF(AnimationScript, m_Animations, 0x04);
    MARATHON_ASSERT_OFFSETOF(AnimationScript, m_Field10, 0x10);
    MARATHON_ASSERT_SIZEOF(AnimationScript, 0x14);
}
