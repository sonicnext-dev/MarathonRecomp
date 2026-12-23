#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/Button.h>

namespace Sonicteam::SoX::Input
{
    struct State
    {
        be<Button> Buttons;
        be<Button> ButtonsMask;
        be<Button> PressedButtons;
        be<Button> ReleasedButtons;
        be<float> LeftStickX;
        be<float> LeftStickY;
        be<int16_t> LeftStickXRaw;
        be<int16_t> LeftStickYRaw;
        be<float> RightStickX;
        be<float> RightStickY;
        be<int16_t> RightStickXRaw;
        be<int16_t> RightStickYRaw;
        be<uint32_t> Field28;

        bool IsDown(const Button in_buttons) const
        {
            return (Buttons & in_buttons) == in_buttons;
        }

        bool IsPressed(const Button in_buttons) const
        {
            return (PressedButtons & in_buttons) == in_buttons;
        }

        bool IsReleased(const Button in_buttons) const
        {
            return (ReleasedButtons & in_buttons) == in_buttons;
        }

        bool IsActive() const
        {
            return Buttons != 0 ||
                   LeftStickX != 0.0f || LeftStickY != 0.0f ||
                   RightStickX != 0.0f || RightStickY != 0.0f;
        }
    };

    MARATHON_ASSERT_OFFSETOF(State, Buttons, 0x00);
    MARATHON_ASSERT_OFFSETOF(State, ButtonsMask, 0x04);
    MARATHON_ASSERT_OFFSETOF(State, PressedButtons, 0x08);
    MARATHON_ASSERT_OFFSETOF(State, ReleasedButtons, 0x0C);
    MARATHON_ASSERT_OFFSETOF(State, LeftStickX, 0x10);
    MARATHON_ASSERT_OFFSETOF(State, LeftStickY, 0x14);
    MARATHON_ASSERT_OFFSETOF(State, LeftStickXRaw, 0x18);
    MARATHON_ASSERT_OFFSETOF(State, LeftStickYRaw, 0x1A);
    MARATHON_ASSERT_OFFSETOF(State, RightStickX, 0x1C);
    MARATHON_ASSERT_OFFSETOF(State, RightStickY, 0x20);
    MARATHON_ASSERT_OFFSETOF(State, RightStickXRaw, 0x24);
    MARATHON_ASSERT_OFFSETOF(State, RightStickYRaw, 0x26);
    MARATHON_ASSERT_OFFSETOF(State, Field28, 0x28);
    MARATHON_ASSERT_SIZEOF(State, 0x2C);
}
