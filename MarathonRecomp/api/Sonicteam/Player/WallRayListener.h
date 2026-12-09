#pragma once

#include <Sonicteam/Player/ICollisionListenerTemplate.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Physics/IntersectEvent.h>
#include <Sonicteam/SoX/Physics/IntersectListener.h>
#include <Sonicteam/SoX/RefLinkNode.h>

namespace Sonicteam::Player
{
    class WallRayListener : public ICollisionListenerTemplate<SoX::Physics::IntersectListener, SoX::Physics::IntersectEvent>
    {
    public:
        SoX::Math::Vector m_Field50;
        be<uint32_t> m_Field60;
        SoX::RefLinkNode<void> m_Field64;
        MARATHON_INSERT_PADDING(0x0C);
    };

    MARATHON_ASSERT_OFFSETOF(WallRayListener, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(WallRayListener, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(WallRayListener, m_Field64, 0x64);
    MARATHON_ASSERT_SIZEOF(WallRayListener, 0x80);
}
