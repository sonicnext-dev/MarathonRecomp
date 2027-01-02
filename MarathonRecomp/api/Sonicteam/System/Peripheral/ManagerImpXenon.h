#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/System/Peripheral/IManagerImp.h>

namespace Sonicteam::System::Peripheral
{
    class ManagerImpXenon : public IManagerImp
    {
    public:
        uint8_t m_Field04;
        MARATHON_INSERT_PADDING(0x50);
    };

    MARATHON_ASSERT_OFFSETOF(ManagerImpXenon, m_Field04, 0x04);
    MARATHON_ASSERT_SIZEOF(ManagerImpXenon, 0x58);
}
