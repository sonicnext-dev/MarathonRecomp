#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameObserver.h>
#include <Sonicteam/SoX/Physics/Phantom.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Physics
{
    class EntityJoint : public Graphics::FrameObserver, public RefCountObject
    {
    public:
        SoX::RefSharedPointer<Phantom> m_spPhantom;
    };

    MARATHON_ASSERT_OFFSETOF(EntityJoint, m_spPhantom, 0x1C);
    MARATHON_ASSERT_SIZEOF(EntityJoint, 0x20);
}
