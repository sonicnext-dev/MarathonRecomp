#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameBufferObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class Resolve : public MyRenderProcess
    {
    public:
        MARATHON_INSERT_PADDING(0x08);
        SoX::RefSharedPointer<SoX::Graphics::FrameBufferObject> m_spFrameBufferObject;
    };

    MARATHON_ASSERT_OFFSETOF(Resolve, m_spFrameBufferObject, 0x40);
    MARATHON_ASSERT_SIZEOF(Resolve, 0x44);
}
