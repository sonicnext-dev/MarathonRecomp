#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/Button.h>

namespace Sonicteam::Player::Input
{
    struct TimedAction
    {
        be<float> Time{};
        be<uint32_t> Button{};
        uint8_t Field08{};
        bool IsDoublePressed{};
        bool IsActive{};
        bool IsDown{};
        be<float> Duration{};

        TimedAction() = default;

        TimedAction(const SoX::Input::Button in_button, const float in_duration = 0.0f)
            : Button(in_button), Duration(in_duration) {}
    };

    MARATHON_ASSERT_OFFSETOF(TimedAction, Time, 0x00);
    MARATHON_ASSERT_OFFSETOF(TimedAction, Button, 0x04);
    MARATHON_ASSERT_OFFSETOF(TimedAction, Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(TimedAction, IsDoublePressed, 0x09);
    MARATHON_ASSERT_OFFSETOF(TimedAction, IsActive, 0x0A);
    MARATHON_ASSERT_OFFSETOF(TimedAction, IsDown, 0x0B);
    MARATHON_ASSERT_OFFSETOF(TimedAction, Duration, 0x0C);
    MARATHON_ASSERT_SIZEOF(TimedAction, 0x10);
}
