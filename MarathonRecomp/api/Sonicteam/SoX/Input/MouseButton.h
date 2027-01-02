#pragma once

namespace Sonicteam::SoX::Input
{
    enum MouseButton : uint8_t
    {
        MouseButton_None = (0 << 0),
        MouseButton_Left = (1 << 0),
        MouseButton_Right = (1 << 1)
    };
}
