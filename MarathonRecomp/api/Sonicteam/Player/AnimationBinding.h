#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player
{
    struct AnimationBinding
    {
        be<uint32_t> BodyAnimationID;
        be<uint32_t> FaceAnimationID;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationBinding, BodyAnimationID, 0x00);
    MARATHON_ASSERT_OFFSETOF(AnimationBinding, FaceAnimationID, 0x04);
    MARATHON_ASSERT_SIZEOF(AnimationBinding, 0x08);
}
