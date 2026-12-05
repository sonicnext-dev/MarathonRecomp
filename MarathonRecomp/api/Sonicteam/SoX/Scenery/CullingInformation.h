#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Scenery/Camera.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <stdx/vector.h>

namespace Sonicteam::SoX::Scenery
{
    struct CullingInformation
    {
        xpointer<Camera> pCamera;
        LinkNode<CullingInformation> Siblings;
        MARATHON_INSERT_PADDING(0x10);
        stdx::vector<be<uint32_t>> VisibleDrawableIDs;
        stdx::vector<be<uint32_t>> VisibleTerrainNodeIDs;
    };

    MARATHON_ASSERT_OFFSETOF(CullingInformation, pCamera, 0x00);
    MARATHON_ASSERT_OFFSETOF(CullingInformation, Siblings, 0x04);
    MARATHON_ASSERT_OFFSETOF(CullingInformation, VisibleDrawableIDs, 0x20);
    MARATHON_ASSERT_OFFSETOF(CullingInformation, VisibleTerrainNodeIDs, 0x30);
    MARATHON_ASSERT_SIZEOF(CullingInformation, 0x40);
}
