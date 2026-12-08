#pragma once

#include <Marathon.inl>
#include <Sonicteam/PathAnimation/Animation.h>
#include <Sonicteam/SoX/LinkNeighbor.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::PathAnimation
{
    class Controller;

    class Entity : public SoX::RefCountObject
    {
    public:
        SoX::LinkNeighbor<Controller> m_Controllers;
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<Animation> m_spAnimation;
    };

    MARATHON_ASSERT_OFFSETOF(Entity, m_Controllers, 0x08);
    MARATHON_ASSERT_OFFSETOF(Entity, m_spAnimation, 0x14);
    MARATHON_ASSERT_SIZEOF(Entity, 0x18);
}
