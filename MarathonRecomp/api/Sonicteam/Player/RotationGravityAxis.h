#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::Player
{
    class RotationGravityAxis : public IPosturePlugIn
    {
    public:
        SoX::Math::Vector m_UpVector;
    };

    MARATHON_ASSERT_OFFSETOF(RotationGravityAxis, m_UpVector, 0x10);
    MARATHON_ASSERT_SIZEOF(RotationGravityAxis, 0x20);
}
