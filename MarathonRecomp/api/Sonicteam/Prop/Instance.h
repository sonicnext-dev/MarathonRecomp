#pragma once

#include <Marathon.inl>
#include <Sonicteam/Prop/Class.h>
#include <Sonicteam/Prop/SceneObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Prop
{
    class Instance : public SceneObject
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<Class> m_spClass;
    };

    MARATHON_ASSERT_OFFSETOF(Instance, m_spClass, 0x10);
    MARATHON_ASSERT_SIZEOF(Instance, 0x14);
}
