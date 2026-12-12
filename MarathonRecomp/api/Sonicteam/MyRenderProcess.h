#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/RenderProcess.h>
#include <Sonicteam/MyGraphicsDevice.h>

namespace Sonicteam
{
    class MyRenderProcess : public SoX::Engine::RenderProcess
    {
    public:
        xpointer<DocMarathonState> m_pDocMarathonState;
        xpointer<MyGraphicsDevice> m_pGraphicsDevice;
    };

    MARATHON_ASSERT_SIZEOF(MyRenderProcess, 0x38);
    MARATHON_ASSERT_OFFSETOF(MyRenderProcess, m_pDocMarathonState, 0x30);
    MARATHON_ASSERT_OFFSETOF(MyRenderProcess, m_pGraphicsDevice, 0x34);
}
