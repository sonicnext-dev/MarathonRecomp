#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Havok/VehicleInfoHavok.h>

namespace Sonicteam
{
    class MyVehicleInfo : public SoX::Physics::Havok::VehicleInfoHavok {};

    MARATHON_ASSERT_SIZEOF(MyVehicleInfo, 0x64);
}
