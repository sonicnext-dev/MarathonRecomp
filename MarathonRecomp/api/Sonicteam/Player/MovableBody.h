#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/Player/PhysicsBodyList.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Physics/Body.h>
#include <Sonicteam/SoX/RefLinkNode.h>

namespace Sonicteam::Player
{
    class MovableBody : public IPosturePlugIn
    {
    public:
        boost::shared_ptr<PhysicsBodyList> m_spPhysicsBodyList;
        SoX::RefLinkNode<SoX::Physics::Body> m_Bodies;
        SoX::Math::Vector m_Field20;
    };

    MARATHON_ASSERT_OFFSETOF(MovableBody, m_spPhysicsBodyList, 0x04);
    MARATHON_ASSERT_OFFSETOF(MovableBody, m_Bodies, 0x0C);
    MARATHON_ASSERT_OFFSETOF(MovableBody, m_Field20, 0x20);
    MARATHON_ASSERT_SIZEOF(MovableBody, 0x30);
}
