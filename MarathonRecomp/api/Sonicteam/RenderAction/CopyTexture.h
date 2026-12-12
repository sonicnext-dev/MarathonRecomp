#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Texture.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class CopyTexture : public MyRenderProcess
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<SoX::Graphics::Texture> m_spTexture;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(CopyTexture, m_spTexture, 0x3C);
    MARATHON_ASSERT_SIZEOF(CopyTexture, 0x44);
}
