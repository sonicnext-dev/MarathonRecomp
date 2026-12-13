#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/VehicleInfo.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class VehicleInfoHavok : public VehicleInfo {};

    MARATHON_ASSERT_SIZEOF(VehicleInfoHavok, 0x64);
}
