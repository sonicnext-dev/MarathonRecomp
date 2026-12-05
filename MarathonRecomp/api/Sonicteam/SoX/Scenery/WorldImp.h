#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Scenery/AABB.h>
#include <Sonicteam/SoX/Scenery/Camera.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/Scenery/CullingInformation.h>
#include <Sonicteam/SoX/Scenery/Drawable.h>
#include <Sonicteam/SoX/Scenery/TerrainNode.h>
#include <Sonicteam/SoX/Scenery/TerrainPipeLineNormal.h>
#include <Sonicteam/SoX/Scenery/VoxelSpace.h>
#include <Sonicteam/SoX/Scenery/World.h>
#include <Sonicteam/SoX/Scenery/WorldPipeLineNormal.h>
#include <Sonicteam/SoX/LinkNeighbor.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <stdx/deque.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Scenery
{
    class WorldImp : public World
    {
    public:
        AABB m_AABB;
        stdx::string m_Name;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_FrameCount;
        LinkNode<Camera> m_LinkedCameras;
        LinkNode<void> m_Field60;
        LinkNode<Drawable> m_LinkedDrawables;
        LinkNode<void> m_Field78;
        LinkNode<void> m_Field84;
        LinkNode<TerrainNode> m_LinkedTerrainNodes;
        LinkNode<void> m_Field9C;
        xpointer<WorldPipeLineNormal> m_pWorldPipeLine;
        xpointer<TerrainPipeLineNormal> m_pTerrainPipeLine;
        xpointer<VoxelSpace> m_pVoxelSpace;
        be<uint32_t> m_FieldB4;
        be<uint32_t> m_FieldB8;
        stdx::deque<be<uint32_t>> m_FieldBC;                // Contains drawable IDs.
        MARATHON_INSERT_PADDING(0x3C);
        stdx::vector<xpointer<Drawable>> m_Drawables;       // Capacity: 0x1000
        stdx::vector<xpointer<TerrainNode>> m_TerrainNodes; // Capacity: 0x1000
        stdx::vector<uint8_t> m_Field12C;                   // Capacity: 0x1000
        be<uint32_t> m_DrawableCount;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_TerrainNodeCount;
        stdx::vector<boost::shared_ptr<CullingInformation>> m_CullingInfos;
        stdx::vector<be<uint32_t>> m_ActiveDrawableIDs;
    };

    MARATHON_ASSERT_OFFSETOF(WorldImp, m_AABB, 0x10);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Name, 0x30);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_FrameCount, 0x50);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_LinkedCameras, 0x54);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_LinkedDrawables, 0x6C);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Field78, 0x78);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Field84, 0x84);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_LinkedTerrainNodes, 0x90);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Field9C, 0x9C);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_pWorldPipeLine, 0xA8);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_pTerrainPipeLine, 0xAC);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_pVoxelSpace, 0xB0);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_FieldB4, 0xB4);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_FieldB8, 0xB8);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_FieldBC, 0xBC);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Drawables, 0x10C);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_TerrainNodes, 0x11C);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_Field12C, 0x12C);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_DrawableCount, 0x13C);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_TerrainNodeCount, 0x144);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_CullingInfos, 0x148);
    MARATHON_ASSERT_OFFSETOF(WorldImp, m_ActiveDrawableIDs, 0x158);
    MARATHON_ASSERT_SIZEOF(WorldImp, 0x170);
}
