#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameBufferObject.h>
#include <Sonicteam/SoX/Graphics/Surface.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class Capture : public MyRenderProcess
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<SoX::Graphics::Surface> m_spFrameBufferHDR;
        MARATHON_INSERT_PADDING(0x14);
        SoX::RefSharedPointer<SoX::Graphics::FrameBufferObject> m_spFrameBufferObjectA;
        MARATHON_INSERT_PADDING(0x10);
        SoX::RefSharedPointer<SoX::Graphics::FrameBufferObject> m_spFrameBufferObjectB;
    };

    MARATHON_ASSERT_OFFSETOF(Capture, m_spFrameBufferHDR, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Capture, m_spFrameBufferObjectA, 0x54);
    MARATHON_ASSERT_OFFSETOF(Capture, m_spFrameBufferObjectB, 0x68);
    MARATHON_ASSERT_SIZEOF(Capture, 0x6C);
}
