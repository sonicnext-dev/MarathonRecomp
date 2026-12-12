#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ShaderCommon.h>

namespace Sonicteam
{
    class MyShaderCommon : public SoX::Graphics::ShaderCommon
    {
    public:
        be<uint32_t> m_Field28;
    };

    MARATHON_ASSERT_OFFSETOF(MyShaderCommon, m_Field28, 0x28);
    MARATHON_ASSERT_SIZEOF(MyShaderCommon, 0x2C);
}
