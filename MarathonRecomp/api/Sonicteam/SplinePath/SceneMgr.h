#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam::SplinePath
{
    class SceneMgr : public SoX::IResourceMgr, public System::Singleton<SceneMgr, 0x82D36898, System::CreateStatic<SceneMgr, 0x8216D2B0>> {};

    MARATHON_ASSERT_SIZEOF(SceneMgr, 0x10);
}
