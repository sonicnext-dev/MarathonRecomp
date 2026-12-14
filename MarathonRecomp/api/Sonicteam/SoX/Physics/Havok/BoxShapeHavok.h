#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/BoxShape.h>
#include <Sonicteam/SoX/Physics/Havok/ShapeHavok.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class BoxShapeHavok : public BoxShape, public ShapeHavok
    {
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_SIZEOF(BoxShapeHavok, 0x24);
}
