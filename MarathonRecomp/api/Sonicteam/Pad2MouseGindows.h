#pragma once

#include <Marathon.inl>
#include <Sonicteam/System/Peripheral/IMouseManagerImp.h>

namespace Sonicteam
{
    class Pad2MouseGindows : public System::Peripheral::IMouseManagerImp
    {
    public:
        be<uint32_t> m_PeripheralID;
    };

    MARATHON_ASSERT_OFFSETOF(Pad2MouseGindows, m_PeripheralID, 0x04);
    MARATHON_ASSERT_SIZEOF(Pad2MouseGindows, 0x08);
}
