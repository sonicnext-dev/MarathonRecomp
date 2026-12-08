#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::Player
{
    class IPostureSupportInput
    {
    public:
        xpointer<void> m_pVftable;
        SoX::Math::Vector m_Forward;
        be<float> m_CurrentStickBorder;
        be<uint32_t> m_Field24;
        be<float> m_RotationSpeed; // c_rotation_speed
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(IPostureSupportInput, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(IPostureSupportInput, m_Forward, 0x10);
    MARATHON_ASSERT_OFFSETOF(IPostureSupportInput, m_CurrentStickBorder, 0x20);
    MARATHON_ASSERT_OFFSETOF(IPostureSupportInput, m_Field24, 0x24);
    MARATHON_ASSERT_OFFSETOF(IPostureSupportInput, m_RotationSpeed, 0x28);
    MARATHON_ASSERT_SIZEOF(IPostureSupportInput, 0x30);
}
