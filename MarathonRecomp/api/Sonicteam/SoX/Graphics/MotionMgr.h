#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam::SoX::Graphics
{
    class MotionMgr : public IResourceMgr, public System::Singleton<MotionMgr, 0x82D36F48, System::CreateStatic<MotionMgr, 0x822DE0E0>> {};

    MARATHON_ASSERT_SIZEOF(MotionMgr, 0x10);
}
