#pragma once

#include <Marathon.inl>

struct SpkHeapStatus
{
    be<uint32_t> total;
    be<uint32_t> count;
    be<uint32_t> use;
    be<uint32_t> use_max;
    be<uint32_t> use_count;
    be<uint32_t> free;
    be<uint32_t> free_max;
    be<uint32_t> free_count;
};

MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, total, 0x00);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, count, 0x04);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, use, 0x08);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, use_max, 0x0C);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, use_count, 0x10);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, free, 0x14);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, free_max, 0x18);
MARATHON_ASSERT_OFFSETOF(SpkHeapStatus, free_count, 0x1C);
MARATHON_ASSERT_SIZEOF(SpkHeapStatus, 0x20);
