#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Message.h>

namespace Sonicteam::Message
{
    struct MsgMoveCursor : SoX::Message<0x10001>
    {
        enum CursorDirection
        {
            CursorDirection_Up,
            CursorDirection_Right = 90,
            CursorDirection_Down = 180,
            CursorDirection_Left = 270
        };

        be<CursorDirection> Direction{};
        bool Field08{};

        MsgMoveCursor(const CursorDirection in_direction = CursorDirection_Down)
            : Direction(in_direction) {}
    };

    MARATHON_ASSERT_OFFSETOF(MsgMoveCursor, Direction, 0x04);
    MARATHON_ASSERT_OFFSETOF(MsgMoveCursor, Field08, 0x08);
    MARATHON_ASSERT_SIZEOF(MsgMoveCursor, 0x0C);
}
