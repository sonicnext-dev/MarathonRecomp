#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/AnimationUserData.h>

namespace Sonicteam::Player::PackageModel
{
    struct AnimationCB : SoX::Graphics::AnimationUserData
    {
        enum AnimationType : uint32_t
        {
            AnimationType_Sound,
            AnimationType_Model,
            AnimationType_ModelSystem
        };

        be<AnimationType> Type;
        be<uint32_t> Value;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationCB, Type, 0x0C);
    MARATHON_ASSERT_OFFSETOF(AnimationCB, Value, 0x10);
    MARATHON_ASSERT_SIZEOF(AnimationCB, 0x14);
}
