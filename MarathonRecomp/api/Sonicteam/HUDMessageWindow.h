#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/HintWindowTask.h>

namespace Sonicteam
{
    class HUDMessageWindow : public SoX::RefCountObject, public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<CsdObject> m_spCsdObject;
        MARATHON_INSERT_PADDING(0x1C);
        SoX::RefSharedPointer<HUDMessageWindow> m_spParent;
        MARATHON_INSERT_PADDING(0x14);
        xpointer<HintWindowTask> m_pHintWindowTask;
    };

    MARATHON_ASSERT_OFFSETOF(HUDMessageWindow, m_spCsdObject, 0x54);
    MARATHON_ASSERT_OFFSETOF(HUDMessageWindow, m_spParent, 0x74);
    MARATHON_ASSERT_OFFSETOF(HUDMessageWindow, m_pHintWindowTask, 0x8C);
    MARATHON_ASSERT_SIZEOF(HUDMessageWindow, 0x90);
}
