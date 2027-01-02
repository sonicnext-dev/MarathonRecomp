#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager to pop all gamepads
    /// from the specified user, shifting them to the left across all users.
    /// 
    class MsgPopGamepads : public Message<MsgPopGamepads>
    {
    public:
        uint32_t UserID{};

        MsgPopGamepads(const uint32_t in_userId) : UserID(in_userId) {}
    };
}
