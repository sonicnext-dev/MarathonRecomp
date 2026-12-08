#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/ILockOn.h>
#include <Sonicteam/Player/Object.h>
#include <Sonicteam/Player/LockOnListener.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Physics/EntityJoint.h>
#include <Sonicteam/SoX/Physics/Phantom.h>
#include <Sonicteam/SoX/Physics/World.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class LockOn : public ILockOn
    {
    public:
        SoX::RefSharedPointer<SoX::Physics::World> m_spWorld;
        SoX::RefSharedPointer<SoX::Physics::Phantom> m_spPhantom;
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        SoX::Physics::EntityJoint m_EntityJoint;
        SoX::RefSharedPointer<LockOnListener> m_spLockOnListener;
        be<uint32_t> m_Field58;
        xpointer<SoX::MessageReceiver> m_pPlayerMessageReceiver;
        be<uint32_t> m_Field60;

        Object* GetPlayer() const
        {
            return static_cast<Object*>(m_pPlayerMessageReceiver.get());
        }
    };

    MARATHON_ASSERT_OFFSETOF(LockOn, m_spWorld, 0x28);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_spPhantom, 0x2C);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_spRootFrame, 0x30);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_EntityJoint, 0x34);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_spLockOnListener, 0x54);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_Field58, 0x58);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_pPlayerMessageReceiver, 0x5C);
    MARATHON_ASSERT_OFFSETOF(LockOn, m_Field60, 0x60);
    MARATHON_ASSERT_SIZEOF(LockOn, 0x64);
}
