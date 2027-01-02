#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Camera/Cameraman.h>
#include <Sonicteam/Combo/AttackManager.h>
#include <Sonicteam/Player/State/Machine2.h>
#include <Sonicteam/Player/Gravity.h>
#include <Sonicteam/Player/IGauge.h>
#include <Sonicteam/Player/IImpulseManager.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IModel.h>
#include <Sonicteam/Player/IPostureControl.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/PackageBinary.h>
#include <stdx/vector.h>

namespace Sonicteam::Player
{
    class Object : public Actor
    {
    public:
        enum PlayerType
        {
            PlayerType_Unknown = -1,
            PlayerType_Sonic,
            PlayerType_Silver,
            PlayerType_Shadow,
            PlayerType_SnowBoard,
            PlayerType_Fast,
            PlayerType_Omega,
            PlayerType_Amy,
            PlayerType_Blaze,
            PlayerType_Knuckles,
            PlayerType_Rouge,
            PlayerType_Tails,
            PlayerType_Super,
            PlayerType_Princess,
            PlayerType_BossSilver,
            PlayerType_BossSonic,
            PlayerType_BossShadow
        };

        enum PostureControlType
        {
            PostureControlType_Normal,
            PostureControlType_Debug,
            PostureControlType_SnowBoard,
            PostureControlType_None,
            PostureControlType_Anubis
        };

        struct CreationParams
        {
            xpointer<const char> pPlayerLua;
            MARATHON_INSERT_PADDING(0x2C);
            SoX::Math::Vector Position;
        };

        struct EquipFlags
        {
            be<uint32_t> GlobalFlag;
            be<uint32_t> EquipFlag;
        };

        stdx::string m_LuaFile;
        stdx::string m_PackageFile;
        be<uint32_t> m_TargetCameraActorID; 
        xpointer<SoX::MessageReceiver> m_pCameramanMessageReceiver;
        be<uint32_t> m_Index;
        be<uint32_t> m_PadID;
        SoX::Math::Quaternion m_DefaultRotation;
        SoX::Math::Vector m_DefaultPosition;
        be<uint32_t> m_DefaultRingCount;
        SoX::RefSharedPointer<> m_spSpawnSource;
        bool m_IsPlayer;
        bool m_IsPosture;
        bool m_IsAmigo;
        MARATHON_INSERT_PADDING(0x01);
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        SoX::RefSharedPointer<PackageBinary> m_spPackage;
        boost::shared_ptr<IModel> m_spModel;
        boost::shared_ptr<IPostureControl> m_spPostureControl;
        boost::shared_ptr<State::IMachine> m_spStateMachine;
        boost::shared_ptr<Gravity> m_spGravity;
        boost::shared_ptr<IImpulseManager> m_spImpulseManager;
        be<uint32_t> m_SetupModuleIndexPrefix;
        be<uint32_t> m_SetupModuleIndexPostfix;
        boost::shared_ptr<IGauge> m_spGauge;
        MARATHON_INSERT_PADDING(0x08);
        stdx::vector<boost::shared_ptr<IPlugIn>> m_PlugIns;
        MARATHON_INSERT_PADDING(0x58);
        be<float> m_DeltaTime;
        be<float> m_Scale;
        MARATHON_INSERT_PADDING(0x44);
        stdx::vector<EquipFlags> m_EquipFlags;
        stdx::string m_Name;
        MARATHON_INSERT_PADDING(0x108);
        SoX::RefSharedPointer<Combo::AttackManager> m_spAttackManager;
        MARATHON_INSERT_PADDING(0x04);

        PlayerType GetPlayerType() const
        {
            const auto pStateMachine = GetStateMachine<Sonicteam::Player::State::Machine2>();

            if (!pStateMachine)
                return PlayerType_Unknown;

            const auto pStateMachineContext = pStateMachine->GetContext();

            if (!pStateMachineContext)
                return PlayerType_Unknown;

            // TODO: use RTTI for type checking.
            switch (pStateMachineContext->Sonicteam::Player::IPlugIn::m_pVftable.ptr.get())
            {
                case 0x8200B55C: return PlayerType_Sonic;
                case 0x8200B8C8: return PlayerType_Silver;
                case 0x8200ACFC: return PlayerType_Shadow;
                case 0x8200ADD8: return PlayerType_SnowBoard;
                case 0x8200A728: return PlayerType_Fast;
                case 0x8200AADC: return PlayerType_Omega;
                case 0x82009650: return PlayerType_Amy;
                case 0x82009744: return PlayerType_Blaze;
                case 0x8200AA44: return PlayerType_Knuckles;
                case 0x8200AC54: return PlayerType_Rouge;
                case 0x8200B860: return PlayerType_Tails;
                case 0x8200B71C: return PlayerType_Super;
                case 0x8200ABB8: return PlayerType_Princess;
                case 0x82009870: return PlayerType_BossSilver;
                case 0x8200998C: return PlayerType_BossSonic;
                case 0x820097B0: return PlayerType_BossShadow;

                default:
                    break;
            }

            return PlayerType_Unknown;
        }

        PostureControlType GetPostureControlType() const
        {
            const auto pPostureControl = m_spPostureControl.get();

            if (!pPostureControl)
                return PostureControlType_Normal;

            // TODO: use RTTI for type checking.
            switch (pPostureControl->Sonicteam::Player::IVariable::m_pVftable.ptr.get())
            {
                case 0x82009048: return PostureControlType_Normal;
                case 0x82008ADC: return PostureControlType_Debug;
                case 0x82008EF0: return PostureControlType_SnowBoard;
                case 0x82008748: return PostureControlType_Anubis;

                default:
                    break;
            }

            return PostureControlType_Normal;
        }

