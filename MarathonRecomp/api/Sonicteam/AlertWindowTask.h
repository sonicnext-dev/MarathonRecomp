#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SelectWindowTask.h>

namespace Sonicteam
{
    class AlertWindowTask : public SoX::Engine::Task
    {
    public:
        be<uint32_t> m_HasSelectWindow;
        MARATHON_INSERT_PADDING(0x2C);
        be<uint32_t> m_Operation;
        MARATHON_INSERT_PADDING(0x14);
        SoX::Array<boost::shared_ptr<void>, 3> m_Options;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_OptionCount;
        xpointer<SelectWindowTask> m_pSelectWindowTask;
    };

    MARATHON_ASSERT_OFFSETOF(AlertWindowTask, m_HasSelectWindow, 0x4C);
    MARATHON_ASSERT_OFFSETOF(AlertWindowTask, m_Operation, 0x7C);
    MARATHON_ASSERT_OFFSETOF(AlertWindowTask, m_Options, 0x94);
    MARATHON_ASSERT_OFFSETOF(AlertWindowTask, m_OptionCount, 0xB0);
    MARATHON_ASSERT_OFFSETOF(AlertWindowTask, m_pSelectWindowTask, 0xB4);
    MARATHON_ASSERT_SIZEOF(AlertWindowTask, 0xB8);
}
