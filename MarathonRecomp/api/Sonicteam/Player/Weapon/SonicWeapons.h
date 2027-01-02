#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Camera/SnipeCamera.h>
#include <Sonicteam/Camera/SonicCamera.h>
#include <Sonicteam/Combo/AttackManager.h>
#include <Sonicteam/Player/Effect/IParticle.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IFlagCommunicator.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IDynamicLink.h>
#include <Sonicteam/Player/IVariable.h>
#include <Sonicteam/Player/INotification.h>
#include <Sonicteam/Player/Load.h>
#include <Sonicteam/Player/Object.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/Physics/World.h>
#include <Sonicteam/SoX/RefLinkNode.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/ActorManager.h>

namespace Sonicteam::Player::Weapon
{  
    class SonicBoundAttack;
    class SonicBoundEdge;
    class SonicGunDrive;
    class SonicSliding;
    class SonicThunderGuard;
    class SonicTornado;

    class SonicWeapons : public IPlugIn, public IFlagCommunicator, public IStepable, public IDynamicLink, public IVariable, public INotification
    {
    public:
        SoX::RefSharedPointer<SoX::Physics::World> m_spWorld;
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        boost::shared_ptr<Load> m_spLoad;
        boost::shared_ptr<ActorManager> m_spActorManager;
        boost::shared_ptr<Effect::IParticle> m_spEffectParticle;
        xpointer<SoX::Engine::Task> m_pTask;
        boost::shared_ptr<SonicSliding> m_spSliding;
        boost::shared_ptr<SonicBoundAttack> m_spBoundAttack;
        boost::shared_ptr<SonicBoundEdge> m_spBoundEdge;
        boost::shared_ptr<SonicThunderGuard> m_spThunderGuard;
        boost::shared_ptr<SonicTornado> m_spTornado;
        SoX::RefLinkNode<SonicGunDrive> m_rGunDrive;
        xpointer<Object> m_pPlayer;
        xpointer<SoX::Engine::Doc> m_pDoc;
        bool m_IsRedGem;
        bool m_IsPurpleGem;
        bool m_IsGunDriveCharge;
        boost::shared_ptr<Camera::SonicCamera> m_spPurpleGemCamera;
        boost::shared_ptr<Camera::SnipeCamera> m_spSnipeCamera;
        be<float> m_SlowBias; // c_custom_action_slow_bias
        be<float> m_Scale;    // c_custom_action_scale
        SoX::RefSharedPointer<Combo::AttackManager> m_spAttackManager;
    };

    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spWorld, 0x34);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spRootFrame, 0x38);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spLoad, 0x3C);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spActorManager, 0x44);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spEffectParticle, 0x4C);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_pTask, 0x54);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spSliding, 0x58);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spBoundAttack, 0x60);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spBoundEdge, 0x68);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spThunderGuard, 0x70);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spTornado, 0x78);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_rGunDrive, 0x80);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_pPlayer, 0x90);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_pDoc, 0x94);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_IsRedGem, 0x98);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_IsPurpleGem, 0x99);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_IsGunDriveCharge, 0x9A);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spPurpleGemCamera, 0x9C);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spSnipeCamera, 0xA4);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_SlowBias, 0xAC);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_Scale, 0xB0);
    MARATHON_ASSERT_OFFSETOF(SonicWeapons, m_spAttackManager, 0xB4);
    MARATHON_ASSERT_SIZEOF(SonicWeapons, 0xB8);
}
