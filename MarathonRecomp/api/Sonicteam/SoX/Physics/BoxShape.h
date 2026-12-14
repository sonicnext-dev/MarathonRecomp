#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Shape.h>

namespace Sonicteam::SoX::Physics
{
    class BoxShape : public Shape
    {
    public:
        be<float> m_Width;
        be<float> m_Height;
        be<float> m_Length;
    };

    MARATHON_ASSERT_OFFSETOF(BoxShape, m_Width, 0x10);
    MARATHON_ASSERT_OFFSETOF(BoxShape, m_Height, 0x14);
    MARATHON_ASSERT_OFFSETOF(BoxShape, m_Length, 0x18);
    MARATHON_ASSERT_SIZEOF(BoxShape, 0x1C);
}
