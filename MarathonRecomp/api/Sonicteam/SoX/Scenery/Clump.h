#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/InstanceModel.h>
#include <Sonicteam/SoX/Scenery/Drawable.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Scenery
{
    class Clump : public Drawable
    {
    public:
        RefSharedPointer<Graphics::InstanceModel> m_spInstanceModel;
    };

    MARATHON_ASSERT_OFFSETOF(Clump, m_spInstanceModel, 0x70);
    MARATHON_ASSERT_SIZEOF(Clump, 0x80);
}
