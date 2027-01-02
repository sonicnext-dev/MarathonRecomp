#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager to register the keyboard
    /// and mouse to the specified user.
    /// 
    class MsgRegisterKeyboard : public Message<MsgRegisterKeyboard>
    {
    public:
        uint32_t UserID{};

        MsgRegisterKeyboard(const uint32_t in_userId) : UserID(in_userId) {}
    };
}
