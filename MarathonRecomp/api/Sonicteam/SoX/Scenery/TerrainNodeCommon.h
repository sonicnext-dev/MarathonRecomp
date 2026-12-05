#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/InstanceModel.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Scenery/TerrainNode.h>

namespace Sonicteam::SoX::Scenery
{
    class TerrainNodeCommon : public TerrainNode
    {
    public:
        Math::Vector m_Field30;
        Math::Vector m_Field40;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<Graphics::InstanceModel> m_pInstanceModel;
        be<uint32_t> m_Field58;
    };

    MARATHON_ASSERT_OFFSETOF(TerrainNodeCommon, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(TerrainNodeCommon, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(TerrainNodeCommon, m_pInstanceModel, 0x54);
    MARATHON_ASSERT_OFFSETOF(TerrainNodeCommon, m_Field58, 0x58);
    MARATHON_ASSERT_SIZEOF(TerrainNodeCommon, 0x60);
}
