#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>

namespace Sonicteam::SoX::Graphics
{
    class TextureMgr : public IResourceMgr, public System::Singleton<TextureMgr, 0x82D36890, System::CreateStatic<TextureMgr, 0x8216D1A0>> {};

    MARATHON_ASSERT_SIZEOF(TextureMgr, 0x10);
}
