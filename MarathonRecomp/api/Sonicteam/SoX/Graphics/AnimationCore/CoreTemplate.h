#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/AnimationCore/Core.h>

namespace Sonicteam::SoX::Graphics::AnimationCore
{
    template <typename T>
    class CoreTemplate : public Core {};

    MARATHON_ASSERT_SIZEOF(CoreTemplate<void>, 0x24);
}
