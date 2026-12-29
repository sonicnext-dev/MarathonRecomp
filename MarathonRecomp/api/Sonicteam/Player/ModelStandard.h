#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/PackageModel/Object.h>
#include <Sonicteam/Player/AnimationStateInfo.h>
#include <Sonicteam/Player/IFlagCommunicator.h>
#include <Sonicteam/Player/IImportAnimation.h>
#include <Sonicteam/Player/IModel.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IVariable.h>
#include <Sonicteam/Player/Load.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/StepableThread.h>
#include <stdx/vector.h>

namespace Sonicteam::Player
{
    class ModelStandard : public IModel, public IVariable, public IStepable, public IFlagCommunicator, public IImportAnimation
    {
    public:
        enum ModelStandardMessage : uint32_t
        {
            ModelStandardMessage_ShowModel,
            ModelStandardMessage_HideModel,
            ModelStandardMessage_2,
            ModelStandardMessage_3,
            ModelStandardMessage_EnableAura,
            ModelStandardMessage_DisableAura,
            ModelStandardMessage_6
        };

        boost::shared_ptr<PackageModel::Object> m_spPackageModelObjectStandard;
        MARATHON_INSERT_PADDING(0x3C);
        SoX::Array<SoX::RefSharedPointer<SoX::Scenery::Clump>, 4> m_Clumps;
        be<uint32_t> m_Field84;
        be<uint32_t> m_Field88;
        be<uint32_t> m_Field8C;
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP;
        xpointer<Load> m_pLoad;
        xpointer<AnimationStateInfo> m_pAnimationStateInfo;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_FieldA4;
        be<uint32_t> m_FieldA8;
        be<uint32_t> m_FieldAC;
        stdx::vector<be<uint32_t>> m_FieldB0;
        xpointer<StepableThread> m_pThread;
        uint8_t m_FieldC4;

        const char* GetBodyAnimationName() const
        {
            return m_spPackageModelObjectStandard->GetBodyAnimationName(m_pAnimationStateInfo);
        }

        const char* GetFaceAnimationName() const
        {
            return m_spPackageModelObjectStandard->GetFaceAnimationName(m_pAnimationStateInfo);
        }
    };

    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_spPackageModelObjectStandard, 0x30);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_Clumps, 0x74);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_Field84, 0x84);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_Field88, 0x88);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_Field8C, 0x8C);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_spRootFrame, 0x90);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_spFrameGP, 0x94);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_pLoad, 0x98);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_pAnimationStateInfo, 0x9C);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_FieldA4, 0xA4);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_FieldA8, 0xA8);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_FieldAC, 0xAC);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_pThread, 0xC0);
    MARATHON_ASSERT_OFFSETOF(ModelStandard, m_FieldC4, 0xC4);
    MARATHON_ASSERT_SIZEOF(ModelStandard, 0xC8);
}
