#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam
{
    class VehicleMgr : public SoX::IResourceMgr, public System::Singleton<VehicleMgr, 0x82D36ECC, System::CreateStatic<VehicleMgr, 0x822A7858>> {};

    MARATHON_ASSERT_SIZEOF(VehicleMgr, 0x10);
}
