#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/IDynamicLink.h>
#include <Sonicteam/Player/IForce.h>
#include <Sonicteam/Player/IImpulseManager.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/RotationGravityAxis.h>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::Player
{
    template <int Type>
    class ImpulseManager : public IImpulseManager, public IDynamicLink, public IForce, public IStepable
    {
    public:
        be<uint32_t> m_Field3C;
        be<uint32_t> m_Field40;
        MARATHON_INSERT_PADDING(0x1C);
        be<float> m_Field60;
        SoX::Math::Vector m_Field70;
        SoX::Math::Vector m_Field80;
        SoX::Math::Vector m_Field90;
        SoX::Math::Vector m_FieldA0;
        uint8_t m_FieldB0;
        uint8_t m_FieldB1;
        uint8_t m_FieldB2;
        be<uint32_t> m_FieldB4;
        be<float> m_FieldB8;
        boost::shared_ptr<RotationGravityAxis> m_spRotationGravityAxis;
        SoX::Math::Vector m_FieldD0;
        SoX::Math::Vector m_FieldE0;
        SoX::Math::Vector m_FieldF0;
        SoX::Math::Vector m_Field100;
        MARATHON_INSERT_PADDING(0x10);
    };

    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field3C, 0x3C);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field80, 0x80);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldB1, 0xB1);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldB2, 0xB2);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldB4, 0xB4);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldB8, 0xB8);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_spRotationGravityAxis, 0xBC);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldD0, 0xD0);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldE0, 0xE0);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_FieldF0, 0xF0);
    MARATHON_ASSERT_OFFSETOF(ImpulseManager<0>, m_Field100, 0x100);
    MARATHON_ASSERT_SIZEOF(ImpulseManager<0>, 0x120);
}
