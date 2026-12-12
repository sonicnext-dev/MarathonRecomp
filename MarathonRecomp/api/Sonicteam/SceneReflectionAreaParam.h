#pragma once

#include <Marathon.inl>
#include <Sonicteam/ISceneParam.h>

namespace Sonicteam
{
    class SceneReflectionAreaParam : public ISceneParam
    {
    public:
        MARATHON_INSERT_PADDING(0x10);
    };

    MARATHON_ASSERT_SIZEOF(SceneReflectionAreaParam, 0x24);
}
