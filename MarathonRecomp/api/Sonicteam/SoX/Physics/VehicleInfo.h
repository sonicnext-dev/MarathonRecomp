#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/VehicleMgr.h>

namespace Sonicteam::SoX::Physics
{
    class VehicleInfo : public IResource2<VehicleInfo, VehicleMgr> {};

    MARATHON_ASSERT_SIZEOF(VehicleInfo, 0x64);
}
