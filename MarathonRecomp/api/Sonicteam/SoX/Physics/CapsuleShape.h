#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Shape.h>

namespace Sonicteam::SoX::Physics
{
    class CapsuleShape : public Shape
    {
    public:
        be<float> m_Radius;
        be<float> m_Height;
    };

    MARATHON_ASSERT_OFFSETOF(CapsuleShape, m_Radius, 0x10);
    MARATHON_ASSERT_OFFSETOF(CapsuleShape, m_Height, 0x14);
    MARATHON_ASSERT_SIZEOF(CapsuleShape, 0x18);
}
