#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Message.h>

namespace Sonicteam::Message::Player
{
    struct MsgSetModelScale : SoX::Message<0x13017>
    {
        be<float> Scale{};

        MsgSetModelScale(const float in_scale = 1.0f)
            : Scale(in_scale) {}
    };

    MARATHON_ASSERT_OFFSETOF(MsgSetModelScale, Scale, 0x04);
    MARATHON_ASSERT_SIZEOF(MsgSetModelScale, 0x08);
}
