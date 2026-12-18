#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX::Input
{
    enum PadButton : uint32_t
    {
        PadButton_South = (1 << 0),
        PadButton_East = (1 << 1),
        PadButton_West = (1 << 3),
        PadButton_North = (1 << 4),
        PadButton_DPadUp = (1 << 6),
        PadButton_DPadDown = (1 << 7),
        PadButton_DPadLeft = (1 << 8),
        PadButton_DPadRight = (1 << 9),
        PadButton_Start = (1 << 10),
        PadButton_Back = (1 << 11),
        PadButton_LeftShoulder = (1 << 12),
        PadButton_RightShoulder = (1 << 13),
        PadButton_LeftTrigger = (1 << 14),
        PadButton_RightTrigger = (1 << 15),
        PadButton_LeftStick = (1 << 16),
        PadButton_RightStick = (1 << 17)
    };

    struct PadState
    {
        be<PadButton> Buttons;
        be<PadButton> ButtonsMask;
        be<PadButton> PressedButtons;
        be<PadButton> ReleasedButtons;
        be<float> LeftStickX;
        be<float> LeftStickY;
        be<short> LeftStickXRaw;
        be<short> LeftStickYRaw;
        be<float> RightStickX;
        be<float> RightStickY;
        be<short> RightStickXRaw;
        be<short> RightStickYRaw;

        bool IsDown(const PadButton buttons) const;
        bool IsPressed(const PadButton buttons) const;
        bool IsReleased(const PadButton buttons) const;
    };

    struct Manager
    {
        be<uint32_t> ID;
        MARATHON_INSERT_PADDING(0x0C);
        PadState PadState;
        MARATHON_INSERT_PADDING(0x28);
    };

    MARATHON_ASSERT_OFFSETOF(PadState, Buttons, 0x00);
    MARATHON_ASSERT_OFFSETOF(PadState, ButtonsMask, 0x04);
    MARATHON_ASSERT_OFFSETOF(PadState, PressedButtons, 0x08);
    MARATHON_ASSERT_OFFSETOF(PadState, ReleasedButtons, 0x0C);
    MARATHON_ASSERT_OFFSETOF(PadState, LeftStickX, 0x10);
    MARATHON_ASSERT_OFFSETOF(PadState, LeftStickY, 0x14);
    MARATHON_ASSERT_OFFSETOF(PadState, LeftStickXRaw, 0x18);
    MARATHON_ASSERT_OFFSETOF(PadState, LeftStickYRaw, 0x1A);
    MARATHON_ASSERT_OFFSETOF(PadState, RightStickX, 0x1C);
    MARATHON_ASSERT_OFFSETOF(PadState, RightStickY, 0x20);
    MARATHON_ASSERT_OFFSETOF(PadState, RightStickXRaw, 0x24);
    MARATHON_ASSERT_OFFSETOF(PadState, RightStickYRaw, 0x26);
    MARATHON_ASSERT_SIZEOF(PadState, 0x28);

    MARATHON_ASSERT_OFFSETOF(Manager, ID, 0x00);
    MARATHON_ASSERT_OFFSETOF(Manager, PadState, 0x10);
    MARATHON_ASSERT_SIZEOF(Manager, 0x60);
}

#include "Manager.inl"
