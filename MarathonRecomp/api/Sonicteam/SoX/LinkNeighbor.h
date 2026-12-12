#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX
{
    template <typename T>
    class LinkNeighbor
    {
    public:
        xpointer<T> m_pPrev;
        xpointer<T> m_pNext;
    };

    MARATHON_ASSERT_OFFSETOF(LinkNeighbor<void>, m_pPrev, 0x00);
    MARATHON_ASSERT_OFFSETOF(LinkNeighbor<void>, m_pNext, 0x04);
    MARATHON_ASSERT_SIZEOF(LinkNeighbor<void>, 0x08);
}
