#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/IntersectRay.h>
#include <Sonicteam/Player/IPath.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Physics/RayCast.h>
#include <Sonicteam/SoX/Physics/World.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class PathGuide : public IPath
    {
    public:
        uint8_t m_Field50;
        be<float> m_DeltaTime;
        be<float> m_Field58;
        be<float> m_Field5C;
        be<float> m_Field60;
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        SoX::RefSharedPointer<SoX::Physics::World> m_spWorld;
        SoX::RefSharedPointer<SoX::Physics::RayCast> m_spRayCast;
        MARATHON_INSERT_PADDING(0x0C);
        xpointer<void> m_Field7C;
        boost::shared_ptr<IntersectRay> m_spIntersectRay;
        SoX::Math::Vector m_ForwardVector;
        SoX::Math::Vector m_UpVector;
        uint8_t m_FieldB0;
    };

    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_DeltaTime, 0x54);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Field58, 0x58);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Field5C, 0x5C);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spRootFrame, 0x64);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spWorld, 0x68);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spRayCast, 0x6C);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Field7C, 0x7C);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spIntersectRay, 0x80);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_ForwardVector, 0x90);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_UpVector, 0xA0);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_FieldB0, 0xB0);
    MARATHON_ASSERT_SIZEOF(PathGuide, 0xC0);
}
