#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/CapsuleShape.h>
#include <Sonicteam/SoX/Physics/Havok/ShapeHavok.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class CapsuleShapeHavok : public CapsuleShape, public ShapeHavok
    {
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_SIZEOF(CapsuleShapeHavok, 0x20);
}
