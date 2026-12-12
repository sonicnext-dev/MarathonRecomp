#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Prop
{
    class Scene;

    class SceneObject : public SoX::RefCountObject
    {
    public:
        SoX::RefSharedPointer<Scene> m_spScene;
    };

    MARATHON_ASSERT_OFFSETOF(SceneObject, m_spScene, 0x08);
    MARATHON_ASSERT_SIZEOF(SceneObject, 0x0C);
}
