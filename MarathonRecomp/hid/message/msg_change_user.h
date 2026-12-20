#pragma once

#include <message.h>

namespace HID
{
    class MsgChangeUser : public Message<MsgChangeUser>
    {
    public:
        uint32_t OldUserID{};
        uint32_t NewUserID{};

        MsgChangeUser(const uint32_t in_oldUserId, const uint32_t in_newUserId)
            : OldUserID(in_oldUserId), NewUserID(in_newUserId) {}
    };
}
