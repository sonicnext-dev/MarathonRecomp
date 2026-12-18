#pragma once

#include <Marathon.inl>
#include <Sonicteam/MenuListener.h>

namespace Sonicteam
{
    class AllStartMenuListener : public MenuListener {};

    MARATHON_ASSERT_SIZEOF(AllStartMenuListener, 0x34);
}
