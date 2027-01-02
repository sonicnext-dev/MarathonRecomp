#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameObserver.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::Player
{
    class HairSimulator : public SoX::Graphics::FrameObserver
    {
    public:
        SoX::Math::Vector m_Field20;
        SoX::Math::Vector m_Field30;
        SoX::Math::Vector m_Field40;
        SoX::Math::Vector m_Field50;
        SoX::Math::Vector m_Field60;
        SoX::Math::Vector m_Field70;
        SoX::Math::Vector m_Field80;
        SoX::Math::Vector m_Field90;
        SoX::Math::Matrix4x4 m_FieldA0;
        xpointer<SoX::Math::Vector> m_FieldE0;
        SoX::Math::Vector m_FieldF0;
        SoX::Math::Vector m_Field100;
        SoX::Math::Vector m_Field110;
        SoX::Math::Vector m_Field120;
    };

    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field20, 0x20);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field80, 0x80);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_FieldE0, 0xE0);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_FieldF0, 0xF0);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field100, 0x100);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field110, 0x110);
    MARATHON_ASSERT_OFFSETOF(HairSimulator, m_Field120, 0x120);
    MARATHON_ASSERT_SIZEOF(HairSimulator, 0x130);
}
