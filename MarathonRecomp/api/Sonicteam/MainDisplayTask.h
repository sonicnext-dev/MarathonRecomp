#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam
{
    class MainDisplayTask : public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<HUDMainDisplay> m_spHUDMainDisplay;
        MARATHON_INSERT_PADDING(0x20);
    };

    MARATHON_ASSERT_OFFSETOF(MainDisplayTask, m_spHUDMainDisplay, 0x4C);
    MARATHON_ASSERT_SIZEOF(MainDisplayTask, 0x70);
}
