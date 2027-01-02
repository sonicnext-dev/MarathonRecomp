#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Message.h>
#include <Sonicteam/MenuCursorDirection.h>

namespace Sonicteam::Message
{
    struct MsgMoveCursor : SoX::Message<0x10001>
    {
        be<MenuCursorDirection> Direction{};
        bool Field08{};

        MsgMoveCursor(const MenuCursorDirection in_direction = MenuCursorDirection_Down)
            : Direction(in_direction) {}
    };

    MARATHON_ASSERT_OFFSETOF(MsgMoveCursor, Direction, 0x04);
    MARATHON_ASSERT_OFFSETOF(MsgMoveCursor, Field08, 0x08);
    MARATHON_ASSERT_SIZEOF(MsgMoveCursor, 0x0C);
}
