#pragma once

#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to a peripheral that it was detached from an observer.
    /// 
    class MsgPeripheralDetached : public Message<MsgPeripheralDetached> {};
}
