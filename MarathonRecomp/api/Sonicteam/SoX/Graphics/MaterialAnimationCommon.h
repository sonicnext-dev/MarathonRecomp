#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Graphics/AnimationCore/CoreTemplate.h>
#include <Sonicteam/SoX/Graphics/MaterialAnimation.h>

namespace Sonicteam::SoX::Graphics
{
    class MaterialAnimationObject;

    class MaterialAnimationCommon : public MaterialAnimation
    {
    public:
        boost::shared_ptr<AnimationCore::CoreTemplate<MaterialAnimationObject>> m_spAnimationCore;
    };

    MARATHON_ASSERT_OFFSETOF(MaterialAnimationCommon, m_spAnimationCore, 0x70);
    MARATHON_ASSERT_SIZEOF(MaterialAnimationCommon, 0x78);
}
