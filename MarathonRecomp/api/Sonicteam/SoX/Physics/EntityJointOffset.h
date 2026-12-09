#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/EntityJoint.h>
#include <Sonicteam/SoX/Math/Matrix.h>

namespace Sonicteam::SoX::Physics
{
    class EntityJointOffset : public EntityJoint
    {
    public:
        Math::Matrix4x4 m_Field20;
    };

    MARATHON_ASSERT_OFFSETOF(EntityJointOffset, m_Field20, 0x20);
    MARATHON_ASSERT_SIZEOF(EntityJointOffset, 0x60);
}
