#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ModelCommon.h>
#include <Sonicteam/MyGraphicsDevice.h>
#include <Sonicteam/MyModelStrategy.h>

namespace Sonicteam
{
    class MyModel : public SoX::Graphics::ModelCommon
    {
    public:
        xpointer<MyGraphicsDevice> m_pGraphicsDevice;
        xpointer<MyModelStrategy> m_pModelStrategy;
    };

    MARATHON_ASSERT_OFFSETOF(MyModel, m_pGraphicsDevice, 0x80);
    MARATHON_ASSERT_OFFSETOF(MyModel, m_pModelStrategy, 0x84);
    MARATHON_ASSERT_SIZEOF(MyModel, 0x88);
}
