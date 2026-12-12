#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/CsdLink.h>
#include <Sonicteam/MovieObject.h>
#include <stdx/string.h>

namespace Sonicteam
{
    class MovieTask : public SoX::Engine::Task, public CsdLink
    {
    public:
        MARATHON_INSERT_PADDING(0x08);
        boost::shared_ptr<void> m_spEventSkipListener;
        MARATHON_INSERT_PADDING(0x0C);
        stdx::string m_FilePath;
        MARATHON_INSERT_PADDING(0x08);
        SoX::RefSharedPointer<MovieObject> m_spMovieObject;
        MARATHON_INSERT_PADDING(0x0C);
        be<uint32_t> m_Width;
        be<uint32_t> m_Height;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(MovieTask, m_spEventSkipListener, 0x6C);
    MARATHON_ASSERT_OFFSETOF(MovieTask, m_FilePath, 0x80);
    MARATHON_ASSERT_OFFSETOF(MovieTask, m_spMovieObject, 0xA4);
    MARATHON_ASSERT_OFFSETOF(MovieTask, m_Width, 0xB4);
    MARATHON_ASSERT_OFFSETOF(MovieTask, m_Height, 0xB8);
    MARATHON_ASSERT_SIZEOF(MovieTask, 0xC0);
}
