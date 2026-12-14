#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Shape.h>

namespace Sonicteam::SoX::Physics
{
    class SphereShape : public Shape
    {
    public:
        be<float> m_Radius;
    };

    MARATHON_ASSERT_OFFSETOF(SphereShape, m_Radius, 0x10);
    MARATHON_ASSERT_SIZEOF(SphereShape, 0x14);
}
