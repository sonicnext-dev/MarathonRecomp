#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/IntersectRay.h>
#include <Sonicteam/Player/IPath.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Physics/Body.h>
#include <Sonicteam/SoX/Physics/RayCast.h>
#include <Sonicteam/SoX/Physics/World.h>
#include <Sonicteam/SoX/RefLinkNode.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class PathGuide : public IPath
    {
    public:
        uint8_t m_Field50;
        be<float> m_DeltaTime;
        be<float> m_Weight; // c_weight
        be<float> m_SlopeA; // c_slope_rad
        be<float> m_SlopeB; // c_slope_rad_b
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        SoX::RefSharedPointer<SoX::Physics::World> m_spWorld;
        SoX::RefSharedPointer<SoX::Physics::RayCast> m_spRayCast;
        SoX::RefLinkNode<SoX::Physics::Body> m_Bodies; // Contains anonymous _MyBody type (0x8204BD64) created by MeshSplinePath.
        boost::shared_ptr<IntersectRay> m_spIntersectRay;
        SoX::Math::Vector m_Forward;
        SoX::Math::Vector m_Up;
        bool m_Reverse;
    };

    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_DeltaTime, 0x54);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Weight, 0x58);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_SlopeA, 0x5C);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_SlopeB, 0x60);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spRootFrame, 0x64);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spWorld, 0x68);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spRayCast, 0x6C);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Bodies, 0x70);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_spIntersectRay, 0x80);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Forward, 0x90);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Up, 0xA0);
    MARATHON_ASSERT_OFFSETOF(PathGuide, m_Reverse, 0xB0);
    MARATHON_ASSERT_SIZEOF(PathGuide, 0xC0);
}
