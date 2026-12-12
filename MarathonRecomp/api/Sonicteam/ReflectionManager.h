#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam
{
    class ReflectionManager : public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP;
    };

    MARATHON_ASSERT_OFFSETOF(ReflectionManager, m_spFrameGP, 0x4C);
    MARATHON_ASSERT_SIZEOF(ReflectionManager, 0x50);
}
