#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/State.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/System/Peripheral/IManagerImp.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam::System::Peripheral
{
    class ManagerState : public Singleton<ManagerState, 0x82D36800, CreateStatic<ManagerState, 0x82169F30>>
    {
    public:
        SoX::Array<SoX::Input::State, 4> m_States;
        be<uint32_t> m_PeripheralCount;
        xpointer<IManagerImp> m_pManager;
    };

    MARATHON_ASSERT_OFFSETOF(ManagerState, m_States, 0x00);
    MARATHON_ASSERT_OFFSETOF(ManagerState, m_PeripheralCount, 0xB0);
    MARATHON_ASSERT_OFFSETOF(ManagerState, m_pManager, 0xB4);
    MARATHON_ASSERT_SIZEOF(ManagerState, 0xB8);
}
