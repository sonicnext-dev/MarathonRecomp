#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Scenery/CameraEventCallback.h>
#include <Sonicteam/SoX/Scenery/World.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Scenery
{
    class Terrain;

    class TerrainNode : public RefCountObject, public CameraEventCallback
    {
    public:
        be<uint32_t> m_FrameCount;
        be<uint32_t> m_ID;
        xpointer<World> m_pWorld;
        LinkNode<TerrainNode> m_Siblings;
        xpointer<Terrain> m_pTerrain;
    };

    MARATHON_ASSERT_OFFSETOF(TerrainNode, m_FrameCount, 0x0C);
    MARATHON_ASSERT_OFFSETOF(TerrainNode, m_ID, 0x10);
    MARATHON_ASSERT_OFFSETOF(TerrainNode, m_pWorld, 0x14);
    MARATHON_ASSERT_OFFSETOF(TerrainNode, m_Siblings, 0x18);
    MARATHON_ASSERT_OFFSETOF(TerrainNode, m_pTerrain, 0x24);
    MARATHON_ASSERT_SIZEOF(TerrainNode, 0x28);
}
