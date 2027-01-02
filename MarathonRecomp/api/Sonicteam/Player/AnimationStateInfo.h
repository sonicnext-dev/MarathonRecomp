#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/AnimationBinding.h>
#include <Sonicteam/SoX/Graphics/AnimationState.h>
#include <Sonicteam/SoX/MoveArray.h>

namespace Sonicteam::Player
{
    struct AnimationStateInfo
    {
        SoX::MoveArray<xpointer<const char>> BodyAnimationNames;
        SoX::MoveArray<SoX::Graphics::AnimationState> BodyAnimationStates;
        be<uint32_t> BodyAnimationStateCount;

        SoX::MoveArray<xpointer<const char>> FaceAnimationNames;
        SoX::MoveArray<SoX::Graphics::AnimationState> FaceAnimationStates;
        be<uint32_t> FaceAnimationStateCount;

        SoX::MoveArray<Player::AnimationBinding> AnimationBindings;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, BodyAnimationNames, 0x00);
    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, BodyAnimationStates, 0x08);
    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, BodyAnimationStateCount, 0x10);
    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, FaceAnimationNames, 0x14);
    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, FaceAnimationStates, 0x1C);
    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, FaceAnimationStateCount, 0x24);
    MARATHON_ASSERT_OFFSETOF(AnimationStateInfo, AnimationBindings, 0x28);
    MARATHON_ASSERT_SIZEOF(AnimationStateInfo, 0x30);
}
