#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Scenery
{
    class VoxelSpace : public RefCountObject
    {
    public:
        MARATHON_INSERT_PADDING(0x148);
    };

    MARATHON_ASSERT_SIZEOF(VoxelSpace, 0x150);
}
