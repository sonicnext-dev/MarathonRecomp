#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/LightAnimationCommon.h>

namespace Sonicteam
{
    class MyLightAnimation : public SoX::Graphics::LightAnimationCommon {};

    MARATHON_ASSERT_SIZEOF(MyLightAnimation, 0xF0);
}
