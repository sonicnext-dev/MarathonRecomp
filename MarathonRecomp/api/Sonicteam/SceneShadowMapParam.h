#pragma once

#include <Marathon.inl>
#include <Sonicteam/ISceneParam.h>

namespace Sonicteam
{
    class SceneShadowMapParam : public ISceneParam {};

    MARATHON_ASSERT_SIZEOF(SceneShadowMapParam, 0x14);
}
