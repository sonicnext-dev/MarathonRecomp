#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/PackageModel/IAnimation.h>
#include <Sonicteam/SoX/Graphics/AnimationHierarchyCommon.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player::PackageModel
{
    class Animation : public IAnimation
    {
    public:
        SoX::RefSharedPointer<SoX::Graphics::AnimationHierarchyCommon> m_spAnimationHierarchy;
        be<float> m_Field08;
        be<float> m_Field0C;
        be<uint32_t> m_Field10;
        be<float> m_Field14;
        be<float> m_Field18;
    };

    MARATHON_ASSERT_OFFSETOF(Animation, m_spAnimationHierarchy, 0x04);
    MARATHON_ASSERT_SIZEOF(Animation, 0x1C);
}
