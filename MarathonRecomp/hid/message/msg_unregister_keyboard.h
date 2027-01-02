#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to the peripheral manager to unregister the keyboard and mouse.
    /// 
    class MsgUnregisterKeyboard : public Message<MsgUnregisterKeyboard> {};
}
