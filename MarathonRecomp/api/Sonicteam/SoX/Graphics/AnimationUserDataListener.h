#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Graphics
{
    class AnimationUserDataListener : public RefCountObject {};

    MARATHON_ASSERT_SIZEOF(AnimationUserDataListener, 0x08);
}
