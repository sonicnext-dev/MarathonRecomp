#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Graphics/Device.h>

namespace Sonicteam::SoX::Engine
{
    class View
    {
    public:
        xpointer<void> m_pVftable;
        xpointer<Doc> m_pDoc;
        xpointer<Graphics::Device> m_pGraphicsDevice;
    };

    MARATHON_ASSERT_OFFSETOF(View, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(View, m_pDoc, 0x04);
    MARATHON_ASSERT_OFFSETOF(View, m_pGraphicsDevice, 0x08);
    MARATHON_ASSERT_SIZEOF(View, 0x0C);
}
