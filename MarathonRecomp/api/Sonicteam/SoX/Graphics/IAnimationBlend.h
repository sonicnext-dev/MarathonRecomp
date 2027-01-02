#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/IAnimation.h>

namespace Sonicteam::SoX::Graphics
{
    template <typename T = IAnimation>
    class IAnimationBlend
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IAnimationBlend<void>, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IAnimationBlend<void>, 0x04);
}
