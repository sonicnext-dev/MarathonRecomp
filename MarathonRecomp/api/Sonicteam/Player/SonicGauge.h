#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player
{
    class SonicGauge : public IGauge
    {
    public:
        be<float> m_Value;
        be<float> m_GroundedTime;
        be<uint32_t> m_Flags;
        be<uint32_t> m_GroundedFlags;
        be<float> m_Max;       // c_gauge_max
        be<float> m_Green;     // c_green
        be<float> m_Red;       // c_red
        be<float> m_Blue;      // c_blue
        be<float> m_White;     // c_white
        be<float> m_Sky;       // c_sky
        be<float> m_Yellow;    // c_yellow
        be<float> m_Purple;    // c_purple
        be<float> m_Super;     // c_super
        be<float> m_Heal;      // c_gauge_heal
        be<float> m_HealDelay; // c_gauge_heal_delay
    };

    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Value, 0x28);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_GroundedTime, 0x2C);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Flags, 0x30);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_GroundedFlags, 0x34);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Max, 0x38);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Green, 0x3C);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Red, 0x40);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Blue, 0x44);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_White, 0x48);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Sky, 0x4C);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Yellow, 0x50);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Purple, 0x54);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Super, 0x58);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_Heal, 0x5C);
    MARATHON_ASSERT_OFFSETOF(SonicGauge, m_HealDelay, 0x60);
    MARATHON_ASSERT_SIZEOF(SonicGauge, 0x64);
}
