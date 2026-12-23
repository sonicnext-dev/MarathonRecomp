#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Message.h>

namespace Sonicteam::Message
{
    struct MsgSelectCursor : SoX::Message<0x10002>
    {
        be<uint32_t> PeripheralID{};
        bool IsSelected{};

        MsgSelectCursor(const uint32_t in_peripheralId, const bool in_isSelected = true)
            : PeripheralID(in_peripheralId), IsSelected(in_isSelected) {}
    };

    MARATHON_ASSERT_OFFSETOF(MsgSelectCursor, PeripheralID, 0x04);
    MARATHON_ASSERT_OFFSETOF(MsgSelectCursor, IsSelected, 0x08);
    MARATHON_ASSERT_SIZEOF(MsgSelectCursor, 0x0C);
}
