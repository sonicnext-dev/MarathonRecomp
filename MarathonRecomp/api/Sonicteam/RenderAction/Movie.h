#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MovieObject.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class Movie : public MyRenderProcess
    {
    public:
        SoX::RefSharedPointer<MovieObject> m_spMovieObject;
    };

    MARATHON_ASSERT_OFFSETOF(Movie, m_spMovieObject, 0x38);
    MARATHON_ASSERT_SIZEOF(Movie, 0x3C);
}
