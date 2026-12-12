#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/HUDButtonWindow.h>

namespace Sonicteam
{
    class ButtonWindowTask : public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<HUDButtonWindow> m_spHUDButtonWindow;
        MARATHON_INSERT_PADDING(0x08);
    };

    MARATHON_ASSERT_OFFSETOF(ButtonWindowTask, m_spHUDButtonWindow, 0x4C);
    MARATHON_ASSERT_SIZEOF(ButtonWindowTask, 0x58);
}
