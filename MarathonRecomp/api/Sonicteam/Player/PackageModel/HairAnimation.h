#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/PackageModel/IAnimation.h>
#include <Sonicteam/Player/HairHierarchy.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player::PackageModel
{
    class HairAnimation : public IAnimation
    {
    public:
        SoX::RefSharedPointer<HairHierarchy> m_spHairHierarchy;
    };

    MARATHON_ASSERT_OFFSETOF(HairAnimation, m_spHairHierarchy, 0x04);
    MARATHON_ASSERT_SIZEOF(HairAnimation, 0x08);
}
