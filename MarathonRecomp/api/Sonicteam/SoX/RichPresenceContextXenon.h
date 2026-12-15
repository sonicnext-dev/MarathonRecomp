#pragma once

#include <Sonicteam/SoX/RichPresenceContext.h>

namespace Sonicteam::SoX
{
    enum RichPresenceContextXenon : uint32_t
    {
        RichPresenceContextXenon_GameState = RichPresenceContext_GameState,
        RichPresenceContextXenon_GameArea = RichPresenceContext_GameArea,
        RichPresenceContextXenon_GamePresence = 0x8001,
        RichPresenceContextXenon_GameType = 0x800A,
        RichPresenceContextXenon_GameMode = 0x800B
    };
}
