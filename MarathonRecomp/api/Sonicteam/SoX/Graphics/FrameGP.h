#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Frame.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Graphics
{
    class FrameGP : public Frame
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        Math::Matrix4x4 m_Field50;
        Math::Matrix4x4 m_Field90;
        stdx::string m_Name;
        uint8_t m_FieldEC;
    };

    MARATHON_ASSERT_OFFSETOF(FrameGP, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(FrameGP, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(FrameGP, m_Name, 0xD0);
    MARATHON_ASSERT_OFFSETOF(FrameGP, m_FieldEC, 0xEC);
    MARATHON_ASSERT_SIZEOF(FrameGP, 0xF0);
}
