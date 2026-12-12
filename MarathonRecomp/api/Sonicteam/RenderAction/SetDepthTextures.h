#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>
#include <Sonicteam/MyTexture.h>

namespace Sonicteam::RenderAction
{
    class SetDepthTextures : public MyRenderProcess
    {
    public:
        uint8_t m_Field38;
        SoX::RefSharedPointer<MyTexture> m_spDepthTexture;
    };

    MARATHON_ASSERT_OFFSETOF(SetDepthTextures, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(SetDepthTextures, m_spDepthTexture, 0x3C);
    MARATHON_ASSERT_SIZEOF(SetDepthTextures, 0x40);
}
