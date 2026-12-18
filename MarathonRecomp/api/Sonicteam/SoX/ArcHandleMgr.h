#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>

namespace Sonicteam::SoX
{
    class ArcHandleMgr : public IResourceMgr, public System::Singleton<ArcHandleMgr, 0x82D36710, System::CreateStatic<ArcHandleMgr, 0x82163D20>> {};

    MARATHON_ASSERT_SIZEOF(ArcHandleMgr, 0x10);
}
