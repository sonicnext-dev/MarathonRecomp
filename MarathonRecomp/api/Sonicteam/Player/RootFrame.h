#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IExportExternalFlag.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/SoX/Graphics/Frame.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::Player
{
    class RootFrame : public SoX::Graphics::Frame, public IPlugIn, public IExportExternalFlag
    {
    public:
        SoX::Math::Matrix4x4 m_Field70;
        SoX::Math::Matrix4x4 m_FieldB0;
        SoX::Math::Vector m_Position;
        SoX::Math::Vector m_Field100;
        SoX::Math::Vector m_Velocity;
        uint8_t m_Field120;
        SoX::Math::Vector m_Rotation;
        SoX::Math::Vector m_Field140;
        be<uint64_t> m_ExternalFlags;
    };

    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Position, 0xF0);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Field100, 0x100);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Velocity, 0x110);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Field120, 0x120);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Rotation, 0x130);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_Field140, 0x140);
    MARATHON_ASSERT_OFFSETOF(RootFrame, m_ExternalFlags, 0x150);
    MARATHON_ASSERT_SIZEOF(RootFrame, 0x160);
}
