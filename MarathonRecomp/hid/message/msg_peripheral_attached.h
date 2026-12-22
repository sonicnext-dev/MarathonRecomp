#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to a peripheral that it was attached to an observer.
    /// 
    class MsgPeripheralAttached : public Message<MsgPeripheralAttached> {};
}
