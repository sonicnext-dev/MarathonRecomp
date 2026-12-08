#pragma once

namespace Sonicteam::Player
{
    enum CommonContextIFFlags : uint32_t
    {
        // The player is performing a chain jump.
        CommonContextIFFlags_ChainJump = (1 << 5),

        // The player's inputs are locked.
        CommonContextIFFlags_OutOfControl = (1 << 8)
    };
}
