#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ModelMgr.h>
#include <Sonicteam/SoX/IResource2.h>

namespace Sonicteam::SoX::Graphics
{
    class Model : public IResource2<Model, ModelMgr> {};

    MARATHON_ASSERT_SIZEOF(Model, 0x64);
}
