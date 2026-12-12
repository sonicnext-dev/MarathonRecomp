#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameBufferObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class SetFrameBufferObject : public MyRenderProcess
    {
    public:
        SoX::RefSharedPointer<SoX::Graphics::FrameBufferObject> m_spFrameBufferObject;
        MARATHON_INSERT_PADDING(0x04);
        bool m_Once;
        bool m_Postprocess;
    };

    MARATHON_ASSERT_OFFSETOF(SetFrameBufferObject, m_spFrameBufferObject, 0x38);
    MARATHON_ASSERT_OFFSETOF(SetFrameBufferObject, m_Once, 0x40);
    MARATHON_ASSERT_OFFSETOF(SetFrameBufferObject, m_Postprocess, 0x41);
    MARATHON_ASSERT_SIZEOF(SetFrameBufferObject, 0x44);
}
