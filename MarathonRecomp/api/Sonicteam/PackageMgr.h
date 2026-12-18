#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam
{
    class PackageMgr : public SoX::IResourceMgr, public System::Singleton<PackageMgr, 0x82D3C0B0, System::CreateStatic<PackageMgr, 0x82617670>> {};

    MARATHON_ASSERT_SIZEOF(PackageMgr, 0x10);
}