        Camera::Cameraman* GetCameraman() const
        {
            return static_cast<Camera::Cameraman*>(m_pCameramanMessageReceiver.get());
        }

        template <typename T = IModel>
        T* GetModel() const
        {
            return static_cast<T*>(m_spModel.get());
        }

        template <typename T = State::IMachine>
        T* GetStateMachine() const
        {
            return static_cast<T*>(m_spStateMachine.get());
        }

        template <typename T = IImpulseManager>
        T* GetImpulseManager() const
        {
            return static_cast<T*>(m_spImpulseManager.get());
        }

        template <typename T = IGauge>
        T* GetGauge() const
        {
            return static_cast<T*>(m_spGauge.get());
        }

        template <typename T = IPlugIn>
        T* FindPlugIn(const char* in_pName)
        {
            for (auto& spPlugIn : m_PlugIns)
            {
                if (spPlugIn->m_Name == in_pName)
                    return static_cast<T*>(spPlugIn.get());
            }

            return nullptr;
        }

        int GetPlayerIndex() const
        {
            if (const auto pGameMode = GetDoc<DocMarathonState>()->GetDocMode<GameMode>("GameMode"))
                return pGameMode->GetGame()->GetPlayerIndexFromActorID(m_ActorID);

            return -1;
        }

        SoX::Input::Manager* GetInputManager() const
        {
            if (!m_IsPlayer)
                return nullptr;

            const auto playerIndex = GetPlayerIndex();

            if (playerIndex < 0)
                return nullptr;

            const auto pDoc = GetDoc<DocMarathonState>();
            const auto& rPadID = pDoc->m_PadIDs[playerIndex];

            return pDoc->m_InputManagers[rPadID].get();
        }
    };

    MARATHON_ASSERT_OFFSETOF(Object::CreationParams, pPlayerLua, 0x00);
    MARATHON_ASSERT_OFFSETOF(Object::CreationParams, Position, 0x30);

    MARATHON_ASSERT_OFFSETOF(Object::EquipFlags, GlobalFlag, 0x00);
    MARATHON_ASSERT_OFFSETOF(Object::EquipFlags, EquipFlag, 0x04);

    MARATHON_ASSERT_OFFSETOF(Object, m_LuaFile, 0x58);
    MARATHON_ASSERT_OFFSETOF(Object, m_PackageFile, 0x74);
    MARATHON_ASSERT_OFFSETOF(Object, m_TargetCameraActorID, 0x90);
    MARATHON_ASSERT_OFFSETOF(Object, m_pCameramanMessageReceiver, 0x94);
    MARATHON_ASSERT_OFFSETOF(Object, m_Index, 0x98);
    MARATHON_ASSERT_OFFSETOF(Object, m_PadID, 0x9C);
    MARATHON_ASSERT_OFFSETOF(Object, m_DefaultRotation, 0xA0);
    MARATHON_ASSERT_OFFSETOF(Object, m_DefaultPosition, 0xB0);
    MARATHON_ASSERT_OFFSETOF(Object, m_DefaultRingCount, 0xC0);
    MARATHON_ASSERT_OFFSETOF(Object, m_spSpawnSource, 0xC4);
    MARATHON_ASSERT_OFFSETOF(Object, m_IsPlayer, 0xC8);
    MARATHON_ASSERT_OFFSETOF(Object, m_IsPosture, 0xC9);
    MARATHON_ASSERT_OFFSETOF(Object, m_IsAmigo, 0xCA);
    MARATHON_ASSERT_OFFSETOF(Object, m_spRootFrame, 0xCC);
    MARATHON_ASSERT_OFFSETOF(Object, m_spPackage, 0xD0);
    MARATHON_ASSERT_OFFSETOF(Object, m_spModel, 0xD4);
    MARATHON_ASSERT_OFFSETOF(Object, m_spPostureControl, 0xDC);
    MARATHON_ASSERT_OFFSETOF(Object, m_spStateMachine, 0xE4);
    MARATHON_ASSERT_OFFSETOF(Object, m_spGravity, 0xEC);
    MARATHON_ASSERT_OFFSETOF(Object, m_spImpulseManager, 0xF4);
    MARATHON_ASSERT_OFFSETOF(Object, m_SetupModuleIndexPrefix, 0xFC);
    MARATHON_ASSERT_OFFSETOF(Object, m_SetupModuleIndexPostfix, 0x100);
    MARATHON_ASSERT_OFFSETOF(Object, m_spGauge, 0x104);
    MARATHON_ASSERT_OFFSETOF(Object, m_PlugIns, 0x114);
    MARATHON_ASSERT_OFFSETOF(Object, m_DeltaTime, 0x17C);
    MARATHON_ASSERT_OFFSETOF(Object, m_Scale, 0x180);
    MARATHON_ASSERT_OFFSETOF(Object, m_EquipFlags, 0x1C8);
    MARATHON_ASSERT_OFFSETOF(Object, m_Name, 0x1D8);
    MARATHON_ASSERT_OFFSETOF(Object, m_spAttackManager, 0x2FC);
    MARATHON_ASSERT_SIZEOF(Object, 0x310);
}
