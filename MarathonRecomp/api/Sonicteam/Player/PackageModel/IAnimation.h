#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player::PackageModel
{
    class IAnimation
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IAnimation, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IAnimation, 0x04);
}
