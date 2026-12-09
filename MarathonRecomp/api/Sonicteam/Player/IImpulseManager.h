#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPosturePlugIn.h>

namespace Sonicteam::Player
{
    class IImpulseManager : public IPosturePlugIn {};

    MARATHON_ASSERT_SIZEOF(IImpulseManager, 0x04);
}
