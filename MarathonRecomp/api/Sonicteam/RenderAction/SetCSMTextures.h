#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Texture.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class SetCSMTextures : public MyRenderProcess
    {
    public:
        uint8_t m_Field38;
        SoX::RefSharedPointer<SoX::Graphics::Texture> m_spCSMTexture;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(SetCSMTextures, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(SetCSMTextures, m_spCSMTexture, 0x3C);
    MARATHON_ASSERT_SIZEOF(SetCSMTextures, 0x44);
}
