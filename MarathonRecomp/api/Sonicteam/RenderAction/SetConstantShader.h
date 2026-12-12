#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ShaderCommon.h>
#include <Sonicteam/SoX/Scenery/WorldType.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class SetConstantShader : public MyRenderProcess
    {
    public:
        be<SoX::Scenery::WorldType> m_WorldType;
        SoX::RefSharedPointer<SoX::Graphics::ShaderCommon> m_spShaderCommon;
    };

    MARATHON_ASSERT_OFFSETOF(SetConstantShader, m_WorldType, 0x38);
    MARATHON_ASSERT_OFFSETOF(SetConstantShader, m_spShaderCommon, 0x3C);
    MARATHON_ASSERT_SIZEOF(SetConstantShader, 0x40);
}
