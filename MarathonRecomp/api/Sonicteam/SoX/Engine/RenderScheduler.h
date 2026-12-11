#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <stdx/list.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Engine
{
    class RenderProcess;

    class RenderScheduler
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDestroy;
            be<uint32_t> fpFunc04;
        };

        xpointer<Vftable> m_pVftable;
        stdx::list<std::pair<stdx::string, boost::shared_ptr<RenderProcess>>> m_RenderProcesses;
    };

    MARATHON_ASSERT_OFFSETOF(RenderScheduler, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(RenderScheduler, m_RenderProcesses, 0x04);
    MARATHON_ASSERT_SIZEOF(RenderScheduler, 0x10);
}
