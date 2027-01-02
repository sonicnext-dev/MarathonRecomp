#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/PackageModel/IAnimation.h>

namespace Sonicteam::Player::PackageModel
{
    class InterpolateAnimation : public IAnimation
    {
    public:
        boost::shared_ptr<IAnimation> m_spSourceAnimation;
        boost::shared_ptr<IAnimation> m_spTargetAnimation;
        be<float> m_Field14;
        be<float> m_Duration;
        be<float> m_Time;
        be<float> m_Speed;
    };

    MARATHON_ASSERT_OFFSETOF(InterpolateAnimation, m_spSourceAnimation, 0x04);
    MARATHON_ASSERT_OFFSETOF(InterpolateAnimation, m_spTargetAnimation, 0x0C);
    MARATHON_ASSERT_OFFSETOF(InterpolateAnimation, m_Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(InterpolateAnimation, m_Duration, 0x18);
    MARATHON_ASSERT_OFFSETOF(InterpolateAnimation, m_Time, 0x1C);
    MARATHON_ASSERT_OFFSETOF(InterpolateAnimation, m_Speed, 0x20);
    MARATHON_ASSERT_SIZEOF(InterpolateAnimation, 0x24);
}
