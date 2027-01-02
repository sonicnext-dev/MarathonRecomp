#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/AnimationCommon.h>

namespace Sonicteam
{
    class MyAnimation : public SoX::Graphics::AnimationCommon
    {
    public:
        be<uint32_t> m_Field80;
    };

    MARATHON_ASSERT_OFFSETOF(MyAnimation, m_Field80, 0x80);
    MARATHON_ASSERT_SIZEOF(MyAnimation, 0x84);
}
