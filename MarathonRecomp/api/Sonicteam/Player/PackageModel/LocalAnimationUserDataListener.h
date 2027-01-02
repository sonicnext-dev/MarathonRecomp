#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/AnimationUserDataListener.h>

namespace Sonicteam::Player::PackageModel
{
    class LocalAnimationUserDataListener : public SoX::Graphics::AnimationUserDataListener
    {
    public:
        MARATHON_INSERT_PADDING(0x0C); // boost::function
    };

    MARATHON_ASSERT_SIZEOF(LocalAnimationUserDataListener, 0x14);
}
