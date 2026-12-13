#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/CylinderShape.h>
#include <Sonicteam/SoX/Physics/Havok/ShapeHavok.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class CylinderShapeHavok : public CylinderShape, public ShapeHavok
    {
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_SIZEOF(CylinderShapeHavok, 0x20);
}
