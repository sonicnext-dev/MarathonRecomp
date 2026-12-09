#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/Object.h>
#include <Sonicteam/SoX/Physics/PhantomListener.h>
#include <Sonicteam/SoX/Physics/World.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class LockOnListener : public SoX::Physics::PhantomListener
    {
    public:
        SoX::RefSharedPointer<SoX::Physics::World> m_spWorld;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_Field10;
        be<uint32_t> m_Field14;
        be<uint32_t> m_Field18;
        be<uint32_t> m_Field1C;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_Field24;
        be<uint32_t> m_Field28;
        be<uint32_t> m_Field2C;
        be<uint32_t> m_Field30;
        xpointer<SoX::MessageReceiver> m_pPlayerMessageReceiver;
        be<uint32_t> m_Field38;

        Object* GetPlayer() const
        {
            return static_cast<Object*>(m_pPlayerMessageReceiver.get());
        }
    };

    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_spWorld, 0x08);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field18, 0x18);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field24, 0x24);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field28, 0x28);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field2C, 0x2C);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_pPlayerMessageReceiver, 0x34);
    MARATHON_ASSERT_OFFSETOF(LockOnListener, m_Field38, 0x38);
    MARATHON_ASSERT_SIZEOF(LockOnListener, 0x3C);
}
