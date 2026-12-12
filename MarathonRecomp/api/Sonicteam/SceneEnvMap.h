#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/ISceneParam.h>
#include <Sonicteam/MyTexture.h>

namespace Sonicteam
{
    class SceneEnvMap : public ISceneParam
    {
    public:
        SoX::RefSharedPointer<MyTexture> m_spTexture;
        be<uint32_t> m_Flags;
    };

    MARATHON_ASSERT_OFFSETOF(SceneEnvMap, m_spTexture, 0x14);
    MARATHON_ASSERT_OFFSETOF(SceneEnvMap, m_Flags, 0x18);
    MARATHON_ASSERT_SIZEOF(SceneEnvMap, 0x1C);
}
