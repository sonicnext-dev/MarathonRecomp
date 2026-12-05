#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/DocMode.h>
#include <Sonicteam/SoX/Scenery/World.h>

namespace Sonicteam
{
    class TestTextMode : public SoX::Engine::DocMode
    {
    public:
        MARATHON_INSERT_PADDING(0x18);
        xpointer<SoX::Scenery::World> m_pWorld;
        MARATHON_INSERT_PADDING(0xD4);
    };

    MARATHON_ASSERT_OFFSETOF(TestTextMode, m_pWorld, 0x68);
    MARATHON_ASSERT_SIZEOF(TestTextMode, 0x140);
}
