#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/MaterialAnimationCommon.h>

namespace Sonicteam
{
    class MyMaterialAnimation : public SoX::Graphics::MaterialAnimationCommon {};

    MARATHON_ASSERT_SIZEOF(MyMaterialAnimation, 0x78);
}
