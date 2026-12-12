#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/CsdObject.h>
#include <Sonicteam/HudTextParts.h>

namespace Sonicteam
{
    class HUDStageTitle : public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<CsdObject> m_spCsdTitle;
        SoX::RefSharedPointer<CsdObject> m_spCsdOverlay;
        SoX::RefSharedPointer<HudTextParts> m_spHudTextParts;
    };

    MARATHON_ASSERT_OFFSETOF(HUDStageTitle, m_spCsdTitle, 0x4C);
    MARATHON_ASSERT_OFFSETOF(HUDStageTitle, m_spCsdOverlay, 0x50);
    MARATHON_ASSERT_OFFSETOF(HUDStageTitle, m_spHudTextParts, 0x54);
    MARATHON_ASSERT_SIZEOF(HUDStageTitle, 0x58);
}
