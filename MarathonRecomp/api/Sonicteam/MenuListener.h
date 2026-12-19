#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Input/Button.h>
#include <Sonicteam/SoX/Input/Listener.h>
#include <Sonicteam/SoX/MessageReceiver.h>

namespace Sonicteam
{
    class MenuListener : public SoX::Input::Listener
    {
    public:
        xpointer<SoX::MessageReceiver> m_pMessageReceiver;
        xpointer<SoX::Engine::Doc> m_pDoc;
        be<SoX::Input::Button> m_AcceptButtons;
        be<SoX::Input::Button> m_DeclineButtons;
        be<SoX::Input::Button> m_Buttons;
        be<float> m_RepeatTime;
        be<float> m_RepeatDelay;
    };

    MARATHON_ASSERT_OFFSETOF(MenuListener, m_pMessageReceiver, 0x18);
    MARATHON_ASSERT_OFFSETOF(MenuListener, m_pDoc, 0x1C);
    MARATHON_ASSERT_OFFSETOF(MenuListener, m_AcceptButtons, 0x20);
    MARATHON_ASSERT_OFFSETOF(MenuListener, m_DeclineButtons, 0x24);
    MARATHON_ASSERT_OFFSETOF(MenuListener, m_Buttons, 0x28);
    MARATHON_ASSERT_OFFSETOF(MenuListener, m_RepeatTime, 0x2C);
    MARATHON_ASSERT_OFFSETOF(MenuListener, m_RepeatDelay, 0x30);
    MARATHON_ASSERT_SIZEOF(MenuListener, 0x34);
}
