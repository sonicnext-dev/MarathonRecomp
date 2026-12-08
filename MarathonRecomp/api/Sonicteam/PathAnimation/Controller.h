#pragma once

#include <Marathon.inl>
#include <Sonicteam/PathAnimation/Entity.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefLinkNode.h>

namespace Sonicteam::PathAnimation
{
    class Controller : public SoX::RefCountObject
    {
    public:
        SoX::RefLinkNode<Entity> m_Entities;
        be<float> m_CurrentFrame;
        SoX::Math::Vector m_Field20;
        SoX::Math::Vector m_Field30;
        SoX::Math::Vector m_Field40;
    };

    MARATHON_ASSERT_OFFSETOF(Controller, m_Entities, 0x08);
    MARATHON_ASSERT_OFFSETOF(Controller, m_CurrentFrame, 0x18);
    MARATHON_ASSERT_OFFSETOF(Controller, m_Field20, 0x20);
    MARATHON_ASSERT_OFFSETOF(Controller, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(Controller, m_Field40, 0x40);
    MARATHON_ASSERT_SIZEOF(Controller, 0x50);
}
