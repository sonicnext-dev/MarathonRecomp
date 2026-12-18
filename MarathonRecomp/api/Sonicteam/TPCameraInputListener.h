#pragma once

#include <Marathon.inl>
#include <Sonicteam/ActorInputListener.h>

namespace Sonicteam
{
    class TPCameraInputListener : public ActorInputListener
    {
    public:
        bool m_InvertY;
    };

    MARATHON_ASSERT_OFFSETOF(TPCameraInputListener, m_InvertY, 0x08);
    MARATHON_ASSERT_SIZEOF(TPCameraInputListener, 0x0C);
}
