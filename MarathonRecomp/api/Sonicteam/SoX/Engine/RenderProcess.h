#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/GTask.h>
#include <Sonicteam/SoX/Engine/RenderProcessListener.h>
#include <Sonicteam/SoX/Engine/RenderScheduler.h>
#include <Sonicteam/SoX/Engine/View.h>
#include <Sonicteam/SoX/LinkedList.h>

namespace Sonicteam::SoX::Engine
{
    class RenderProcess
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpFunc04;
            be<uint32_t> fpFunc08;
            be<uint32_t> fpExecute;
        };

        xpointer<Vftable> m_pVftable;
        xpointer<uint32_t> m_Field04;
        xpointer<GTask> m_pGTask;
        be<uint32_t> m_Field0C;
        be<uint32_t> m_Field10;
        xpointer<View> m_pView;
        be<float> m_Field18;
        be<uint32_t> m_Field1C;
        xpointer<RenderScheduler> m_pRenderScheduler;
        LinkedList<RenderProcessListener> m_Listeners;
    };

    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field04, 0x04);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_pGTask, 0x08);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field0C, 0x0C);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_pView, 0x14);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field18, 0x18);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Field1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_pRenderScheduler, 0x20);
    MARATHON_ASSERT_OFFSETOF(RenderProcess, m_Listeners, 0x24);
    MARATHON_ASSERT_SIZEOF(RenderProcess, 0x30);
}
