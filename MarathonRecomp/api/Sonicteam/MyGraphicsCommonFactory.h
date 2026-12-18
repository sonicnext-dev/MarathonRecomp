#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Common/Factory.h>
#include <Sonicteam/SoX/Graphics/ShaderParameterFXL.h>
#include <Sonicteam/SoX/Graphics/TechniqueFXL.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyGraphicsDevice.h>

namespace Sonicteam
{
    class MyGraphicsCommonFactory : public SoX::Graphics::Common::Factory
    {
    public:
        xpointer<MyGraphicsDevice> m_pGraphicsDevice;
        SoX::RefSharedPointer<SoX::Graphics::TechniqueFXL> m_spPrimitiveTechnique;
        SoX::Array<SoX::RefSharedPointer<SoX::Graphics::ShaderParameterFXL>, 21> m_PrimitiveShaderParameters;
    };

    MARATHON_ASSERT_OFFSETOF(MyGraphicsCommonFactory, m_pGraphicsDevice, 0x04);
    MARATHON_ASSERT_OFFSETOF(MyGraphicsCommonFactory, m_spPrimitiveTechnique, 0x08);
    MARATHON_ASSERT_OFFSETOF(MyGraphicsCommonFactory, m_PrimitiveShaderParameters, 0x0C);
    MARATHON_ASSERT_SIZEOF(MyGraphicsCommonFactory, 0x60);
}
