#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam
{
    class LandCollisionMgr : public SoX::IResourceMgr, public System::Singleton<LandCollisionMgr, 0x82D3C124, System::CreateStatic<LandCollisionMgr, 0x8261D898>> {};

    MARATHON_ASSERT_SIZEOF(LandCollisionMgr, 0x10);
}
