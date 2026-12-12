#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>

namespace Sonicteam::SoX::Graphics
{
    class ShaderMgr : public IResourceMgr, public System::Singleton<ShaderMgr, 0x82D37070, System::CreateStatic<ShaderMgr, 0x82370230>> {};

    MARATHON_ASSERT_SIZEOF(ShaderMgr, 0x10);
}
