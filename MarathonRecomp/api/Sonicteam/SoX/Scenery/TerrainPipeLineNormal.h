#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Device.h>
#include <Sonicteam/SoX/Scenery/TerrainNode.h>
#include <Sonicteam/SoX/Scenery/WorldPipeLine.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/set.h>

namespace Sonicteam::SoX::Scenery
{
    class TerrainPipeLineNormal : public WorldPipeLine<TerrainNode>
    {
    public:
        stdx::set<SoX::RefSharedPointer<TerrainNode>> m_TerrainNodes;
        xpointer<Graphics::Device> m_pGraphicsDevice;
    };

    MARATHON_ASSERT_OFFSETOF(TerrainPipeLineNormal, m_TerrainNodes, 0x0C);
    MARATHON_ASSERT_OFFSETOF(TerrainPipeLineNormal, m_pGraphicsDevice, 0x18);
    MARATHON_ASSERT_SIZEOF(TerrainPipeLineNormal, 0x1C);
}
