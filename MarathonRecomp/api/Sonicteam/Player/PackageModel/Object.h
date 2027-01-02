#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/PackageModel/HairAnimation.h>
#include <Sonicteam/Player/PackageModel/IAnimation.h>
#include <Sonicteam/Player/PackageModel/LocalAnimationUserDataListener.h>
#include <Sonicteam/SoX/Graphics/AnimationHierarchyCommon.h>
#include <Sonicteam/SoX/Graphics/AnimationState.h>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Graphics/InstanceModelCommon.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyAnimation.h>
#include <Sonicteam/MyModel.h>
#include <Sonicteam/MyTexture.h>
#include <stdx/vector.h>

namespace Sonicteam::Player::PackageModel
{
    class Object
    {
    public:
        xpointer<void> m_pVftable;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP;
        stdx::vector<SoX::Graphics::AnimationState> m_BodyAnimationStates;
        stdx::vector<SoX::Graphics::AnimationState> m_FaceAnimationStates;
        stdx::vector<be<uint32_t>> m_AnimationBindings;
        SoX::RefSharedPointer<MyModel> m_spBodyModel;
        SoX::RefSharedPointer<SoX::Graphics::InstanceModelCommon> m_spBodyInstanceModel;
        SoX::RefSharedPointer<SoX::Scenery::Clump> m_spBodyClump;
        SoX::RefSharedPointer<MyModel> m_spFaceModel;
        SoX::RefSharedPointer<SoX::Graphics::InstanceModelCommon> m_spFaceInstanceModel;
        SoX::RefSharedPointer<SoX::Scenery::Clump> m_spFaceClump;
        stdx::vector<MyAnimation> m_BodyAnimations;
        stdx::vector<MyAnimation> m_FaceAnimations;
        stdx::vector<MyTexture> m_Textures;
        SoX::RefSharedPointer<SoX::Graphics::AnimationHierarchyCommon> m_spBodyAnimationHierarchy;
        SoX::RefSharedPointer<SoX::Graphics::AnimationHierarchyCommon> m_spFaceAnimationHierarchy;
        be<uint32_t> m_Field88;
        be<uint32_t> m_Field8C;
        be<uint32_t> m_Field90;
        be<uint32_t> m_Field94;
        boost::shared_ptr<IAnimation> m_spBodyAnimation;
        be<uint32_t> m_BodyAnimationID;
        boost::shared_ptr<IAnimation> m_spFaceAnimation;
        be<uint32_t> m_FaceAnimationID;
        be<uint32_t> m_FieldB0;
        bool m_FieldB4;                // Seems like a dirty update flag for the animation hierarchies?
        be<float> m_BodyAnimationInterpSpeed;
        be<float> m_FaceAnimationInterpSpeed;
        be<uint32_t> m_FieldC0;
        be<uint32_t> m_FieldC4;
        be<uint32_t> m_FieldC8;
        be<uint32_t> m_FieldCC;
        be<float> m_FieldD0;
        be<uint32_t> m_FieldD4;
        bool m_FieldD8;
        bool m_FieldD9;
        SoX::RefSharedPointer<LocalAnimationUserDataListener> m_spAnimationUserDataListener;
        MARATHON_INSERT_PADDING(0x24); // SoX::Array<(void* pDeleter, void* pUserData, void* pFunc), 3> (possible boost::function type?)
        be<uint32_t> m_Field104;
        boost::shared_ptr<HairAnimation> m_spHairAnimation;

        template <typename T = IAnimation>
        T* GetBodyAnimation() const
        {
            return static_cast<T*>(m_spBodyAnimation.get());
        }

        const char* GetBodyAnimationName(const AnimationStateInfo* in_pAnimationStateInfo) const
        {
            return in_pAnimationStateInfo->BodyAnimationNames[m_BodyAnimationID];
        }

        template <typename T = IAnimation>
        T* GetFaceAnimation() const
        {
            return static_cast<T*>(m_spFaceAnimation.get());
        }

        const char* GetFaceAnimationName(const AnimationStateInfo* in_pAnimationStateInfo) const
        {
            return in_pAnimationStateInfo->FaceAnimationNames[m_FaceAnimationID];
        }
    };

    MARATHON_ASSERT_OFFSETOF(Object, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(Object, m_spFrameGP, 0x04);
    MARATHON_ASSERT_OFFSETOF(Object, m_BodyAnimationStates, 0x08);
    MARATHON_ASSERT_OFFSETOF(Object, m_FaceAnimationStates, 0x18);
    MARATHON_ASSERT_OFFSETOF(Object, m_AnimationBindings, 0x28);
    MARATHON_ASSERT_OFFSETOF(Object, m_spBodyModel, 0x38);
    MARATHON_ASSERT_OFFSETOF(Object, m_spBodyInstanceModel, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Object, m_spBodyClump, 0x40);
    MARATHON_ASSERT_OFFSETOF(Object, m_spFaceModel, 0x44);
    MARATHON_ASSERT_OFFSETOF(Object, m_spFaceInstanceModel, 0x48);
    MARATHON_ASSERT_OFFSETOF(Object, m_spFaceClump, 0x4C);
    MARATHON_ASSERT_OFFSETOF(Object, m_BodyAnimations, 0x50);
    MARATHON_ASSERT_OFFSETOF(Object, m_FaceAnimations, 0x60);
    MARATHON_ASSERT_OFFSETOF(Object, m_Textures, 0x70);
    MARATHON_ASSERT_OFFSETOF(Object, m_spBodyAnimationHierarchy, 0x80);
    MARATHON_ASSERT_OFFSETOF(Object, m_spFaceAnimationHierarchy, 0x84);
    MARATHON_ASSERT_OFFSETOF(Object, m_Field88, 0x88);
    MARATHON_ASSERT_OFFSETOF(Object, m_Field8C, 0x8C);
    MARATHON_ASSERT_OFFSETOF(Object, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(Object, m_Field94, 0x94);
    MARATHON_ASSERT_OFFSETOF(Object, m_spBodyAnimation, 0x98);
    MARATHON_ASSERT_OFFSETOF(Object, m_BodyAnimationID, 0xA0);
    MARATHON_ASSERT_OFFSETOF(Object, m_spFaceAnimation, 0xA4);
    MARATHON_ASSERT_OFFSETOF(Object, m_FaceAnimationID, 0xAC);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldB4, 0xB4);
    MARATHON_ASSERT_OFFSETOF(Object, m_BodyAnimationInterpSpeed, 0xB8);
    MARATHON_ASSERT_OFFSETOF(Object, m_FaceAnimationInterpSpeed, 0xBC);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldC0, 0xC0);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldC4, 0xC4);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldC8, 0xC8);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldCC, 0xCC);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldD0, 0xD0);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldD4, 0xD4);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldD8, 0xD8);
    MARATHON_ASSERT_OFFSETOF(Object, m_FieldD9, 0xD9);
    MARATHON_ASSERT_OFFSETOF(Object, m_spAnimationUserDataListener, 0xDC);
    MARATHON_ASSERT_OFFSETOF(Object, m_Field104, 0x104);
    MARATHON_ASSERT_OFFSETOF(Object, m_spHairAnimation, 0x108);
    MARATHON_ASSERT_SIZEOF(Object, 0x110);
}
