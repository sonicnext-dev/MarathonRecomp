#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager to set the specified user's
    /// primary peripheral to the keyboard and mouse, shifting all other peripherals
    /// to the right.
    /// 
    class MsgSetKeyboardUser : public Message<MsgSetKeyboardUser>
    {
    public:
        uint32_t UserID{};

        MsgSetKeyboardUser(const uint32_t in_userId) : UserID(in_userId) {}
    };
}
