#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/MeshShape.h>
#include <Sonicteam/SoX/Physics/Havok/ShapeHavok.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class MeshShapeHavok : public MeshShape, public ShapeHavok
    {
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_SIZEOF(MeshShapeHavok, 0x18);
}
