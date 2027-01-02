#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player
{
    class IImportAnimation
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IImportAnimation, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IImportAnimation, 0x04);
}
