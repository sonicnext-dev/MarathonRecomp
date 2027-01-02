#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Graphics/AnimationCore/CoreTemplate.h>
#include <Sonicteam/SoX/Graphics/InstanceModelCommon.h>
#include <Sonicteam/SoX/Graphics/MaterialAnimationInstance.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class MaterialAnimationObject;

    class MaterialAnimationInstanceCommon : public MaterialAnimationInstance
    {
    public:
        xpointer<void> m_Field10;
        boost::shared_ptr<AnimationCore::CoreTemplate<MaterialAnimationObject>> m_spAnimationCore;
        MARATHON_INSERT_PADDING(0x10); // std::vector<?>
        be<uint32_t> m_Field2C;
        be<float> m_Field30;
        be<float> m_Field34;
        be<float> m_Field38;
        RefSharedPointer<InstanceModelCommon> m_spInstanceModel;
    };

    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_spAnimationCore, 0x14);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_Field2C, 0x2C);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_Field34, 0x34);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(MaterialAnimationInstanceCommon, m_spInstanceModel, 0x3C);
    MARATHON_ASSERT_SIZEOF(MaterialAnimationInstanceCommon, 0x40);
}
