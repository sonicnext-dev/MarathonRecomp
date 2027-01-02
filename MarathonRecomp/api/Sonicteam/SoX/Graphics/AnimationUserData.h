#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Graphics
{
    struct AnimationUserData : RefCountObject
    {
        be<uint32_t> Field08;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationUserData, Field08, 0x08);
    MARATHON_ASSERT_SIZEOF(AnimationUserData, 0x0C);
}
