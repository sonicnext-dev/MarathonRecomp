#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/MouseButton.h>
#include <Sonicteam/SoX/Array.h>

namespace Sonicteam::SoX::Input
{
    struct MouseState
    {
        be<int> RelativeX;
        be<int> RelativeY;
        be<int> Scroll;
        MouseButton Buttons;
        MouseButton ButtonsMask;
        MARATHON_INSERT_PADDING(0x02);
        MouseButton RepeatedButtons;
        be<uint32_t> RepeatStartTime;
        be<uint32_t> RepeatDelay;
        be<uint32_t> Field1C;
        be<float> Field20;
        be<float> Field24;
        Array<uint8_t, 8> RepeatTimers;
        be<uint32_t> Field30;
        be<uint32_t> Field34;

        uint8_t GetRepeatTimer(const MouseButton in_button) const
        {
            const auto bitIndex = GetBitIndex(in_button);

            if (bitIndex < 0 || bitIndex >= RepeatTimers.Capacity())
                return 0;

            return RepeatTimers[bitIndex];
        }
    };

    MARATHON_ASSERT_OFFSETOF(MouseState, RelativeX, 0x00);
    MARATHON_ASSERT_OFFSETOF(MouseState, RelativeY, 0x04);
    MARATHON_ASSERT_OFFSETOF(MouseState, Scroll, 0x08);
    MARATHON_ASSERT_OFFSETOF(MouseState, Buttons, 0x0C);
    MARATHON_ASSERT_OFFSETOF(MouseState, ButtonsMask, 0x0D);
    MARATHON_ASSERT_OFFSETOF(MouseState, RepeatedButtons, 0x10);
    MARATHON_ASSERT_OFFSETOF(MouseState, RepeatStartTime, 0x14);
    MARATHON_ASSERT_OFFSETOF(MouseState, RepeatDelay, 0x18);
    MARATHON_ASSERT_OFFSETOF(MouseState, Field1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(MouseState, Field20, 0x20);
    MARATHON_ASSERT_OFFSETOF(MouseState, Field24, 0x24);
    MARATHON_ASSERT_OFFSETOF(MouseState, RepeatTimers, 0x28);
    MARATHON_ASSERT_OFFSETOF(MouseState, Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(MouseState, Field34, 0x34);
    MARATHON_ASSERT_SIZEOF(MouseState, 0x38);
}
