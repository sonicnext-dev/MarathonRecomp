#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/Input/ListenerVehicle.h>
#include <Sonicteam/Player/IPath.h>

namespace Sonicteam::Player
{
    class PathWaterSlider : public IPath
    {
    public:
        be<float> m_DeltaTime;
        uint8_t m_Field54;
        be<uint32_t> m_Field58;
        be<uint32_t> m_Field5C;
        be<float> m_Field60;
        boost::shared_ptr<Input::ListenerVehicle> m_spInputListenerVehicle;
        be<float> m_DistanceBinormal; // c_distance_binormal
        be<float> m_MovementSpeed;    // c_waterslider_lr
    };

    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_DeltaTime, 0x50);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_Field54, 0x54);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_Field58, 0x58);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_Field5C, 0x5C);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_spInputListenerVehicle, 0x64);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_DistanceBinormal, 0x6C);
    MARATHON_ASSERT_OFFSETOF(PathWaterSlider, m_MovementSpeed, 0x70);
    MARATHON_ASSERT_SIZEOF(PathWaterSlider, 0x74);
}
