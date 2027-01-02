#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam::SoX::Graphics
{
    class MaterialAnimationMgr : public IResourceMgr, public System::Singleton<MaterialAnimationMgr, 0x82D36F4C, System::CreateStatic<MaterialAnimationMgr, 0x822DE168>> {};

    MARATHON_ASSERT_SIZEOF(MaterialAnimationMgr, 0x10);
}
