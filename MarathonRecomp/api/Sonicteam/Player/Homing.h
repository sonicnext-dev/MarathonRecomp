#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Combo/AttackManager.h>
#include <Sonicteam/Player/IDynamicLink.h>
#include <Sonicteam/Player/IFlagCommunicator.h>
#include <Sonicteam/Player/IntersectListener.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IStepablePost.h>
#include <Sonicteam/Player/IVariable.h>
#include <Sonicteam/Player/LockOn.h>
#include <Sonicteam/Player/Object.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Physics/ShapeCast.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <Sonicteam/SoX/RefLinkNode.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class Homing : public IPlugIn, public IPosturePlugIn, public IFlagCommunicator, public IStepable, public IStepablePost, public IDynamicLink, public IVariable
    {
    public:
        be<uint32_t> m_Field38;
        be<uint32_t> m_Field3C;
        be<float> m_Field40;
        boost::shared_ptr<LockOn> m_spLockOn;
        boost::shared_ptr<LockOn> m_spLockOnHoming;
        be<uint32_t> m_Field54;
        be<uint32_t> m_Field58;
        uint8_t m_Field5C;
        uint8_t m_Field5D;
        SoX::RefLinkNode<void> m_Field60;
        SoX::RefLinkNode<void> m_Field70;
        SoX::Math::Vector m_Field80;
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        SoX::Math::Vector m_FieldA0;
        MARATHON_INSERT_PADDING(0x10);
        be<float> m_FieldC0;
        SoX::Math::Vector m_FieldD0;
        be<uint32_t> m_FieldE0;
        be<float> m_FieldE4;
        be<float> m_FieldE8;
        SoX::Math::Vector m_FieldF0;
        SoX::RefSharedPointer<SoX::Physics::ShapeCast> m_spShapeCast;
        SoX::RefSharedPointer<IntersectListener> m_spIntersectListener;
        xpointer<SoX::MessageReceiver> m_pPlayerMessageReceiver;
        be<uint32_t> m_Field10C;
        be<uint32_t> m_Field110;
        SoX::RefSharedPointer<Combo::AttackManager> m_spAttackManager;
        MARATHON_INSERT_PADDING(0x08);

        Object* GetPlayer() const
        {
            return static_cast<Object*>(m_pPlayerMessageReceiver.get());
        }
    };

    MARATHON_ASSERT_OFFSETOF(Homing, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field3C, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(Homing, m_spLockOn, 0x44);
    MARATHON_ASSERT_OFFSETOF(Homing, m_spLockOnHoming, 0x4C);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field54, 0x54);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field58, 0x58);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field5C, 0x5C);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field5D, 0x5D);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field80, 0x80);
    MARATHON_ASSERT_OFFSETOF(Homing, m_spRootFrame, 0x90);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldC0, 0xC0);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldD0, 0xD0);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldE0, 0xE0);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldE4, 0xE4);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldE8, 0xE8);
    MARATHON_ASSERT_OFFSETOF(Homing, m_FieldF0, 0xF0);
    MARATHON_ASSERT_OFFSETOF(Homing, m_spShapeCast, 0x100);
    MARATHON_ASSERT_OFFSETOF(Homing, m_spIntersectListener, 0x104);
    MARATHON_ASSERT_OFFSETOF(Homing, m_pPlayerMessageReceiver, 0x108);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field10C, 0x10C);
    MARATHON_ASSERT_OFFSETOF(Homing, m_Field110, 0x110);
    MARATHON_ASSERT_OFFSETOF(Homing, m_spAttackManager, 0x114);
    MARATHON_ASSERT_SIZEOF(Homing, 0x120);
}
