#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Message.h>

namespace Sonicteam::Message::Mission
{
    // Sets a mission global flag (the counterpart of MsgGetGlobalFlag, message id 0x1E005).
    //
    // The field order is not the same as MsgGetGlobalFlag's: the game's SetGlobalFlag Lua C
    // function (0x82515600) builds the message buffer as { 0x1E005, value, flagId }, so the
    // value sits at 0x04 and the flag id at 0x08.
    struct MsgSetGlobalFlag : SoX::Message<0x1E005>
    {
        be<uint32_t> FlagValue{};
        be<uint32_t> FlagID{};

        explicit MsgSetGlobalFlag(const uint32_t in_flagId, const uint32_t in_flagValue)
            : FlagValue(in_flagValue), FlagID(in_flagId) {}
    };

    MARATHON_ASSERT_OFFSETOF(MsgSetGlobalFlag, FlagValue, 0x04);
    MARATHON_ASSERT_OFFSETOF(MsgSetGlobalFlag, FlagID, 0x08);
    MARATHON_ASSERT_SIZEOF(MsgSetGlobalFlag, 0x0C);
}
