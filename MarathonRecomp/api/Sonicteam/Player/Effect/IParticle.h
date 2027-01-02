#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player::Effect
{
    class IParticle
    {
    public:
        xpointer<void> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IParticle, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IParticle, 0x04);
}
