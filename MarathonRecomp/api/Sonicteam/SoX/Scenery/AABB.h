#pragma once

#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::SoX::Scenery
{
    struct AABB
    {
        Math::Vector Min;
        Math::Vector Max;
    };

    MARATHON_ASSERT_OFFSETOF(AABB, Min, 0x00);
    MARATHON_ASSERT_OFFSETOF(AABB, Max, 0x10);
    MARATHON_ASSERT_SIZEOF(AABB, 0x20);
}
