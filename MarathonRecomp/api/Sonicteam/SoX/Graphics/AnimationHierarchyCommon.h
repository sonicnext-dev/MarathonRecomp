#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Graphics/AnimationCore/CoreNode.h>
#include <Sonicteam/SoX/Graphics/AnimationState.h>
#include <Sonicteam/SoX/Graphics/ModelCommon.h>
#include <Sonicteam/SoX/Graphics/MotionHierarchy.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class AnimationHierarchyCommon : public MotionHierarchy
    {
    public:
        RefSharedPointer<ModelCommon> m_spModel;
        be<uint32_t> m_Field28;
        xpointer<void> m_Field2C;
        xpointer<void> m_Field30;
        xpointer<void> m_Field34;
        xpointer<void> m_Field38;
        xpointer<void> m_Field3C;
        xpointer<AnimationState> m_pAnimationState;
        xpointer<void> m_Field44;
        xpointer<void> m_Field48;
        xpointer<void> m_Field4C;
        MARATHON_INSERT_PADDING(0x0C);
        boost::shared_ptr<AnimationCore::CoreNode> m_spAnimationCoreNode;
        be<uint32_t> m_Field64;
        be<uint32_t> m_Field68;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_spModel, 0x24);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field28, 0x28);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field2C, 0x2C);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field34, 0x34);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field3C, 0x3C);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_pAnimationState, 0x40);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field44, 0x44);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field48, 0x48);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field4C, 0x4C);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_spAnimationCoreNode, 0x5C);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(AnimationHierarchyCommon, m_Field68, 0x68);
    MARATHON_ASSERT_SIZEOF(AnimationHierarchyCommon, 0x6C);
}
