#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Input/Button.h>

namespace Sonicteam::Player::Input
{
    struct CumulativeAction
    {
        be<uint32_t> Button{};
        bool IsDoublePressed{};
        bool IsPressed{};
        bool IsReleased{};
        uint8_t Field07{};
        be<float> Time{};
        be<float> Duration{};
        bool IsActive{};

        CumulativeAction() = default;

        CumulativeAction(const SoX::Input::Button in_button)
            : Button(in_button) {}
    };

    MARATHON_ASSERT_OFFSETOF(CumulativeAction, Button, 0x00);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, IsDoublePressed, 0x04);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, IsPressed, 0x05);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, IsReleased, 0x06);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, Field07, 0x07);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, Time, 0x08);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, Duration, 0x0C);
    MARATHON_ASSERT_OFFSETOF(CumulativeAction, IsActive, 0x10);
    MARATHON_ASSERT_SIZEOF(CumulativeAction, 0x14);
}
