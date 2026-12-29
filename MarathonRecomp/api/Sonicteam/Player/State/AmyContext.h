#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/State/CommonContext.h>

namespace Sonicteam::Player::State
{
    class AmyContext : public CommonContext
    {
    public:
        bool m_ShowHammer;
        be<uint32_t> m_JumpsRemaining;
        be<float> m_StealthTime;
        be<float> m_Field23C;
        be<uint32_t> m_DoubleJumpCount;  // c_jump_double_count
        be<float> m_StealthPrayDuration; // c_stealth_pray
        be<float> m_StealthDuration;     // c_stealth_limit
        be<float> m_StealthCountdown;    // c_stealth_countdown
        be<float> m_DoubleJumpSpeed;     // c_jump_double_speed
        MARATHON_INSERT_PADDING(0x08);
    };

    MARATHON_ASSERT_OFFSETOF(AmyContext, m_ShowHammer, 0x230);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_JumpsRemaining, 0x234);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_StealthTime, 0x238);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_Field23C, 0x23C);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_DoubleJumpCount, 0x240);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_StealthPrayDuration, 0x244);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_StealthDuration, 0x248);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_StealthCountdown, 0x24C);
    MARATHON_ASSERT_OFFSETOF(AmyContext, m_DoubleJumpSpeed, 0x250);
    MARATHON_ASSERT_SIZEOF(AmyContext, 0x260);
}
