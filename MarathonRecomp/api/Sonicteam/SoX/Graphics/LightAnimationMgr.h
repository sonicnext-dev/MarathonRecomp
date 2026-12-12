#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResourceMgr.h>

namespace Sonicteam::SoX::Graphics
{
    class LightAnimationMgr : public IResourceMgr, public System::Singleton<LightAnimationMgr, 0x82D36EA8, System::CreateStatic<LightAnimationMgr, 0x82295CB8>> {};

    MARATHON_ASSERT_SIZEOF(LightAnimationMgr, 0x10);
}
