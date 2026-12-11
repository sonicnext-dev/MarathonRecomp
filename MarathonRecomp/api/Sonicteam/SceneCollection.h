#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <stdx/vector.h>

namespace Sonicteam
{
    template <typename T>
    class SceneCollection : public stdx::vector<boost::shared_ptr<T>> {};

    MARATHON_ASSERT_SIZEOF(SceneCollection<void>, 0x10);
}
