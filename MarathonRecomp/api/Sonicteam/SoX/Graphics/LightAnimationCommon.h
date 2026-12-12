#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Graphics/AnimationCore/Core.h>
#include <Sonicteam/SoX/Graphics/LightAnimation.h>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::SoX::Graphics
{
    class LightAnimationCommon : public LightAnimation
    {
    public:
        be<uint32_t> m_Field70;
        Math::Vector m_Field80;
        Math::Vector m_Field90;
        be<uint32_t> m_FieldA0;
        MARATHON_INSERT_PADDING(0x1C);
        be<float> m_FieldC0;
        be<float> m_FieldC4;
        be<float> m_FieldC8;
        be<float> m_FieldCC;
        be<float> m_FieldD0;
        be<uint32_t> m_FieldD4;
        MARATHON_INSERT_PADDING(0x08);
        boost::shared_ptr<AnimationCore::Core> m_spAnimationCore;
    };

    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_Field80, 0x80);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldC0, 0xC0);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldC4, 0xC4);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldC8, 0xC8);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldCC, 0xCC);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldD0, 0xD0);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_FieldD4, 0xD4);
    MARATHON_ASSERT_OFFSETOF(LightAnimationCommon, m_spAnimationCore, 0xE0);
    MARATHON_ASSERT_SIZEOF(LightAnimationCommon, 0xF0);
}
