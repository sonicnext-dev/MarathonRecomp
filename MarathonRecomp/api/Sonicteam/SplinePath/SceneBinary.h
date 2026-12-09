#pragma once

#include <Marathon.inl>
#include <Sonicteam/SplinePath/Scene.h>

namespace Sonicteam::SplinePath
{
    class SceneBinary : public Scene {};

    MARATHON_ASSERT_SIZEOF(SceneBinary, 0x90);
}
