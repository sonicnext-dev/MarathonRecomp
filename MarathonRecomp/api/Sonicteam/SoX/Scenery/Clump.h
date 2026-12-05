#pragma once

#include <Sonicteam/SoX/Graphics/InstanceModel.h>
#include <Sonicteam/SoX/Scenery/Drawable.h>

namespace Sonicteam::SoX::Scenery
{
    class Clump : public Drawable
    {
    public:
        xpointer<Graphics::InstanceModel> m_pInstanceModel;
    };

    MARATHON_ASSERT_OFFSETOF(Clump, m_pInstanceModel, 0x70);
    MARATHON_ASSERT_SIZEOF(Clump, 0x80);
}
