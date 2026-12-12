#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>
#include <Sonicteam/MyTexture.h>

namespace Sonicteam::RenderAction
{
    class SetReflectionTextures : public MyRenderProcess
    {
    public:
        uint8_t m_Field38;
        SoX::RefSharedPointer<MyTexture> m_spReflectionTexture;
    };

    MARATHON_ASSERT_OFFSETOF(SetReflectionTextures, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(SetReflectionTextures, m_spReflectionTexture, 0x3C);
    MARATHON_ASSERT_SIZEOF(SetReflectionTextures, 0x40);
}
