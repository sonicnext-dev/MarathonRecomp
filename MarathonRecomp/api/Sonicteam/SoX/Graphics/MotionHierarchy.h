#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/AnimationCommon.h>
#include <Sonicteam/SoX/Graphics/IAnimation.h>
#include <Sonicteam/SoX/Graphics/IAnimationBlend.h>
#include <Sonicteam/SoX/Graphics/Node.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class MotionHierarchy : public IAnimation, public IAnimationBlend<MotionHierarchy>, public RefCountObject
    {
    public:
        RefSharedPointer<Node> m_spNode;
        RefSharedPointer<AnimationCommon> m_spAnimation;
        be<float> m_Field18;
        be<float> m_Field1C;
        be<float> m_Field20;
    };

    MARATHON_ASSERT_OFFSETOF(MotionHierarchy, m_spNode, 0x10);
    MARATHON_ASSERT_OFFSETOF(MotionHierarchy, m_spAnimation, 0x14);
    MARATHON_ASSERT_OFFSETOF(MotionHierarchy, m_Field18, 0x18);
    MARATHON_ASSERT_OFFSETOF(MotionHierarchy, m_Field1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(MotionHierarchy, m_Field20, 0x20);
    MARATHON_ASSERT_SIZEOF(MotionHierarchy, 0x24);
}
