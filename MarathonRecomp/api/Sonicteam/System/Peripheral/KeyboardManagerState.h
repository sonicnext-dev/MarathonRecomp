#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/KeyboardState.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/System/Peripheral/IKeyboardManagerImp.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam::System::Peripheral
{
    class KeyboardManagerState : public Singleton<KeyboardManagerState, 0x82D37B60, CreateStatic<KeyboardManagerState, 0x824A9280>>
    {
    public:
        SoX::Array<SoX::Input::KeyboardState, 2> m_States;
        xpointer<IKeyboardManagerImp> m_pManager;
    };

    MARATHON_ASSERT_OFFSETOF(KeyboardManagerState, m_States, 0x00);
    MARATHON_ASSERT_OFFSETOF(KeyboardManagerState, m_pManager, 0x60);
    MARATHON_ASSERT_SIZEOF(KeyboardManagerState, 0x64);
}
