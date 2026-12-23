#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to a mouse peripheral to start capturing the mouse cursor in the game window.
    /// 
    class MsgSetMouseCapture : public Message<MsgSetMouseCapture>
    {
    public:
        bool Enabled{};

        MsgSetMouseCapture(bool in_enabled) : Enabled(in_enabled) {}
    };
}
