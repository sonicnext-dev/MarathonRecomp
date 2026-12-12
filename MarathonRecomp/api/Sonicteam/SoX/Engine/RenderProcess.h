#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/GTask.h>
#include <Sonicteam/SoX/LinkedList.h>

namespace Sonicteam::SoX::Engine
{
    class RenderScheduler;
    class RenderProcessListener;

    class RenderProcess
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDestroy;
            be<uint32_t> fpFunc04;
            be<uint32_t> fpFunc08;
            be<uint32_t> fpPerformProcess;
        };

        xpointer<Vftable> m_pVftable;
        xpointer<uint32_t> m_Field04;
        xpointer<GTask> m_pGTask;
        be<uint32_t> m_Field0C;
        MARATHON_INSERT_PADDING(0x08);
        be<float> m_Field18;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<RenderScheduler> m_pRenderScheduler;
        LinkedList<RenderProcessListener> m_Listeners;
    };

    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field04, 0x04);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_pGTask, 0x08);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field0C, 0x0C);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field18, 0x18);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_pRenderScheduler, 0x20);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Listeners, 0x24);
}
