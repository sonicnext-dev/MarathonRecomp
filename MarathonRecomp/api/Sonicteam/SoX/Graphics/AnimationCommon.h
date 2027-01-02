#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Graphics/AnimationCore/CoreNode.h>
#include <Sonicteam/SoX/Graphics/Motion.h>

namespace Sonicteam::SoX::Graphics
{
    class AnimationCommon : public Motion
    {
    public:
        boost::shared_ptr<AnimationCore::CoreNode> m_spAnimationCoreNode;
        be<uint32_t> m_Field78;
        be<uint32_t> m_Field7C;
    };

    MARATHON_ASSERT_OFFSETOF(AnimationCommon, m_spAnimationCoreNode, 0x70);
    MARATHON_ASSERT_OFFSETOF(AnimationCommon, m_Field78, 0x78);
    MARATHON_ASSERT_OFFSETOF(AnimationCommon, m_Field7C, 0x7C);
    MARATHON_ASSERT_SIZEOF(AnimationCommon, 0x80);
}
