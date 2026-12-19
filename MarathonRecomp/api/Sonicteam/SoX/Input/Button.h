#pragma once

namespace Sonicteam::SoX::Input
{
    enum Button : uint32_t
    {
        Button_None = (0 << 0),
        Button_South = (1 << 0),
        Button_East = (1 << 1),
        Button_West = (1 << 3),
        Button_North = (1 << 4),
        Button_DPadUp = (1 << 6),
        Button_DPadDown = (1 << 7),
        Button_DPadLeft = (1 << 8),
        Button_DPadRight = (1 << 9),
        Button_Start = (1 << 10),
        Button_Select = (1 << 11),
        Button_LeftShoulder = (1 << 12),
        Button_RightShoulder = (1 << 13),
        Button_LeftTrigger = (1 << 14),
        Button_RightTrigger = (1 << 15),
        Button_LeftStick = (1 << 16),
        Button_RightStick = (1 << 17)
    };
}
