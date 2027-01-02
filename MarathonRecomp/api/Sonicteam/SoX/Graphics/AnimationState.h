#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX::Graphics
{
    struct AnimationState
    {
        enum AnimationFlags : uint32_t
        {
            AnimationFlags_None = (0 << 0),
            AnimationFlags_Rotate90 = (1 << 1)
        };

        be<uint32_t> ID;
        be<uint32_t> Field04;
        be<AnimationFlags> Flags;
        be<float> IntroInterpSpeed;
        be<float> OutroInterpSpeed;
        be<uint32_t> NameIndex;
        be<uint32_t> Field18;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationState, ID, 0x00);
    MARATHON_ASSERT_OFFSETOF(AnimationState, Field04, 0x04);
    MARATHON_ASSERT_OFFSETOF(AnimationState, Flags, 0x08);
    MARATHON_ASSERT_OFFSETOF(AnimationState, IntroInterpSpeed, 0x0C);
    MARATHON_ASSERT_OFFSETOF(AnimationState, OutroInterpSpeed, 0x10);
    MARATHON_ASSERT_OFFSETOF(AnimationState, NameIndex, 0x14);
    MARATHON_ASSERT_OFFSETOF(AnimationState, Field18, 0x18);
    MARATHON_ASSERT_SIZEOF(AnimationState, 0x1C);
}
