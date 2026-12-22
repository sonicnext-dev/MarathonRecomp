#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager to push all gamepads
    /// from the specified user, shifting them to the right across all users.
    /// 
    class MsgPushGamepads : public Message<MsgPushGamepads>
    {
    public:
        uint32_t UserID{};

        MsgPushGamepads(const uint32_t in_userId) : UserID(in_userId) {}
    };
}
