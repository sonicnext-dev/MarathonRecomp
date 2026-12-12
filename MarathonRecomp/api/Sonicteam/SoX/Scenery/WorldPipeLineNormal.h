#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Device.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/Scenery/WorldPipeLine.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/set.h>

namespace Sonicteam::SoX::Scenery
{
    class WorldPipeLineNormal : public WorldPipeLine<Clump>
    {
    public:
        stdx::set<RefSharedPointer<Clump>> m_Clumps;
        xpointer<Graphics::Device> m_pGraphicsDevice;
    };

    MARATHON_ASSERT_OFFSETOF(WorldPipeLineNormal, m_Clumps, 0x0C);
    MARATHON_ASSERT_OFFSETOF(WorldPipeLineNormal, m_pGraphicsDevice, 0x18);
    MARATHON_ASSERT_SIZEOF(WorldPipeLineNormal, 0x1C);
}
