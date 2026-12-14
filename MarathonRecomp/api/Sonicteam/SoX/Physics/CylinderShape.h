#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Shape.h>

namespace Sonicteam::SoX::Physics
{
    class CylinderShape : public Shape
    {
    public:
        be<float> m_Radius;
        be<float> m_Height;
    };

    MARATHON_ASSERT_OFFSETOF(CylinderShape, m_Radius, 0x10);
    MARATHON_ASSERT_OFFSETOF(CylinderShape, m_Height, 0x14);
    MARATHON_ASSERT_SIZEOF(CylinderShape, 0x18);
}
