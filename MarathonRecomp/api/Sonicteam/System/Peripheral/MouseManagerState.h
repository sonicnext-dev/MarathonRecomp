#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/MouseState.h>
#include <Sonicteam/System/Peripheral/IMouseManagerImp.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam::System::Peripheral
{
    class MouseManagerState : public Singleton<MouseManagerState, 0x82D3BCE8, CreateStatic<MouseManagerState, 0x825F0450>>
    {
    public:
        SoX::Input::MouseState m_State;
        xpointer<IMouseManagerImp> m_pManager;
    };

    MARATHON_ASSERT_OFFSETOF(MouseManagerState, m_State, 0x00);
    MARATHON_ASSERT_OFFSETOF(MouseManagerState, m_pManager, 0x38);
    MARATHON_ASSERT_SIZEOF(MouseManagerState, 0x3C);
}
