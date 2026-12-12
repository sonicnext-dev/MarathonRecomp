#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>
#include <Sonicteam/MyTexture.h>

namespace Sonicteam::RenderAction
{
    class Rasterize : public MyRenderProcess
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<MyTexture> m_spTexture;
        uint8_t m_Field40;
    };

    MARATHON_ASSERT_OFFSETOF(Rasterize, m_spTexture, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Rasterize, m_Field40, 0x40);
    MARATHON_ASSERT_SIZEOF(Rasterize, 0x44);
}
