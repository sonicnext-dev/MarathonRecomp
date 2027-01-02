#pragma once

#include <Marathon.h>
#include <message.h>

namespace HID
{
    /// 
    /// A message that signals to a peripheral to set its LED colour to the specified colour.
    /// 
    class MsgSetLED : public Message<MsgSetLED>
    {
    public:
        Sonicteam::SoX::RGBA8 Color{};

        MsgSetLED(const uint8_t in_r, const uint8_t in_g, const uint8_t in_b, const uint8_t in_a = 255)
            : Color({ in_r, in_g, in_b, in_a }) {}

        MsgSetLED(const Sonicteam::SoX::RGBA8& in_rColor)
            : Color(in_rColor) {}
    };
}
