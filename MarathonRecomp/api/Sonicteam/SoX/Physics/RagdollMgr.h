#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam
{
    class RagdollMgr : public SoX::IResourceMgr, public System::Singleton<RagdollMgr, 0x82D3C120, System::CreateStatic<RagdollMgr, 0x8261D810>> {};

    MARATHON_ASSERT_SIZEOF(RagdollMgr, 0x10);
}
