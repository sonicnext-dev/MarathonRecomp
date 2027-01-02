#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager to set the specified peripheral
    /// to use the specified user ID.
    /// 
    class MsgSetGamepadUser : public Message<MsgSetGamepadUser>
    {
    public:
        uint32_t UserID{};
        uint32_t PeripheralID{};

        MsgSetGamepadUser(const uint32_t in_userId, const uint32_t in_peripheralId)
            : UserID(in_userId), PeripheralID(in_peripheralId) {}
    };
}
