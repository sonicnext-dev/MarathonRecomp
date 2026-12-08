#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Math/Vector3.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SplinePath/Scene.h>
#include <Sonicteam/SplinePath/Spline.h>

namespace Sonicteam::SplinePath
{
    class Instance : public SoX::RefCountObject
    {
    public:
        SoX::RefSharedPointer<Scene> m_spScene;
        SoX::RefSharedPointer<Spline> m_spSpline;
        SoX::Math::Vector m_Rotation;
        SoX::Math::Vector m_Position;
    };

    MARATHON_ASSERT_OFFSETOF(Instance, m_spScene, 0x08);
    MARATHON_ASSERT_OFFSETOF(Instance, m_spSpline, 0x0C);
    MARATHON_ASSERT_OFFSETOF(Instance, m_Rotation, 0x10);
    MARATHON_ASSERT_OFFSETOF(Instance, m_Position, 0x20);
    MARATHON_ASSERT_SIZEOF(Instance, 0x30);
}
