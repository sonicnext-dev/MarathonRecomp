#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/DocMode.h>
#include <Sonicteam/SoX/Scenery/World.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class DevTitleMode : public SoX::Engine::DocMode
    {
    public:
        struct Mode
        {
            xpointer<const char> pName;
            xpointer<DocState> pState;
        };

        be<int> m_SelectedIndex;
        MARATHON_INSERT_PADDING(0x04);
        stdx::vector<Mode> m_Modes;
        MARATHON_INSERT_PADDING(0x1C);
        xpointer<SoX::Scenery::World> m_pWorld;
        MARATHON_INSERT_PADDING(0x0C);
    };

    MARATHON_ASSERT_OFFSETOF(DevTitleMode::Mode, pName, 0x00);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode::Mode, pState, 0x04);
    MARATHON_ASSERT_SIZEOF(DevTitleMode::Mode, 0x08);

    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_SelectedIndex, 0x50);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_Modes, 0x58);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_pWorld, 0x84);
    MARATHON_ASSERT_SIZEOF(DevTitleMode, 0x94);
}
