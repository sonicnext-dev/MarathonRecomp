#pragma once

#include <Marathon.inl>
#include <Sonicteam/Actor.h>

namespace Sonicteam
{
    class GameRootTask : public Actor {};

    MARATHON_ASSERT_SIZEOF(GameRootTask, 0x58);
}
