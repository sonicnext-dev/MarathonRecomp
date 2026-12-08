#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player
{
    class IStepablePost
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IStepablePost, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IStepablePost, 0x04);
}
