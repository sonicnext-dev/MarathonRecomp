#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager and its users that a user is changing slot.
    /// 
    class MsgChangeUser : public Message<MsgChangeUser>
    {
    public:
        uint32_t OldUserID{};
        uint32_t NewUserID{};

        MsgChangeUser(const uint32_t in_oldUserId, const uint32_t in_newUserId)
            : OldUserID(in_oldUserId), NewUserID(in_newUserId) {}
    };
}
