#pragma once

#include <Marathon.inl>

namespace Sonicteam
{
    class DocState
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(DocState, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(DocState, 0x04);
}
