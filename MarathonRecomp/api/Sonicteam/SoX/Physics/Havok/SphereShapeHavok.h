#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/SphereShape.h>
#include <Sonicteam/SoX/Physics/Havok/ShapeHavok.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class SphereShapeHavok : public SphereShape, public ShapeHavok
    {
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_SIZEOF(SphereShapeHavok, 0x1C);
}
