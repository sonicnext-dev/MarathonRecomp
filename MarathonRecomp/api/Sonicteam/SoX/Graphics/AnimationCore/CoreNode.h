#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/AnimationCore/Core.h>

namespace Sonicteam::SoX::Graphics::AnimationCore
{
    class CoreNode : public Core {};

    MARATHON_ASSERT_SIZEOF(CoreNode, 0x24);
}
