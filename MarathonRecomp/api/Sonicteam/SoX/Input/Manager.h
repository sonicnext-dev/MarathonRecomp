#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/Listener.h>
#include <Sonicteam/SoX/Input/State.h>
#include <Sonicteam/SoX/LinkedList.h>

namespace Sonicteam::SoX::Input
{
    class Manager
    {
    public:
        be<uint32_t> m_ID;
        LinkedList<Listener> m_Listeners;
        State m_State;
        be<uint32_t> m_Field3C;
        MARATHON_INSERT_PADDING(0x20);
    };

    MARATHON_ASSERT_OFFSETOF(Manager, m_ID, 0x00);
    MARATHON_ASSERT_OFFSETOF(Manager, m_Listeners, 0x04);
    MARATHON_ASSERT_OFFSETOF(Manager, m_State, 0x10);
    MARATHON_ASSERT_OFFSETOF(Manager, m_Field3C, 0x3C);
    MARATHON_ASSERT_SIZEOF(Manager, 0x60);
}
