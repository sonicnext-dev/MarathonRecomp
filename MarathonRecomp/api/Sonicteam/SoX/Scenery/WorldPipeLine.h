#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Scenery
{
    template <typename T>
    class WorldPipeLine : public RefCountObject
    {
    public:
        xpointer<void> m_Field08;
    };

    MARATHON_ASSERT_OFFSETOF(WorldPipeLine<void>, m_Field08, 0x08);
    MARATHON_ASSERT_SIZEOF(WorldPipeLine<void>, 0x0C);
}
