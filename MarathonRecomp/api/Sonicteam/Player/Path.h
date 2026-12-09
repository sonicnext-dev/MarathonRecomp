#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPath.h>

namespace Sonicteam::Player
{
    class Path : public IPath
    {
    public:
        be<float> m_DeltaTime;
        be<float> m_Weight; // c_weight
        be<float> m_SlopeA; // c_slope_rad
        be<float> m_SlopeB; // c_slope_rad_b
        uint8_t m_Field60;
        be<uint32_t> m_Field64;
    };

    MARATHON_ASSERT_OFFSETOF(Path, m_DeltaTime, 0x50);
    MARATHON_ASSERT_OFFSETOF(Path, m_Weight, 0x54);
    MARATHON_ASSERT_OFFSETOF(Path, m_SlopeA, 0x58);
    MARATHON_ASSERT_OFFSETOF(Path, m_SlopeB, 0x5C);
    MARATHON_ASSERT_OFFSETOF(Path, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(Path, m_Field64, 0x64);
    MARATHON_ASSERT_SIZEOF(Path, 0x68);
}
