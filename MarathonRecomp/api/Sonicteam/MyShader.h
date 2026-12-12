#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ShaderFXL.h>

namespace Sonicteam
{
    class MyShader : public SoX::Graphics::ShaderFXL {};

    MARATHON_ASSERT_SIZEOF(MyShader, 0xB0);
}
