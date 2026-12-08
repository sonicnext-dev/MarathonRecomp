#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IVariable.h>

namespace Sonicteam::Player
{
    class ILockOn : public IPlugIn, public IStepable, public IVariable {};

    MARATHON_ASSERT_SIZEOF(ILockOn, 0x28);
}
