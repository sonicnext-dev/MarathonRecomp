#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ShaderParameter.h>

namespace Sonicteam::SoX::Graphics
{
    class ShaderParameterFXL : public ShaderParameter
    {
    public:
        be<uint32_t> m_Parameter;
    };

    MARATHON_ASSERT_OFFSETOF(ShaderParameterFXL, m_Parameter, 0x08);
    MARATHON_ASSERT_SIZEOF(ShaderParameterFXL, 0x0C);
}
