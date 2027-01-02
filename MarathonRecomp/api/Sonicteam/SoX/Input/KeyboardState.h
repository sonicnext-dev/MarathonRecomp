#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX::Input
{
    struct KeyboardState
    {
        be<uint16_t> ID;
        be<uint16_t> Field02;
        be<uint16_t> Field04;
        be<uint32_t> Field08;
        be<uint32_t> Field0C;
        be<uint32_t> Field10;
        be<uint32_t> Field14;
        be<uint32_t> Field18;
        be<uint32_t> Field1C;
        MARATHON_INSERT_PADDING(0x10);
    };

    MARATHON_ASSERT_OFFSETOF(KeyboardState, ID, 0x00);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field02, 0x02);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field04, 0x04);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field0C, 0x0C);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field18, 0x18);
    MARATHON_ASSERT_OFFSETOF(KeyboardState, Field1C, 0x1C);
    MARATHON_ASSERT_SIZEOF(KeyboardState, 0x30);
}
