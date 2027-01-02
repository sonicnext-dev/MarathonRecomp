#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <Sonicteam/MenuCursorDirection.h>
#include <Sonicteam/MenuListener.h>

namespace Sonicteam
{
    class MenuListenerTask : public SoX::Engine::Task
    {
    public:
        xpointer<SoX::MessageReceiver> m_pMessageReceiver;
        boost::shared_ptr<MenuListener> m_spMenuListener;
        be<MenuCursorDirection> m_CursorDirection;
        bool m_IsSelectedMessageReceived;
        bool m_IsSelected;
        be<uint32_t> m_SelectedPeripheralID;
    };

    MARATHON_ASSERT_OFFSETOF(MenuListenerTask, m_pMessageReceiver, 0x4C);
    MARATHON_ASSERT_OFFSETOF(MenuListenerTask, m_spMenuListener, 0x50);
    MARATHON_ASSERT_OFFSETOF(MenuListenerTask, m_CursorDirection, 0x58);
    MARATHON_ASSERT_OFFSETOF(MenuListenerTask, m_IsSelectedMessageReceived, 0x5C);
    MARATHON_ASSERT_OFFSETOF(MenuListenerTask, m_IsSelected, 0x5D);
    MARATHON_ASSERT_OFFSETOF(MenuListenerTask, m_SelectedPeripheralID, 0x60);
    MARATHON_ASSERT_SIZEOF(MenuListenerTask, 0x64);
}
