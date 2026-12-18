#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Thread.h>

namespace Sonicteam
{
    class StepableThread : public SoX::Thread
    {
    public:
        MARATHON_INSERT_PADDING(0x0C); // boost::function
        MARATHON_INSERT_PADDING(0x0C); // boost::function
        uint8_t m_Field58;
    };

    MARATHON_ASSERT_OFFSETOF(StepableThread, m_Field58, 0x58);
    MARATHON_ASSERT_SIZEOF(StepableThread, 0x5C);
}
