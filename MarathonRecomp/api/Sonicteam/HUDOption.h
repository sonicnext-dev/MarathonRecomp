#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/HudTextParts.h>

namespace Sonicteam
{
    class HUDOption : public SoX::RefCountObject, public SoX::Engine::Task
    {
    public:
        MARATHON_INSERT_PADDING(0x188);
        SoX::RefSharedPointer<HudTextParts> m_spHudTextRoot;
        MARATHON_INSERT_PADDING(0x08);
    };

    MARATHON_ASSERT_OFFSETOF(HUDOption, m_spHudTextRoot, 0x1DC);
    MARATHON_ASSERT_SIZEOF(HUDOption, 0x1E8);
}
