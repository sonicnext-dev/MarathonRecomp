#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/DocMode.h>
#include <Sonicteam/SoX/Engine/GTask.h>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/Engine/RenderScheduler.h>
#include <Sonicteam/SoX/Engine/View.h>

namespace Sonicteam::SoX::Engine
{
    class Application;

    class Doc
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDestroy;
            be<uint32_t> fpUpdate;
            MARATHON_INSERT_PADDING(0x04);
        };

        class RootTask : public Task {};
        class RootGTask : public GTask {};

        xpointer<Vftable> m_pVftable;
        uint8_t m_Flags;
        xpointer<DocMode> m_pDocMode;
        xpointer<RootTask> m_pRootTask;
        xpointer<RootGTask> m_pRootGTask;
        xpointer<Application> m_pApplication;
        xpointer<View> m_pView;
        xpointer<Task> m_pDocModeExecutor;
        xpointer<RenderScheduler> m_pRenderScheduler;
        XRTL_CRITICAL_SECTION m_CriticalSectionA;
        XRTL_CRITICAL_SECTION m_CriticalSectionB;

        template <typename T = DocMode>
        T* GetDocMode(const char* in_pName = nullptr)
        {
            if (!m_pDocMode)
                return nullptr;

            if (in_pName && strcmp(m_pDocMode->GetName(), in_pName) != 0)
                return nullptr;

            return static_cast<T*>(m_pDocMode.get());
        }
    };

    MARATHON_ASSERT_OFFSETOF(Doc, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(Doc, m_Flags, 0x04);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pDocMode, 0x08);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pRootTask, 0x0C);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pRootGTask, 0x10);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pApplication, 0x14);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pView, 0x18);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pDocModeExecutor, 0x1C);
    MARATHON_ASSERT_OFFSETOF(Doc, m_pRenderScheduler, 0x20);
    MARATHON_ASSERT_OFFSETOF(Doc, m_CriticalSectionA, 0x24);
    MARATHON_ASSERT_OFFSETOF(Doc, m_CriticalSectionB, 0x40);
    MARATHON_ASSERT_SIZEOF(Doc, 0x5C);
}
