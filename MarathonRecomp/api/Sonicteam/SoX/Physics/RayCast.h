#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Physics
{
    class RayCast : public RefCountObject {};

    MARATHON_ASSERT_SIZEOF(RayCast, 0x08);
}
