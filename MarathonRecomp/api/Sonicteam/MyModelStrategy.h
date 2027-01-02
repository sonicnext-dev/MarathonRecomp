#pragma once

#include <Marathon.inl>

namespace Sonicteam
{
    class MyModelStrategy
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(MyModelStrategy, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(MyModelStrategy, 0x04);
}
