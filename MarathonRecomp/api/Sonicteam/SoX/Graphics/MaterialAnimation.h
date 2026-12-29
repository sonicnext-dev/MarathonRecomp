#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/MaterialAnimationMgr.h>
#include <Sonicteam/SoX/IResource2.h>

namespace Sonicteam::SoX::Graphics
{
    class MaterialAnimation : public IResource2<MaterialAnimation, MaterialAnimationMgr>
    {
    public:
        be<float> m_Field64;
        be<float> m_Field68;
        be<float> m_Field6C;
    };

    MARATHON_ASSERT_OFFSETOF(MaterialAnimation, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimation, m_Field68, 0x68);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimation, m_Field6C, 0x6C);
    MARATHON_ASSERT_SIZEOF(MaterialAnimation, 0x70);
}
