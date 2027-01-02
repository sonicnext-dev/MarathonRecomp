#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/MotionMgr.h>
#include <Sonicteam/SoX/IResource2.h>

namespace Sonicteam::SoX::Graphics
{
    class Motion : public IResource2<Motion, MotionMgr>
    {
    public:
        be<float> m_Field64;
        be<float> m_Field68;
        be<float> m_Field6C;
    };

    MARATHON_ASSERT_OFFSETOF(Motion, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(Motion, m_Field68, 0x68);
    MARATHON_ASSERT_OFFSETOF(Motion, m_Field6C, 0x6C);
    MARATHON_ASSERT_SIZEOF(Motion, 0x70);
}
