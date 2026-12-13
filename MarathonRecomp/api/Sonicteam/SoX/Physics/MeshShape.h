#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Shape.h>

namespace Sonicteam::SoX::Physics
{
    class MeshShape : public Shape {};

    MARATHON_ASSERT_SIZEOF(MeshShape, 0x10);
}
